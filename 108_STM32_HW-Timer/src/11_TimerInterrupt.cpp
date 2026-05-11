#if 0
#include <Arduino.h>

// Pin für die LED
const int ledPA5 = PA5;

// Timer-Objekt (TIM2 wird verwendet)
static HardwareTimer timer2(TIM2);

// LED-Zustand
volatile bool ledState = false;

// Timer-Interrupt-Service-Routine
void isr_Timer_1s() {
    ledState = !ledState;               // LED-Zustand umschalten
    digitalWrite(ledPA5, ledState);     // LED ein-/ausschalten
}

void initTimer() {
    // Timer konfigurieren
    timer2.setPrescaleFactor(31999);    // Inkrementzeit = 1ms
    timer2.setOverflow(1000);           // 1000ms
    timer2.attachInterrupt(isr_Timer_1s); // ISR mit Timer verbinden
}

void setup() {
    initTimer();
    timer2.resume();                    // Timer starten

    // LED-Pin als Ausgang konfigurieren
    pinMode(ledPA5, OUTPUT);
    digitalWrite(ledPA5, LOW);
}

void loop() {
    // waiting for interrupt
}
#endif
