#if 0
#include <Arduino.h>
#include <SPI.h>

const int SCK_P = PB3;
const int MISO_P = PB6;
const int MOSI_P = PB5;
const int CS_P = PB2;

const unsigned char Seg_7_Zahlen[] = {0x7E, 0x30, 0x6D, 0x79, 0x33, 0x5B, 0x5F, 0x70, 0x7F, 0x7B};
unsigned char Seg[] = {1, 2, 3, 4, 5, 6, 7, 8};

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
  // 1. Alle Spalten (1-8) zuerst ausschalten (leeren)
  for (int i = 1; i <= 8; i++)
  {
    send_data(i, 0x00);
  }

  // 2. Decode Mode: AUS (WICHTIG für Matrix)
  send_data(0x09, 0x00); //

  // 3. Helligkeit: Mittelwert (0x00 bis 0x0F möglich)
  send_data(0x0A, 0x0F); //

  // 4. Scan Limit: Alle 8 Spalten aktivieren
  send_data(0x0B, 0x07); //

  // 5. Shutdown Register: Normaler Betrieb an
  send_data(0x0C, 0x01); //

  // 6. Display Test: Aus
  send_data(0x0F, 0x00); //
}

void writeMatrix(int row, int col)
{
  // Convert row and column to MAX7219 addressing
  // Row corresponds to the register address (1-8)
  // Column corresponds to the data byte, where each bit represents a column
  int data = 1 << (col - 1); // Shift bit to the correct column (1-based index)
  send_data(row, data);      // Send row (register) and data (column bit)
}

unsigned long previousMillis = 0; // Stores the last time the display was updated
const long interval = 10;         // Update interval in milliseconds

void setup()
{
  pinMode(CS_P, OUTPUT); // Configure CS_P as output
  digitalWrite(CS_P, HIGH);

  SPI_1.begin();
  SPI_1.setBitOrder(MSBFIRST);
  SPI_1.setClockDivider(SPI_CLOCK_DIV32);
  SPI_1.setDataMode(SPI_MODE0);

  delay(100);
  init_Matrix();
}

void loop()
{
  writeMatrix(1, 1);
  writeMatrix(1, 8);
  writeMatrix(8, 1);
  writeMatrix(8, 8);
}

#endif
