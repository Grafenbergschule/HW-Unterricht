#if 0
#include <Arduino.h>

const int PWM_FREQUENZ = 1000;
const int PWM_AUFLOESUNG = 8;
const int ledPC6 = PC6;

void setup()
{
  pinMode(ledPC6, OUTPUT);
  analogWriteFrequency(PWM_FREQUENCY);
  analogWriteResolution(PWM_AUFLOESUNG);
}

void loop()
{
  for (int dutyCycle = 0; dutyCycle <= 255; dutyCycle++)
  {
    analogWrite(ledPC6, dutyCycle); 
    delay(1); 
  }
  for (int dutyCycle = 255; dutyCycle >= 0; dutyCycle--){
    analogWrite(ledPC6, dutyCycle); 
    delay(1); 
  }
}

#endif