#if 0
#include <Arduino.h>
int dly = 500;




void setup()
{

  RCC->AHBENR |= (1 << 0);
  RCC->AHBENR |= (1 << 1);
  RCC->AHBENR |= (1 << 2);

  GPIOB->MODER &= ~0xFFFF;
  GPIOB->MODER |= 0x5555;

  
}

void loop()
{
  GPIOB->ODR = 0xFFFF; 

  // put your main code here, to run repeatedly:
}

#endif