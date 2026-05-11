#if 0
#include <Arduino.h>

const int PWM_FREQUENZ = 1000;
const int PWM_AUFLOESUNG = 8;
const int ledBlau = PC6;
const int ledGruen = PC7;
const int ledRot = PC8;

void setup()
{
  pinMode(ledBlau, OUTPUT);
  pinMode(ledGruen, OUTPUT);
  pinMode(ledRot, OUTPUT);
  analogWriteFrequency(PWM_FREQUENZ); // Fixed typo
  analogWriteResolution(PWM_AUFLOESUNG);
}

void loop() {
  for (int b = 0; b <= 255; b += 64) {
    for (int g = 0; g <= 255; g += 64) {
      for (int r = 0; r <= 255; r += 64) {
        // Update ALL three every 0.1s
        analogWrite(ledBlau, b);
        analogWrite(ledGruen, g);
        analogWrite(ledRot, r);
        
        delay(100); // Every unique color combo lasts exactly 0.1s
      }
    }
  }
}

#endif