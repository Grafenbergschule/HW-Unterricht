#if 0
#include <Arduino.h>
int odr = 0b0000000000000001;

void setup()
{

  RCC->AHBENR |= (1 << 0);

  GPIOA->MODER &= ~0xFFFFFFFF;
  GPIOA->MODER |= 0x55555555;
}

void loop()
{
  GPIOA->ODR = odr; 

  if (odr == 0b1000000000000000)
  {
    odr = 0b0000000000000001; 
  }
  else 
  {
    odr = odr << 1; 
  }
  delay(200); 

  // put your main code here, to run repeatedly:
}

#endif