#if 0
#include <Arduino.h>
// Inputs:
const int tB0 = PB0;
const int tB4 = PB4;
const int tB3 = PB3;
const int tA6 = PA6;
const int tA10 = PA10;

const int sA4 = PA4;

// Frequenzen für die Töne
const int f_toneC4 = 262; // C4
const int f_toneD4 = 294; // D4
const int f_toneE4 = 330; // E4
const int f_toneF4 = 349; // F4
const int f_toneG4 = 392; // G4

void playTone(int pin, int frequency)
{
  long period = 1000000 / frequency; // Periodendauer in Mikrosekunden
  long duration = 500000;            // Dauer des Tons in Mikrosekunden (0,5 Sekunden)

  for (long i = 0; i < duration; i += period)
  {
    digitalWrite(pin, HIGH);
    delayMicroseconds(period / 2);
    digitalWrite(pin, LOW);
    delayMicroseconds(period / 2);
  }
}

void playCoolTone(int pin, int frequency)
{
  long period = 1000000 / frequency; // Periodendauer in Mikrosekunden
  long duration = 500000;            // Dauer des Tons in Mikrosekunden (0,5 Sekunden)

  digitalWrite(pin, HIGH);
  delayMicroseconds(period / 2);
  digitalWrite(pin, LOW);
  delayMicroseconds(period / 2);
}

void theLick()
{
  playTone(sA4, 440);
  playTone(sA4, 494);
  playTone(sA4, 523);
  playTone(sA4, 587);
}

void firstTones()
{
  if (digitalRead(tB0) == HIGH)
  {
    playCoolTone(sA4, 392);
  }

  if (digitalRead(tB3) == HIGH)
  {
    playCoolTone(sA4, 349);
  }

  if (digitalRead(tB4) == HIGH)
  {
    playCoolTone(sA4, 330);
  }

  if (digitalRead(tA6) == HIGH)
  {
    playCoolTone(sA4, 294);
  }

  if (digitalRead(tA10) == HIGH)
  {
    playCoolTone(sA4, 262);
  }

}

void setup()
{

  pinMode(tB0, INPUT_PULLDOWN);
  pinMode(tB4, INPUT_PULLDOWN);
  pinMode(tB3, INPUT_PULLDOWN);
  pinMode(tA6, INPUT_PULLDOWN);
  pinMode(tA10, INPUT_PULLDOWN);

  pinMode(sA4, OUTPUT);
}

void loop()
{
  firstTones(); 
}

// put function definitions here:

#endif