#if 0
#include <Arduino.h>
#include "Wire.h"

#define adress 0b0100000
#define SCL PB6
#define SDA PB7

int data = 0b00001000; 

enum Richtung {
  RECHTS, 
  LINKS
}; 

Richtung richtung = RECHTS; // Declare richtung as a global variable

void LED_Setup()
{
  Wire.beginTransmission(adress);

  Wire.write(0x00);
  Wire.write(0b00000000);

  Wire.endTransmission();
}

void dataToLED(int data)
{
  Wire.beginTransmission(adress);

  Wire.write(0x09);
  Wire.write(data);

  Wire.endTransmission();
}

void setup()
{
  Wire.setSCL(SCL);
  Wire.setSDA(SDA);

  Wire.begin();
  Wire.setClock(10000);

  LED_Setup();
}

void loop()
{
  if (data == 0b00000001)
  {
    richtung = LINKS; 
  }
  else if (data == 0b10000000)
  {
    richtung = RECHTS; 
  }

  if (richtung == LINKS)
  {
    data = data << 1; 
  }
  else if (richtung == RECHTS)
  {
    data = data >> 1; 
  }

  dataToLED(data);

  delay(50);
}

#endif