#if 1

#include <Arduino.h>

volatile int zustand; // Sicherstellen, dass der Compiler die Variable nicht optimiert
enum zustaende
{
  RECHTS = 0,
  LINKS = 1,
  AUS = 2
};

int odr = 0b0000000010000000;

void isrPB0Links()
{
  zustand = LINKS;
}

void isr_PB3Rechts()
{
  zustand = RECHTS;
}

void isr_PB4_Aus()
{
  zustand = AUS;
}

void setup()
{
  // put your setup code here, to run once:
  attachInterrupt(digitalPinToInterrupt(PB0), isrPB0Links, RISING);
  attachInterrupt(digitalPinToInterrupt(PB3), isr_PB3Rechts, RISING);
  attachInterrupt(digitalPinToInterrupt(PB4), isr_PB4_Aus, RISING);
  pinMode(PB0, INPUT_PULLDOWN);
  pinMode(PB3, INPUT_PULLDOWN);
  pinMode(PB4, INPUT_PULLDOWN);

  RCC->AHBENR |= (1 << 2);

  GPIOC->MODER &= ~0xFFFFFFFF;
  GPIOC->MODER |= 0x55555555;
}

void loop()
{

  if (zustand == AUS)
  {
    odr = 0b0000000010000000; // Reset odr to a default value
    GPIOC->ODR = 0b0000000000000000;
  }
  else
  {
    if (odr == 0b0010000000000000)
    {
      zustand = RECHTS;
    }
    else if (odr == 0b0000000000000001)
    {
      zustand = LINKS;
    }

    if (zustand == LINKS)
    {
      odr = odr << 1;
    }
    else if (zustand == RECHTS)
    {
      odr = odr >> 1;
    }

    GPIOC->ODR = odr;
  }

  delay(500);

  // put your main code here, to run repeatedly:
}

#endif
