#if 0

#include <Arduino.h>
#include <LiquidCrystal_PCF8574.h>

LiquidCrystal_PCF8574 lcd(0x27);

void initLCD(void)
{
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setBacklight(255);
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(1000);
}

void lcdWrite(String z1, String z2)
{
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(z1);
  lcd.setCursor(0, 1);
  lcd.print(z2);
}

volatile int zustand; // Sicherstellen, dass der Compiler die Variable nicht optimiert
enum zustaende
{
  AUS = 0,
  ZAEHLEN = 1,
  rst = 2
};

int anzahlImpulse = 0;

void isrPB0Aus()
{
  zustand = AUS;
}

void isr_PB3Zaehlen()
{
  zustand = ZAEHLEN;
}

void isr_PB4_Reset()
{
  zustand = rst;
}

void setup()
{
  initLCD();
  analogReadResolution(12);

  attachInterrupt(digitalPinToInterrupt(PB0), isrPB0Aus, RISING);
  attachInterrupt(digitalPinToInterrupt(PB3), isr_PB3Zaehlen, RISING);
  attachInterrupt(digitalPinToInterrupt(PB4), isr_PB4_Reset, RISING);
  attachInterrupt(digitalPinToInterrupt(PA1), isr_PB4_Reset, RISING); //stehen geblieben
  pinMode(PA1, INPUT_PULLDOWN);
  pinMode(PB0, INPUT_PULLDOWN);
  pinMode(PB3, INPUT_PULLDOWN);
  pinMode(PB4, INPUT_PULLDOWN);

  RCC->AHBENR |= (1 << 2);

  GPIOC->MODER &= ~0xFFFFFFFF;
  GPIOC->MODER |= 0x55555555;
}

void loop()
{

  if (zustand == ZAEHLEN)
  {
    if (digitalRead(PA1) == HIGH)
    {
      anzahlImpulse++;
      while (digitalRead(PA1) == HIGH)
      {
      } // Warten, bis der Pin wieder LOW ist, um Mehrfachzählungen zu vermeiden
    }
    lcdWrite("Impulse:", String(anzahlImpulse));
  }
  if (zustand == AUS)
  {
    lcdWrite("Stopped", "");
  }
  else if (zustand == rst)
  {
    anzahlImpulse = 0; // Impulszähler zurücksetzen
    lcdWrite("Impulse:", String(anzahlImpulse));
  }

  delay(500);
  // put your main code here, to run repeatedly:
}

#endif
