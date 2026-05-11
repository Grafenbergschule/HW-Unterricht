#if 0  // preprocessor switch 0 = don't compile, 1 = compile
#include <Arduino.h>

// USBTX (PA2) Serieller TX 1 Serieller TX
// USBRX (PA3) Serieller RX 0 Serieller RX
// LED1 (PA5) Benutzer-LED 26 Benutzer-LED
// LED-Pin definieren (typischerweise PA5 für die meisten STM32 Nucleo-Boards)
const int ledPin = LED_BUILTIN;

void setup() {
  // Serielle Kommunikation initialisieren
  Serial.begin(9600); // 9600 Baud
  Serial.println(F("Bitte Zeichen eingeben:"));

  // LED-Pin als Ausgang setzen
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // Prüfen, ob Daten zum Lesen verfügbar sind
  if (Serial.available() > 0) {
    // Ein Zeichen lesen
    char c = Serial.read();

    // Zeichen zurücksenden
    Serial.write(c);

    // LED umschalten (Toggle)
    digitalWrite(ledPin, !digitalRead(ledPin));
  }
}
#endif