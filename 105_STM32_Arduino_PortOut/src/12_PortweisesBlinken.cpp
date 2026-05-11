#if 0
#include <Arduino.h>
int i = 0;

void setup()
{

  RCC->AHBENR |= (1 << 2);
  RCC->AHBENR |= (1 << 1);
  RCC->AHBENR |= (1 << 0);

  GPIOA->MODER &= ~0xFFFFFFFF;
  GPIOA->MODER |= 0x55555555;

  GPIOB->MODER &= ~0xFFFFFFFF;
  GPIOB->MODER |= 0x55555555;

  GPIOC->MODER &= ~0xFFFFFFFF;
  GPIOC->MODER |= 0x55555555;
}

void loop()
{

  if (i == 0)
  {
    GPIOA->ODR = 0xFFFFFFFF;
    GPIOB->ODR = 0xFFFFFFFF;
    GPIOC->ODR = 0xFFFFFFFF;
    i++;
  }
  else
  {

    GPIOA->ODR = 0x00000000;
    GPIOB->ODR = 0x00000000;
    GPIOC->ODR = 0x00000000;

    i = 0;
  }

  delay(100);

  // put your main code here, to run repeatedly:
}

#endif