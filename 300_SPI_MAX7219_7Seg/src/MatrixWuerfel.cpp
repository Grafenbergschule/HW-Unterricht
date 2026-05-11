#include <Arduino.h>

class MatrixWuerfel {
private:
    // Das 3D-Array bleibt privat, damit niemand von außen darin herumpfuscht
    static const uint8_t muster[6][8][8];

public:
    // Konstruktor
    MatrixWuerfel() {}

    // Diese Funktion gibt uns den Zugriff auf eine bestimmte Augenzahl (1-6)
    // Wir geben einen Zeiger auf das 2D-Array der entsprechenden Seite zurück
    const uint8_t (*getMuster(int augenzahl))[8] {
        if (augenzahl < 1) augenzahl = 1;
        if (augenzahl > 6) augenzahl = 6;
        return muster[augenzahl - 1];
    }
};

// Definition des Arrays (vollständig ausgefüllt für alle 6 Würfelseiten)
const uint8_t MatrixWuerfel::muster[6][8][8] = {
    // Muster für Augenzahl 1
    {{0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,1,1,0,0,0}, {0,0,0,1,1,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}},
    // Muster für Augenzahl 2
    {{0,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {1,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}},
    // Muster für Augenzahl 3
    {{0,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,1,1,0,0,0}, {0,0,0,1,1,0,0,0}, {0,0,0,0,0,0,0,0}, {1,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}},
    // Muster für Augenzahl 4
    {{1,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {1,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}},
    // Muster für Augenzahl 5
    {{1,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,1,1,0,0,0}, {0,0,0,1,1,0,0,0}, {0,0,0,0,0,0,0,0}, {1,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}},
    // Muster für Augenzahl 6
    {{1,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}, {1,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}, {1,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}, {1,0,0,0,0,0,0,1}, {0,0,0,0,0,0,0,0}}
};