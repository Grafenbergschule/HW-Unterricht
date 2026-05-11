#if 0
#include <Arduino.h>


volatile bool ledZustand = LOW; 



void isr_InterruptServiceRoutine()
{
  if (ledZustand == LOW)
  {
    ledZustand = HIGH; 
  }
  else if (ledZustand = HIGH)
  {
    ledZustand = LOW; 
  }
}

void setup() 
{
  // put your setup code here, to run once:
  attachInterrupt(digitalPinToInterrupt(PB0), isr_InterruptServiceRoutine, RISING); 
  pinMode(PB0, INPUT_PULLDOWN); 
  pinMode(PC0, OUTPUT);

}

void loop() {
  digitalWrite(PC0, ledZustand); 


  // put your main code here, to run repeatedly:
}

#endif

