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

//=============================================================================
// Seriell ... Serieller Monitor
//=============================================================================

void Seriell::init(void)
{
    
    Serial.begin(9600);
    
}

void Seriell::print(const char* format, ...)
{
    
    va_list args;
    va_start(args, format);
    Serial.vprintf(format, args);
    


}

//=============================================================================
// Externe InterruptPins
//=============================================================================

// Taster Start

void ExtInterruptPins::init_extint_Start()
{
    // Dies ist so zwingend notwendig! Ohne den richtigen pinMode keine stabile Funktion!
    pinMode(S_START,INPUT_PULLDOWN);
    attachInterrupt(digitalPinToInterrupt(S_START),isr_Start,RISING);
    
}


void ExtInterruptPins::isr_Start(void)
{
    
    derAutomat.sendEvent(TasterStart);
    
}


void ExtInterruptPins::extint_Start_enable(void)
{
    attachInterrupt(digitalPinToInterrupt(S_START),isr_Start,RISING);
    
}

void ExtInterruptPins::extint_Start_disable(void)
{
    detachInterrupt(digitalPinToInterrupt(S_START));
    
}

// Taster Stopp

void ExtInterruptPins::init_extint_Stopp()
{
    pinMode(S_STOPP,INPUT_PULLDOWN);
    attachInterrupt(digitalPinToInterrupt(S_STOPP),isr_Stopp,RISING);
    
}


void ExtInterruptPins::isr_Stopp(void)
{
    derAutomat.sendEvent(TasterStopp);
}


void ExtInterruptPins::extint_Stopp_enable(void)
{
    attachInterrupt(digitalPinToInterrupt(S_STOPP),isr_Stopp,RISING);
    
}

void ExtInterruptPins::extint_Stopp_disable(void)
{
    detachInterrupt(digitalPinToInterrupt(S_STOPP));
    
}


// Endschalter Drinnen

void ExtInterruptPins::init_extint_Drinnen()
{
    // Sturm-Board
//    pinMode(B_DRINNEN,INPUT_PULLDOWN);
//    attachInterrupt(digitalPinToInterrupt(B_DRINNEN),isr_Drinnen,RISING);

    // Didactic Elements
    pinMode(B_DRINNEN,INPUT);
    attachInterrupt(digitalPinToInterrupt(B_DRINNEN),isr_Drinnen,FALLING);    
    
}


void ExtInterruptPins::isr_Drinnen(void)
{
    derAutomat.sendEvent(EndschalterDrinnen);
}


void ExtInterruptPins::extint_Drinnen_enable(void)
{
    // Sturm-Board
    // attachInterrupt(digitalPinToInterrupt(B_DRINNEN),isr_Drinnen,RISING);

    // Didactic Elements
    attachInterrupt(digitalPinToInterrupt(B_DRINNEN),isr_Drinnen,FALLING);    

    
}

void ExtInterruptPins::extint_Drinnen_disable(void)
{
    detachInterrupt(digitalPinToInterrupt(B_DRINNEN));
    
}


// Endschalter Draussen

void ExtInterruptPins::init_extint_Draussen()
{
    pinMode(B_DRAUSSEN,INPUT_PULLDOWN);
    attachInterrupt(digitalPinToInterrupt(B_DRAUSSEN),isr_Draussen,RISING);
    
}


void ExtInterruptPins::isr_Draussen(void)
{
    derAutomat.sendEvent(EndschalterDraussen);
}


void ExtInterruptPins::extint_Draussen_enable(void)
{
    attachInterrupt(digitalPinToInterrupt(B_DRAUSSEN),isr_Draussen,RISING);
    
}

void ExtInterruptPins::extint_Draussen_disable(void)
{
    detachInterrupt(digitalPinToInterrupt(B_DRAUSSEN));
    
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
// Motor
//=============================================================================

void Motor::init(void)
{
    pinMode(MOTOR_A,OUTPUT);
    digitalWrite(MOTOR_A,LOW);    

    pinMode(MOTOR_B,OUTPUT);
    digitalWrite(MOTOR_B,LOW);    
}


void Motor::linkslauf()
{
    
    digitalWrite(MOTOR_A,LOW); // Motor Anschluss A aus
    digitalWrite(MOTOR_B,HIGH); // Motor Anschluss B an

}

void Motor::rechtslauf()
{
    
    digitalWrite(MOTOR_A,HIGH); // Motor Anschluss A an
    digitalWrite(MOTOR_B,LOW); // Motor Anschluss B aus

}

void Motor::stopp(void)
{
    
    digitalWrite(MOTOR_A,LOW); // Motor Anschluss A aus
    digitalWrite(MOTOR_B,LOW); // Motor Anschluss B aus
}

//=============================================================================
// Heizung
//=============================================================================

void Heizung::init(void)
{
    pinMode(HEIZUNG,OUTPUT);
    digitalWrite(HEIZUNG,LOW);
}

void Heizung::heizelement(bool OnOff)
{
    
    if(OnOff == true) digitalWrite(HEIZUNG,HIGH); // Heizung an
    else digitalWrite(HEIZUNG,LOW); // Heizung aus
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
// Bluetooth
//=============================================================================

void Bluetooth::HM10_init()
{
    
    pinMode(BT_EN,OUTPUT); // 0: kein Konfigurationsmodus, 1: Konfigurationsmodus
    digitalWrite(BT_EN,LOW ); // 0, also kein Konfigurationsmodus

    // Set desired properties (9600-8-N-1). HC10 kann nur 9600Baud 
    bt_HM10.begin(9600,SERIAL_8N1);

}


int Bluetooth::HM10_available()
{
    return(bt_HM10.available());
}



int Bluetooth::HM10_read(void)
{
    return(bt_HM10.read());
}



unsigned int Bluetooth::HM10_readString(String *buf)
{
    
    *buf = bt_HM10.readString();
    
    return((*buf).length());
}



//=============================================================================
// Sensor
//=============================================================================
namespace Sensor
{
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
            return true; // hell
        }
        else
        {
            return false; // false
        }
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
}
