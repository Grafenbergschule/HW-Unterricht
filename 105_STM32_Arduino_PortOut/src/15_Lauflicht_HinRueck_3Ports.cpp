#if 0
#include <Arduino.h>
int i = 0;
int odr = 0b1000000000000000;
int dly = 100;
boolean vorwaerts = true;
int port = 1; 

void setup()
{

  RCC->AHBENR |= (1 << 0);
  RCC->AHBENR |= (1 << 1);
  RCC->AHBENR |= (1 << 2);

  GPIOA->MODER &= ~0xFFFFFFFF;
  GPIOA->MODER |= 0x55555555;

  GPIOB->MODER &= ~0xFFFFFFFF;
  GPIOB->MODER |= 0x55555555;

  GPIOC->MODER &= ~0xFFFFFFFF;
  GPIOC->MODER |= 0x55555555;
}

void loop()
{
  GPIOC->ODR = 0b0000000000000000; 
  GPIOB->ODR = 0b0000000000000000; 
  GPIOA->ODR = 0b0000000000000000; 

  if (odr == 0b1000000000000000 && port == 1)
  {
    vorwaerts = false;
  }
  else if (odr == 0b1000000000000000 && port != 1)
  {
    port = port - 1; 
    odr = 0b0000000000000001; 
  }

  else if (odr == 0b0000000000000001 && port == 3)
  {
    vorwaerts = true;
  }
  else if (odr == 0b0000000000000001 && port != 3)
  {
    port = port + 1; 
    odr = 0b1000000000000000; 
  }

  if (vorwaerts == true)
  {
    odr = odr << 1;
  }
  else if (vorwaerts == false)
  {
    odr = odr >> 1;
  }


  if (port == 1)
  {
    GPIOA->ODR = odr;
  }
  if (port == 2)
  {
    GPIOB->ODR = odr; 
  }
  if (port == 3)
  {
    GPIOC->ODR = odr; 
  }
  

  delay(dly);

  // put your main code here, to run repeatedly:
}

#endif