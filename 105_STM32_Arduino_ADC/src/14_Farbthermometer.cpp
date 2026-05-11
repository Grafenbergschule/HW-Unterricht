#if 1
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

void regulateLEDs(float wert, float grenzwert, long port)
{
  if (wert > grenzwert + 0.2)
  {
    digitalWrite(port, HIGH); 
  }
  else if (wert < grenzwert -0.2)
  {
    digitalWrite(port, LOW); 
  }
}

float errechneSpannung(float rohwandelwert)
{
  float spannung = rohwandelwert/4095; 
  spannung = spannung * 3.3; 

  return spannung; 
}



void setup()
{
  initLCD();
  analogReadResolution(12); 

  pinMode(PA0, INPUT_ANALOG);

  GPIOC->MODER &= ~0xFFFFFFFF;
  GPIOC->MODER |= 0x55555555;

  GPIOB->MODER &= ~0xFFFFFFFF;
  GPIOB->MODER |= 0x55555555;


}

void loop()
{
  float Poti_Roh = analogRead(PA0); // Potiwert lesen 2^12= 0...4095

  float Poti_Span = errechneSpannung(Poti_Roh); 
  
  lcdWrite("Poti: " + String(Poti_Span) + "V", ""); 

  GPIOC->ODR = 0x0000; 
  GPIOB->ODR = 0x0000; 

  delay(50);



}

#endif