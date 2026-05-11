#if 0
#include <Arduino.h>
int i = 0;
int odr = 0b0000000000000001;
int dly = 200;
boolean vorwärts = true;

void setup()
{

  RCC->AHBENR |= (1 << 0);

  GPIOA->MODER &= ~0xFFFFFFFF;
  GPIOA->MODER |= 0x55555555;
}

void loop()
{

  if (odr == 0b1000000000000000)
  {
    vorwärts = false;
  }
  else if (odr == 0b0000000000000001)
  {
    vorwärts = true;
  }

  if (vorwärts == true)
  {
    odr = odr << 1;
  }
  else if (vorwärts == false)
  {
    odr = odr >> 1;
  }

  GPIOA->ODR = odr;

  delay(dly);

  // put your main code here, to run repeatedly:
}

#endif