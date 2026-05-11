#if 0
#include <Arduino.h>

// Pin für die LED
const int ledPA5 = PA5;
const int ledPA4 = PA4;
const int ledPA3 = PA6; //Pin 3 geht nicht

// Timer-Objekt (TIM2 wird verwendet)
static HardwareTimer timer2(TIM2);
static HardwareTimer timer3(TIM3);
static HardwareTimer timer4(TIM4);

// LED-Zustand
volatile bool ledState5 = false;
volatile bool ledState4 = false;
volatile bool ledState3 = false;

// Timer-Interrupt-Service-Routine
void isr_Timer_1s() {
    ledState5 = !ledState5;               // LED-Zustand umschalten
    digitalWrite(ledPA5, ledState5);     // LED ein-/ausschalten
}

void isr_Timer_2s() {
    ledState4 = !ledState4;               // LED-Zustand umschalten
    digitalWrite(ledPA4, ledState4);     // LED ein-/ausschalten
}

void isr_Timer_3s() {
    ledState3 = !ledState3;               // LED-Zustand umschalten
    digitalWrite(ledPA3, ledState3);     // LED ein-/ausschalten
}

void initTimers() {
    // Timer konfigurieren
    timer2.setPrescaleFactor(31999);    // Inkrementzeit = 1ms
    timer2.setOverflow(1000);           // 1000ms
    timer2.attachInterrupt(isr_Timer_1s); // ISR mit Timer verbinden

    timer3.setPrescaleFactor(31999);    // Inkrementzeit = 1ms
    timer3.setOverflow(500);           // 500ms (2Hz)
    timer3.attachInterrupt(isr_Timer_2s); // ISR mit Timer verbinden

    timer4.setPrescaleFactor(31999);    // Inkrementzeit = 1ms
    timer4.setOverflow(333);           // 333ms (~3Hz)
    timer4.attachInterrupt(isr_Timer_3s); // ISR mit Timer verbinden
}

void setup() {
    initTimers();
    timer2.resume();
    timer3.resume(); 
    timer4.resume();                     // Timer starten

    // LED-Pin als Ausgang konfigurieren
    pinMode(ledPA5, OUTPUT);
    pinMode(ledPA4, OUTPUT);
    pinMode(ledPA3, OUTPUT);
    digitalWrite(ledPA5, LOW);
    digitalWrite(ledPA4, LOW);
    digitalWrite(ledPA3, LOW);
}

void loop() {
    // waiting for interrupt
}
#endif