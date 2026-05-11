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

void setup()
{
  initLCD();
  analogReadResolution(12); 
}

void loop()
{

  int rohwandelwert = analogRead(PA0); // Potiwert lesen 2^12= 0...4095
  
  lcdWrite("Rohwert:", String(rohwandelwert)); 



  delay(50);
}

#endif