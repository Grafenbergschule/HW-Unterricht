#if 1
#include <Arduino.h>
#include <LiquidCrystal_PCF8574.h>

LiquidCrystal_PCF8574 lcd(0x27);

const int PWM_FREQUENZ = 1000;
const int PWM_AUFLOESUNG = 8;
const int INB = PC7; // rechts
const int INA = PC8; // links

int sensorValue = 0; 
int pwmWert = 0; 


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

enum Laufmodus
{
  RECHTS,
  LINKS,
  STOPP
};

volatile enum Laufmodus laufmodus = STOPP;

void isr_Rechtslauf()
{
  laufmodus = RECHTS;
}

void isr_Linkslauf()
{
  laufmodus = LINKS;
}

void isr_Stopp()
{
  laufmodus = STOPP;
}


void setup()
{
  pinMode(INA, OUTPUT);
  pinMode(INB, OUTPUT);
  pinMode(PA0, INPUT);
  pinMode(PB0, INPUT_PULLDOWN);
  pinMode(PB3, INPUT_PULLDOWN);
  pinMode(PB4, INPUT_PULLDOWN);

  analogWriteFrequency(PWM_FREQUENZ);
  analogWriteResolution(PWM_AUFLOESUNG);

  Serial.begin(115200);
  analogReadResolution(12); // 12 Bit Auflösung

  initLCD();

  attachInterrupt(digitalPinToInterrupt(PB0), isr_Rechtslauf, FALLING);
  attachInterrupt(digitalPinToInterrupt(PB3), isr_Linkslauf, FALLING);
  attachInterrupt(digitalPinToInterrupt(PB4), isr_Stopp, FALLING);
}

void loop()
{
  int sensorValue = analogRead(PA0);
  int pwmWert = map(sensorValue, 0, 4095, 0, 255); // 0-255

  lcdWrite("Modus: " + String(laufmodus), "");

  float anzBalken = (pwmWert+1)/16; 

  for (int i=0; i<anzBalken; i++)
  {
    lcd.setCursor(i, 1); 
    lcd.write(255);  
  }

  delay(20); 

  if (laufmodus == RECHTS)
  {
    analogWrite(INB, pwmWert);
    analogWrite(INA, 0);
  }
  else if (laufmodus == LINKS)
  {
    analogWrite(INA, pwmWert);
    analogWrite(INB, 0);
  }
  else if (laufmodus == STOPP)
  {
    analogWrite(INA, 0);
    analogWrite(INB, 0);
  }


}

#endif