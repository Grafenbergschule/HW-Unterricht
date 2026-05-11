#if 0
#include <Arduino.h>
//Inputs: 
const int tB0 = PB0; 
const int tB4 = PB4; 
const int tB3 = PB3; 
const int tA6 = PA6; 
const int tA10 = PA10; 

//Outputs: 

const int ledC0 = PC0;
const int ledC1 = PC1;
const int ledC2 = PC2;
const int ledC3 = PC3;
const int ledC4 = PC4;

void setup() {

pinMode (tB0, INPUT_PULLDOWN);
pinMode (tB4, INPUT_PULLDOWN);
pinMode (tB3, INPUT_PULLDOWN);
pinMode (tA6, INPUT_PULLDOWN);
pinMode (tA10, INPUT_PULLDOWN);

pinMode (ledC0, OUTPUT);
pinMode (ledC1, OUTPUT);
pinMode (ledC2, OUTPUT);
pinMode (ledC3, OUTPUT);
pinMode (ledC4, OUTPUT);

}

void loop() {

  if(digitalRead(tB0) == HIGH)
  {
    digitalWrite(ledC0, HIGH); 
  }
  else if (digitalRead(tB0) == LOW)
  {
    digitalWrite(ledC0, LOW); 
  }

  if(digitalRead(tB3) == HIGH)
  {
    digitalWrite(ledC1, HIGH); 
  }
  else if (digitalRead(tB3) == LOW)
  {
    digitalWrite(ledC1, LOW); 
  }

  if(digitalRead(tB4) == HIGH)
  {
    digitalWrite(ledC2, HIGH); 
  }
  else if (digitalRead(tB4) == LOW)
  {
    digitalWrite(ledC2, LOW); 
  }

  if(digitalRead(tA6) == HIGH)
  {
    digitalWrite(ledC3, HIGH); 
  }
  else if (digitalRead(tA6) == LOW)
  {
    digitalWrite(ledC3, LOW); 
  }

  if(digitalRead(tA10) == HIGH)
  {
    digitalWrite(ledC4, HIGH); 
  }
  else if (digitalRead(tA10) == LOW)
  {
    digitalWrite(ledC4, LOW); 
  }
  

}

// put function definitions here:

#endif