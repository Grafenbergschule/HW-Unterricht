#if 0
#include <Arduino.h>
#include <ezButton.h>


ezButton button(PB1);  // create ezButton object that attach to pin 7;

void setup() {
  button.setDebounceTime(50); // set debounce time to 100 milliseconds
  pinMode(PA0, OUTPUT); 
}

void loop() {
    button.loop(); 

    int btnState = button.getState(); 

    if (btnState==HIGH)
    {
        digitalWrite(PA0, HIGH); 
    }
        else
        {
        digitalWrite(PA0, LOW);
    }
    
}


#endif 