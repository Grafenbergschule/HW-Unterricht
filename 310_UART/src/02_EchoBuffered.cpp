#if 0  // preprocessor switch 0 = don't compile, 1 = compile
#include <Arduino.h>

// Die STM32L152RE mit Arduino Framework hat eine HardwareSerial-Schnittstelle
// LED-Pin für STM32L152RE mit Arduino Framework
const int LED_PIN = PA5;

void setup() {
	// Für die Standardeinstellung von 8N1 verwenden wir:
	// Serial.begin(9600);

	// Für benutzerdefinierte Einstellungen können wir Parameter angeben:
	// 1. Möglichkeit: Vollständige Konfiguration mit einer Zeile
	// Verfügbare Optionen für den zweiten Parameter (config):
	// SERIAL_8N1 (8 Datenbits, keine Parität, 1 Stoppbit) - Standard
	// SERIAL_8N2 (8 Datenbits, keine Parität, 2 Stoppbits)
	// SERIAL_8E1 (8 Datenbits, gerade Parität, 1 Stoppbit)
	// SERIAL_8E2 (8 Datenbits, gerade Parität, 2 Stoppbits)
	// SERIAL_8O1 (8 Datenbits, ungerade Parität, 1 Stoppbit)
	// SERIAL_8O2 (8 Datenbits, ungerade Parität, 2 Stoppbits)

	// Beispiel: 9600 Baud, 8 Datenbits, gerade Parität, 1 Stoppbit
	Serial.begin(9600, SERIAL_8E1);

	// Initialisiere den LED-Pin als Ausgang
	pinMode(LED_PIN, OUTPUT);
}

void loop() {
	char buffer[10];
	// Wenn Daten verfügbar sind
	if (Serial.available() > 0) {
		// Lese empfangene Bytes (maximal 10)
		int num = Serial.readBytes(buffer, sizeof(buffer));
		// Sende empfangene Bytes zurück
		Serial.write(buffer, num);

		// LED-Zustand umschalten
		digitalWrite(LED_PIN, !digitalRead(LED_PIN));
	}
}

#endif

// 02_EchoBuffered.cpp
