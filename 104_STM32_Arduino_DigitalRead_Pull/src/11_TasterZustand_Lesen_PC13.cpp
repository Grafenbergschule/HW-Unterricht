#if 1
#include <Arduino.h>

const int tB0 = PB0; 
const int ledA5 = PA5; 

void setup() {
pinMode (tB0, INPUT_PULLDOWN); 
pinMode (ledA5, OUTPUT); 
}

void loop() {

  if(digitalRead(tB0) == HIGH)
  {
    digitalWrite(ledA5, HIGH); 
  }
  else if (digitalRead(tB0) == LOW)
  {
    digitalWrite(ledA5, LOW); 
  }

}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}

#endif