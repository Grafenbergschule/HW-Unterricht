#if 0

#include <LiquidCrystal_PCF8574.h>

// LCD initialisieren (I2C-Adresse 0x27)
LiquidCrystal_PCF8574 lcd(0x27);

// Definiere die Pins für Zeilen und Spalten der Matrix-Tastatur
const int spaltenPins[4] = {PC4, PC5, PC6, PC7}; // Spalten an digitalen Pins
const int zeilenPins[4] = {PC0, PC1, PC2, PC3};   // Zeilen an digitalen Pins

// Tastenmatrix definieren
char tastenMatrix[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Initialisiere den LCD-Bildschirm
void lcdInit() {
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setBacklight(255);
  lcd.setCursor(0, 0);
  lcd.print("Taste:");
}

// Funktion zur Erkennung der gedrückten Taste
char tasteErkennen(int row, int col) {
  return tastenMatrix[row][col];
}

// Funktion zur Konfiguration der Pins
void konfigurierePins() {
  for (int i = 0; i < 4; i++) {
    pinMode(spaltenPins[i], INPUT_PULLUP);
    pinMode(zeilenPins[i], OUTPUT);
    digitalWrite(zeilenPins[i], HIGH);
  }
}

// Funktion zur Steuerung der Zeilen (Open Drain Verhalten)
void setzeZeile(int aktiveZeile) {
  for (int i = 0; i < 4; i++) {
    if (i == aktiveZeile) {
      pinMode(zeilenPins[i], OUTPUT);
      digitalWrite(zeilenPins[i], LOW);
    } else {
      pinMode(zeilenPins[i], INPUT);
    }
  }
}

// Funktion zum Prüfen, ob eine Taste gedrückt wurde
bool tasteGedrueckt(int row, int &gedrueckteSpalte) {
  setzeZeile(row);
  for (int col = 0; col < 4; col++) {
    if (digitalRead(spaltenPins[col]) == LOW) {
      gedrueckteSpalte = col;
      return true;
    }
  }
  return false;
}

void setup() {
  lcdInit();
  konfigurierePins();
}

void loop() {
  int gedrueckteSpalte = -1;
  bool tasteErkannt = false;
  for (int row = 0; row < 4; row++) {
    if (tasteGedrueckt(row, gedrueckteSpalte)) {
      char taste = tasteErkennen(row, gedrueckteSpalte);
      lcd.setCursor(6, 0);
      lcd.print(taste);
      delay(200); // Kurze Entprellung
      tasteErkannt = true;
      break;
    }
  }
  if (!tasteErkannt) {
    lcd.setCursor(6, 0);
    lcd.print(" ");
  }
}

#endif 