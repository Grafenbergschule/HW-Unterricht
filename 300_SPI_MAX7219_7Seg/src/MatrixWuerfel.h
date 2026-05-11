#ifndef MATRIX_WUERFEL_H
#define MATRIX_WUERFEL_H

#include <Arduino.h>

/**
 * Klasse zur Verwaltung der Würfel-Muster für eine 8x8 LED-Matrix.
 * Unterstützt die Augenzahlen 1 bis 6 für die Zusatzaufgabe j. [cite: 172]
 */
class MatrixWuerfel {
  private:
    // Statisches 3D-Array: Verbraucht nur einmal Speicher für alle Instanzen.
    // Aufbau: [6 Würfelseiten][8 Reihen][8 Spalten]
    static const uint8_t muster[6][8][8];

  public:
    // Konstruktor
    MatrixWuerfel();

    /**
     * Gibt einen Zeiger auf das 2D-Muster einer bestimmten Augenzahl zurück.
     * @param augenzahl Die gewünschte Zahl (1 bis 6).
     * @return Zeiger auf das 8x8 Array der LEDs.
     */
    const uint8_t (*getMuster(int augenzahl))[8];
};

#endif