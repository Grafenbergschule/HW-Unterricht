#if 0

#include <Arduino.h>

void isr_InterruptServiceRoutineA()
{
  if (digitalRead(PB0) == HIGH)
  {
    digitalWrite(PC0, HIGH); 
    digitalWrite(PC1, LOW); 

  }
}

void isr_InterruptServiceRoutineB()
{
  if (digitalRead(PB3) == HIGH)
  {
    digitalWrite(PC0, LOW); 
    digitalWrite(PC1, HIGH); 
  }
}

void setup() 
{
  // put your setup code here, to run once:
  attachInterrupt(digitalPinToInterrupt(PB0), isr_InterruptServiceRoutineA, RISING); 
  attachInterrupt(digitalPinToInterrupt(PB3), isr_InterruptServiceRoutineB, RISING); 
  pinMode(PB0, INPUT_PULLDOWN);
  pinMode(PB3, INPUT_PULLDOWN); 
  pinMode(PC0, OUTPUT);
  pinMode(PC1, OUTPUT);

}

void loop() {


  // put your main code here, to run repeatedly:
}

#endif

