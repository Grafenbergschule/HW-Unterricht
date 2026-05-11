#if 0
#include <Arduino.h>

#define LED_PORT GPIOC 
int cnt = 0; 

void setup() {
  
  RCC->AHBENR |= (1<<2); 

  LED_PORT->MODER &= ~0x0000FFFF; 
  LED_PORT->MODER |= 0x00005555; 

  LED_PORT->ODR = 0xFFFF; 

}

void loop() {
  LED_PORT->ODR = cnt;  
  cnt++; 
  if (cnt == 255) {
    cnt = 0; 
  }
  delay(100); 

  // put your main code here, to run repeatedly:
}


#endif