#if 0
#include <Arduino.h>
int dly = 500;
int zahl = 0;
int bcd7_Seg[] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F, // 9

};

void ausgebenEiner(int zahl)
{
  GPIOC->ODR = ~bcd7_Seg[zahl];
}

void setup()
{

  RCC->AHBENR |= (1 << 0);
  RCC->AHBENR |= (1 << 1);
  RCC->AHBENR |= (1 << 2);

  GPIOC->MODER &= ~0xFFFF;
  GPIOC->MODER |= 0x5555;

  pinMode(PB0, INPUT_PULLDOWN);
}

void loop()
{
  GPIOC->ODR = 0xFFFF;

  if (digitalRead(PB0) == LOW)
  {

    ausgebenEiner(zahl);
    if (zahl != 0)
    {
      zahl--;
    }

    delay(dly);
  }

  else if (digitalRead(PB0) == HIGH)
  {

    ausgebenEiner(zahl);
    if (zahl != 9)
    {
      zahl++;
    }

    delay(dly);
  }

  // put your main code here, to run repeatedly:
}

#endif