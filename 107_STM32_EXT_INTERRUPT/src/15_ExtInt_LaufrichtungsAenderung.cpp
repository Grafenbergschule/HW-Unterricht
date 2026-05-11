#if 0

#include <Arduino.h>

volatile int zustand;
enum zustaende
{
  RECHTS = 0,
  LINKS = 1, 
};



int odr = 0b0000000010000001;

void isrPB0Links()
{
  zustand = LINKS; 
}

void isr_PB3Rechts()
{
  zustand = RECHTS; 
}

void setup()
{
  // put your setup code here, to run once:
  attachInterrupt(digitalPinToInterrupt(PB0), isrPB0Links, RISING);
  attachInterrupt(digitalPinToInterrupt(PB3), isr_PB3Rechts, RISING);
  pinMode(PB0, INPUT_PULLDOWN);
  pinMode(PB3, INPUT_PULLDOWN);

  RCC->AHBENR |= (1 << 2);

  GPIOC->MODER &= ~0xFFFFFFFF;
  GPIOC->MODER |= 0x55555555;


}

void loop()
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
  delay(500); 

  // put your main code here, to run repeatedly:


}

#endif
