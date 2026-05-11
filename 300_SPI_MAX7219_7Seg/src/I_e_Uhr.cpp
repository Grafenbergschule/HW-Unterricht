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

void init_7Seg()
{
  send_data(0x01, 0x00); // Segment Default Value 0
  send_data(0x02, 0x00); // Segment Default Value 0
  send_data(0x03, 0x00); // Segment Default Value 0
  send_data(0x04, 0x00); // Segment Default Value 0
  send_data(0x05, 0x00); // Segment Default Value 0
  send_data(0x06, 0x00); // Segment Default Value 0
  send_data(0x07, 0x00); // Segment Default Value 0
  send_data(0x08, 0x00); // Segment Default Value 0

  send_data(0x09, 0x00); // No-decode mode
  send_data(0x0A, 0x0C); // Intensity 13/16
  send_data(0x0B, 0x07); // alle Segmente werden angesteuert
  send_data(0x0C, 0x01); // Wake up the chip (Normal operation mode)
  send_data(0x0F, 0x00); // disable display test
}

void writeNumber(int number)
{
  int [8] 
  int einer = number % 10; 
  int zehner = (number / 10) % 10; 
  int hunderter = (number / 100) % 10; 
  int tausender = (number / 1000) % 10; 

  for (int s = 0; s < 8; s++) // to through segments
  {
    send_data(Seg[s]);
  }
}

void setup()
{
  pinMode(CS_P, OUTPUT); // Configure CS_P as output

  SPI_1.begin();
  SPI_1.setBitOrder(MSBFIRST);
  SPI_1.setClockDivider(SPI_CLOCK_DIV32);
  SPI_1.setDataMode(SPI_MODE0);

  init_7Seg(); // Corrected function call
}

void loop()
{
  writeNumber(1234); 
}

#endif
