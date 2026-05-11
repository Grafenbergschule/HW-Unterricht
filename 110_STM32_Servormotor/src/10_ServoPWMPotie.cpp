#if 1
#include <Arduino.h>
#include <LiquidCrystal_PCF8574.h>

LiquidCrystal_PCF8574 lcd(0x27);

const int ServoPin = PA6;
const int PotiPin = PA0; 
int in_servo = 0; 
int out_servo = 0; 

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

void regulateServo()
{
  in_servo = analogRead(PotiPin); 
  lcdWrite(String(in_servo), ""); 
  in_servo = map(in_servo, 0, 4095, 500, 2500); 
  lcdWrite("", String(in_servo)); 
  out_servo = map(in_servo, 1, 20000, 0, 16383); 

  analogWrite (ServoPin, out_servo); 
}

void initServo()
{
  pinMode(ServoPin, OUTPUT);
  pinMode(PotiPin, INPUT); 
  analogWriteFrequency(50);
  analogWriteResolution(14);
  analogReadResolution(12); 
}

void setup()
{
  initServo(); 
  initLCD(); 
}

void loop()
{
  regulateServo(); 
  delay(20); 
}

#endif