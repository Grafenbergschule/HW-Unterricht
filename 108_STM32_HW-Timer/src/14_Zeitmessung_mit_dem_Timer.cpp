#include <Arduino.h>

const int tC13_P = PC13;
static HardwareTimer timer2(TIM2);
volatile uint32_t startTime = 0;
volatile uint32_t elapsedTime = 0;
volatile bool measurementActive = false;

void initTimer() {
  timer2.setPrescaleFactor(31999); // Prescaler setzen für eine Auflösung von 1 ms
  timer2.setOverflow(0xFFFF);     // Maximaler Überlauf
  timer2.refresh();               // Timer-Einstellungen aktualisieren
  timer2.resume();                // Timer starten
}

void isr_tC13() {
  if (!measurementActive) {
    // Starte die Messung
    startTime = timer2.getCount();
    measurementActive = true;
  } else {
    // Beende die Messung
    elapsedTime = timer2.getCount() - startTime;
    measurementActive = false;
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Warten auf Verbindung des seriellen Ports
  }
  // Pin für den Button konfigurieren
  pinMode(tC13_P, INPUT);
  // Timer initialisieren
  initTimer();
  // Interrupt für den Button konfigurieren
  attachInterrupt(digitalPinToInterrupt(tC13_P), isr_tC13, FALLING);
  Serial.println("System bereit. Drücken Sie den Taster an PC13 zum Start/Stopp der Messung.");
}

void loop() {
  if (!measurementActive && elapsedTime > 0) {
    // Berechne die Zeit in Sekunden
    float seconds = elapsedTime / 1000.0;
    Serial.print("Gemessene Zeit: ");
    Serial.print(seconds, 6); // 6 Dezimalstellen für Mikrosekunden-Genauigkeit
    Serial.println(" Sekunden");
    elapsedTime = 0; // Zurücksetzen für die nächste Messung
  }
  // Hier können andere Aufgaben ausgeführt werden
  delay(100);
}