/*
 * A06_Hardware_Methoden.cpp
 * Schritt 06: Definition der Hardware-Methoden
 *             Organisation in namespaces 
 *
 * Created: 21.01.2023 17:29:12
 *  Author: Thomas Heß
 */ 
#undef __ARM_FP
#include "A05_Hardware_Methoden.h"
#include "A04_Hardware_Definitionen.h"
#include <Arduino.h>
#include "A18_LiquidCrystal_I2C.h"
#include "A14_Variable_Global.h" // für globalen Zugriff auf den Automaten derAutomat, speziell für isr

#include <cstdio>
#include <stdarg.h>
#include <Wire.h>



// Für Sturm-Board, um das LC-Display per I2C ansteuern zu können obwohl es an PA_11, PA_12
// angeschlossen ist. Es müssen auf dem Morpho-Header folgende Verbindungen gesteckt werden:
// SCL: PA_11 <-> PB_8
// SDA: PA_12 <-> PB_9
#define i2c_SCL PA11
#define i2c_SDA PA12


LiquidCrystal_I2C LC_Display(0x27,16,2);
HardwareTimer Timer7 = HardwareTimer(TIM7);

HardwareSerial bt_HM10(BT_RX,BT_TX);



//=============================================================================
// LCD
//=============================================================================

void Display::init()
{
    pinMode(i2c_SCL,INPUT_PULLUP); // SCL: PA_11 <-> PB_8
    pinMode(i2c_SDA,INPUT_PULLUP); // SDA: PA_12 <-> PB_9

    Wire.setSDA(PB9);
    Wire.setSCL(PB8);

    Wire.begin();

    LC_Display.begin(16,2);
    
    LC_Display.clear();
    
    LC_Display.setBacklight(255);
    
    LC_Display.setCursor(0,0); // Spalte, Zeile
    

    Wire.end();
}

void Display::locate(int column, int row)
{
    Wire.begin();
    LC_Display.setCursor(column, row);
    Wire.end();
}

// Wrapper for printf(), according to https://stackoverflow.com/questions/20639632/how-to-wrap-printf-into-a-function-or-macro

void Display::print(const char *format, ...)
{
    Wire.begin();
    va_list args;
    va_start(args, format);

    LC_Display.vprintf(format, args);

    va_end(args);

    Wire.end();

}

void Display::lcdAusgWasserT_Modus()
{
    Display::print("Wasser: %d C", Sensor::read_Temperatursensor());
}

//=============================================================================
// Seriell ... Serieller Monitor
//=============================================================================

void Seriell::init(void)
{
    
    Serial.begin(115200);
    
}

void Seriell::print(const char* format, ...)
{
    
    va_list args;
    va_start(args, format);
    Serial.vprintf(format, args);
    va_end(args);
    


}

//=============================================================================
// Externe InterruptPins
//=============================================================================

void ExtInterruptPins::init_ModPlus()
{
    pinMode(T_MOD_PLUS,INPUT);
    attachInterrupt(digitalPinToInterrupt(T_MOD_PLUS),[](){ derAutomat.sendEvent(TasterModPlus); },FALLING);
}

//=============================================================================
// LEDs
//=============================================================================

void LEDs::init()
{
    pinMode(LED_RED,OUTPUT);
    pinMode(LED_GREEN,OUTPUT);
    pinMode(LED_BLUE,OUTPUT);
}


void LEDs::red(bool OnOff)
{
    if(OnOff == true) digitalWrite(LED_RED,HIGH); // LED an
    else digitalWrite(LED_RED,LOW); // LED aus
}

void LEDs::green(bool OnOff)
{
    if(OnOff == true) digitalWrite(LED_GREEN,HIGH); // LED an
    else digitalWrite(LED_GREEN,LOW); // LED aus
}

void LEDs::blue(bool OnOff)
{
    if(OnOff == true) digitalWrite(LED_BLUE,HIGH); // LED an
    else digitalWrite(LED_BLUE,LOW); // LED aus
}

//=============================================================================
// Timer
//=============================================================================

void Timers::init_TIM7_interrupt()
{
    Timer7.setPrescaleFactor(32000);  // 1ms
    Timer7.setOverflow(1000);
    Timer7.attachInterrupt(isr_TIM7);
    Timer7.pause();
}

void Timers::isr_TIM7(void)
{
    Timer7.pause();
    derAutomat.fsm_set_timeInState(1); // timeInState der fsm um 1 erhöhen
    
    Timer7.setCount(0);
    Timer7.resume();

}

void Timers::TIM7_start()
{   
    

    Timer7.setCount(0);
    Timer7.resume();
}

void Timers::TIM7_stop()
{
    
    Timer7.pause();
}


//=============================================================================
// Sensor
//=============================================================================
    void Sensor::init_Lichtsensor(void)
    {
        pinMode(LICHTSENSOR, INPUT);
        analogReadResolution(12); // 12 Bit Auflösung, Wertebereich 0..4095
    }
    bool Sensor::istHell(void)
    {
        int sensorValue = analogRead(LICHTSENSOR);
        float voltage = (sensorValue/4095) * 3.3; 

        if (voltage < 0.25)
        {
            derAutomat.sendEvent(Hell); // Event Hell an den Automaten senden
        }
        else
        {
            derAutomat.sendEvent(NoEvent); // Event NoEvent an den Automaten senden
        }
    }
    double Sensor::Lichtsensor_messen(void)
    {
        int sensorValue = analogRead(LICHTSENSOR);
        float voltage = (sensorValue/4095) * 3.3; 

        return voltage;
    }

    void Sensor::init_Temperatursensor(void)
    {
        Wire.setSCL(TEMPSENSOR_SCL);
        Wire.setSDA(TEMPSENSOR_SDA);
        Wire.begin();
        Wire.setClock(10000); // 10kHz

        #define TEMPSENSOR_ADDRESS 0x44 // I2C-Adresse des Temperatursensors

        Wire.beginTransmission(TEMPSENSOR_ADDRESS);
        Wire.write(0x2C); // Clock Stretching aktivieren
        Wire.write(0x06); // Repeatability: High
        Wire.endTransmission();
    }

    int Sensor::read_Temperatursensor(void) // returns temperature in °C as an integer
    {
        Wire.beginTransmission(TEMPSENSOR_ADDRESS);

        Wire.requestFrom(TEMPSENSOR_ADDRESS, 2); // 2 Bytes anfordern
        int Temp_MSB = Wire.read();
        int Temp_LSB = Wire.read();
        Wire.endTransmission();

        int Temp_Raw = (Temp_MSB << 8) | Temp_LSB; // MSB und LSB zusammenfügen
        return -45 + (175 * Temp_Raw / 65535); // Temperatur in °C berechnen
    }

