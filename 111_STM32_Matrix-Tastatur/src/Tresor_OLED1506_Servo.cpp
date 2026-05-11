#if 1

#include <Arduino.h>
#include <LiquidCrystal_PCF8574.h>

// LCD initialisieren (I2C-Adresse 0x27)
LiquidCrystal_PCF8574 lcd(0x27);

// Definiere die Pins für Zeilen und Spalten der Matrix-Tastatur
const int spaltenPins[4] = {PC4, PC5, PC6, PC7}; // Spalten an digitalen Pins
const int zeilenPins[4] = {PC0, PC1, PC2, PC3};   // Zeilen an digitalen Pins

const int ServoPin = PA6;
const int PotiPin = PA0; 
int in_servo = 0; 
int out_servo = 0; 

String passwort = "123A";
String eingabe = "";  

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

void lcdWrite(String z1, String z2)
{
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(z1);
  lcd.setCursor(0, 1);
  lcd.print(z2);
}

void initServoPins()
{
  pinMode(ServoPin, OUTPUT);
  pinMode(PotiPin, INPUT); 
  analogWriteFrequency(50);
  analogWriteResolution(14);
  analogReadResolution(12); 
}

void regulateServo()
{
  in_servo = analogRead(PotiPin); 
  in_servo = map(in_servo, 0, 4095, 500, 2500); 
  out_servo = map(in_servo, 1, 20000, 0, 16383); 

  analogWrite (ServoPin, out_servo); 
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

  pinMode (PB0, OUTPUT);  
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

void passwortEingeben(String &eingabe)
{
  int gedrueckteSpalte = -1;
  bool tasteErkannt = false;
  for (int row = 0; row < 4; row++) {
    if (tasteGedrueckt(row, gedrueckteSpalte)) {
      char taste = tasteErkennen(row, gedrueckteSpalte);
      eingabe += taste; 
      delay(200); 
    }
  }
}

bool passwortKorrekt()
{
  if (eingabe=passwort)
  {
    return true; 
  }
  else 
  {
    return false; 
  }
}

void setup() {
  lcdInit();
  initServoPins();
  konfigurierePins();
}

void loop() {
  passwortEingeben(eingabe); 
  lcdWrite(eingabe, String(out_servo)); 
  regulateServo();
  if (passwortKorrekt())
  {
    digitalWrite(PB0, HIGH); 
  }
  else (passwortKorrekt)
  {
    digitalWrite(PB0, LOW); 
  }
  delay(20); 
}

#endif 