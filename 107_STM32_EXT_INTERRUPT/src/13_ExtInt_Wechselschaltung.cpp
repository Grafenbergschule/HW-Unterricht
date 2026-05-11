#if 0

#include <Arduino.h>

volatile bool Zustand = LOW; 

void isr_InterruptServiceRoutine()
{
  if (Zustand == LOW)
  {
    digitalWrite(PC0, HIGH); 
    digitalWrite(PC1, LOW); 
    Zustand = HIGH; 
  }
  else if (Zustand = HIGH)
  {
    digitalWrite(PC0, LOW); 
    digitalWrite(PC1, HIGH); 
    Zustand = LOW; 
  }
}

void setup() 
{
  // put your setup code here, to run once:
  attachInterrupt(digitalPinToInterrupt(PC13), isr_InterruptServiceRoutine, FALLING); 
  pinMode(PC13, INPUT_PULLDOWN); 
  pinMode(PC0, OUTPUT);
  pinMode(PC1, OUTPUT);

}

void loop() {


  // put your main code here, to run repeatedly:
}

#endif

