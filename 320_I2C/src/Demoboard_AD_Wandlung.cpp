#if 1

#include <Arduino.h>
#include "Wire.h"

#define adress 0b1001101
#define SCL PB6
#define SDA PB7

void Sensor_Setup()
{
    Wire.setSCL(SCL);
    Wire.setSDA(SDA);

    Wire.begin();
    Wire.setClock(10000);

    analogReadResolution(12); 

    Wire.beginTransmission(adress); 
    Wire.write(0x01); 
    Wire.write(0x00); 
    Wire.endTransmission(); 
}

int16_t readDigital()
{
    Wire.beginTransmission(adress); 
    Wire.write(0x00); 
    Wire.endTransmission(); 

    Wire.requestFrom(adress, 2); 
    uint8_t MSB_8bit = Wire.read(); 
    uint8_t LSB = Wire.read(); 

    uint16_t MSB_16bit = MSB_8bit; 

    uint16_t rawValue = ((MSB_16bit<<8) | LSB) & 0b111111111111;

  
    return rawValue; 
}

float calculateVoltage (int16_t digital)
{
  return (digital * 5.0) / 4095.0;
}

void setup()
{
    Sensor_Setup();

    Serial.begin(115200); 
}

void loop()
{
    uint16_t rawValue = readDigital();  


    Serial.println(readDigital(), BIN); 
    Serial.println(readDigital()); 

    Serial.println(calculateVoltage(rawValue)); 
    delay(1000);
    
}

#endif