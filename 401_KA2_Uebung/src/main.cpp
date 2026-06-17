#include <Arduino.h>

const int ledPin = PA5; 
bool ledState = false;

void isrTimer();

void init_Timer() {
  static HardwareTimer timer6 = HardwareTimer(TIM6);
  timer6.setPrescaleFactor(32000); //1ms 
  timer6.setOverflow(50); 
  timer6.attachInterrupt(isrTimer); 
  timer6.resume(); 

}

void isrTimer()
{
  ledState = !ledState; 
  digitalWrite(ledPin, ledState); 
}

void setup() {
  init_Timer(); 
  pinMode(PA5, OUTPUT);
  pinMode(PB0, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  digitalWrite(PB0, HIGH);
}

