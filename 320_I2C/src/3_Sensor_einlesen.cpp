#if 0

#include <Arduino.h>
#include "Wire.h"

#define adress 0b1001000
#define SCL PB6
#define SDA PB7

void Sensor_Setup()
{
    Wire.setSCL(SCL);
    Wire.setSDA(SDA);

    Wire.begin();
    Wire.setClock(10000);

    Wire.beginTransmission(adress); 
    Wire.write(0x01); 
    Wire.write(0x00); 
    Wire.endTransmission(); 
}

float readTemperature()
{
    Wire.beginTransmission(adress); 
    Wire.write(0x00); 
    Wire.endTransmission(); 

    Wire.requestFrom(adress, 2); 
    uint8_t Temp_MSB = Wire.read(); 
    uint8_t Temp_LSB = Wire.read(); 

    uint16_t tempraw = (Temp_MSB<<3) | (Temp_LSB>>5 & 0b111); 
    float Temp = tempraw * 0.125f; 

    return Temp; 
}

void setup()
{
    Sensor_Setup();

    Serial.begin(115200); 
}

void loop()
{
    float value = readTemperature(); 


    Serial.println(value); 
    delay(200);
    
}

#endif