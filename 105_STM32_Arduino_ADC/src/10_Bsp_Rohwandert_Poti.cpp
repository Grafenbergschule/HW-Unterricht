#if 0
#include <Arduino.h>

void setup()
{

  Serial.begin(115200);
  analogReadResolution(12); // ADC mit 12 Bit Auflösung
}

void loop()
{

  int rohwandelwert = analogRead(PA0); // Potiwert lesen 2^12= 0...4095

  Serial.print("Rohwandelwert: ");

  Serial.print(rohwandelwert);

  Serial.println();

  delay(50);
}

#endif