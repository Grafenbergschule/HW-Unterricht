#if 0
#include <Arduino.h>
#include <SPI.h>

const int SCK_P = PB3;
const int MISO_P = PB6;
const int MOSI_P = PB5;
const int CS_P = PB2;

const int LED_P = PA5;

const int Button_P = PB0;
// KORREKTUR: volatile hinzugefügt, falls du später doch ISR nutzt
volatile bool buttonState = false;
int matrix[8][8] = {0}; // Beispielmatrix, die du nach Bedarf füllen kannst

// 2D-Array: [Reihe][Spalte]
// 1 = LED an, 0 = LED aus
const uint8_t muster_X[8][8] = {
    {1, 0, 0, 0, 0, 0, 0, 1}, // Reihe 1
    {0, 1, 0, 0, 0, 0, 1, 0}, // Reihe 2
    {0, 0, 1, 0, 0, 1, 0, 0}, // Reihe 3
    {0, 0, 0, 1, 1, 0, 0, 0}, // Reihe 4
    {0, 0, 0, 1, 1, 0, 0, 0}, // Reihe 5
    {0, 0, 1, 0, 0, 1, 0, 0}, // Reihe 6
    {0, 1, 0, 0, 0, 0, 1, 0}, // Reihe 7
    {1, 0, 0, 0, 0, 0, 0, 1}  // Reihe 8
};

// 2D-Array: [Reihe][Spalte]
// 1 = LED an, 0 = LED aus
const uint8_t muster_O[8][8] = {
    {0, 0, 1, 1, 1, 1, 0, 0}, // Reihe 1: Oben (Mitte betont)
    {0, 1, 0, 0, 0, 0, 1, 0}, // Reihe 2: Seiten fangen an
    {1, 0, 0, 0, 0, 0, 0, 1}, // Reihe 3: Volle Breite
    {1, 0, 0, 0, 0, 0, 0, 1}, // Reihe 4
    {1, 0, 0, 0, 0, 0, 0, 1}, // Reihe 5
    {1, 0, 0, 0, 0, 0, 0, 1}, // Reihe 6
    {0, 1, 0, 0, 0, 0, 1, 0}, // Reihe 7
    {0, 0, 1, 1, 1, 1, 0, 0}  // Reihe 8: Unten (Mitte betont)
};

SPIClass SPI_1(PB5, PB4, PB3);

void send_data(unsigned char MSB, unsigned char LSB)
{
  digitalWrite(CS_P, LOW);
  SPI_1.transfer(MSB);
  SPI_1.transfer(LSB);
  digitalWrite(CS_P, HIGH);
}

void init_Matrix()
{
  for (int i = 1; i <= 8; i++)
  {
    send_data(i, 0x00);
  }
  send_data(0x09, 0x00); // Decode Mode: Off
  send_data(0x0A, 0x0F); // Intensity: Max [cite: 320]
  send_data(0x0B, 0x07); // Scan Limit: All digits [cite: 322]
  send_data(0x0C, 0x01); // Shutdown: Normal Operation [cite: 315]
  send_data(0x0F, 0x00); // Display Test: Off [cite: 326]
}

void writeMatrix(int row, int col)
{
  int data = 1 << (col - 1);
  send_data(row, data);
}

void writeMatrixArray(const uint8_t matrix[8][8]) // [row][col]
{
  for (int row = 0; row < 8; row++)
  {
    unsigned char data = 0;
    for (int col = 0; col < 8; col++)
    {
      if (matrix[row][col] == 1) // Angenommen, die Matrix enthält 1 für ON und 0 für OFF
      {
        data |= (1 << col); // Setze das entsprechende Bit
      }
    }
    send_data(row + 1, data); // Zeilenindex beginnt bei 1
  }
}

// ISR bleibt leer oder wird entfernt, um Konflikte zu vermeiden
void ISR_Button()
{
  buttonState = digitalRead(Button_P);
  // Für stabiles Polling lassen wir die ISR erst mal weg
}

void setup()
{
  pinMode(LED_P, OUTPUT);
  pinMode(CS_P, OUTPUT);
  digitalWrite(CS_P, HIGH);

  // WICHTIG: Passend zu deiner Hardware (PULLDOWN oder PULLUP)
  pinMode(Button_P, INPUT_PULLDOWN);
  attachInterrupt(digitalPinToInterrupt(Button_P), ISR_Button, CHANGE); // Interrupt bei Änderung des Tasterzustands

  // SPI Initialisierung
  SPI_1.begin();
  SPI_1.setBitOrder(MSBFIRST);
  // Falls SPI_CLOCK_DIV32 Fehler wirft, durch 32000000 ersetzen
  SPI_1.setClockDivider(SPI_CLOCK_DIV32);
  SPI_1.setDataMode(SPI_MODE0);

  Serial.begin(115200);
  Serial.println("Setup complete.");

  delay(100);
  init_Matrix();
}

void loop()
{
  // Matrix-Anzeige (Ecken)
  /*writeMatrix(1, 1);
  writeMatrix(1, 8);
  writeMatrix(8, 1);
  writeMatrix(8, 8);*/

  if (buttonState == HIGH)
  {
    digitalWrite(LED_P, HIGH);
    writeMatrixArray(muster_X); // Muster X anzeigen
  }
  else
  {
    digitalWrite(LED_P, LOW);
    writeMatrixArray(muster_O); // Muster X anzeigen
  }

  // Kleines delay (10ms) ist okay für Stabilität, aber keine 500ms!
  delay(10);
}

#endif