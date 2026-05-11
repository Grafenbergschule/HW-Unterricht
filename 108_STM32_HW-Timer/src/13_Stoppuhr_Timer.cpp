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

enum zustaende
{
  LAEUFT = 0,
  STOP = 1,
  RST = 2
};

int zustand = LAEUFT;

String Str_zustand = ""; 

static HardwareTimer timer2(TIM2);

int zehntelSekunden = 0;
int sekunden = 0;
int minuten = 0;

void isr_Timer_0_1s()
{
  zehntelSekunden++;
  if (zehntelSekunden>9)
  {
    sekunden++;
    zehntelSekunden = 0;  
  }
  if (sekunden>59)
  {
    minuten++; 
    sekunden = 0; 
  }
}

void isr_Start_Timer()
{
  timer2.resume(); 
  zustand = LAEUFT;
}

void isr_Stop_Timer()
{
  timer2.pause(); 
  zustand = STOP;
}

void isr_Rst()
{
  zehntelSekunden = 0; 
  sekunden = 0; 
  minuten = 0; 
}

void initTimers()
{
  timer2.setPrescaleFactor(31999);        // Inkrementzeit = 1ms
  timer2.setOverflow(100);                // 100ms
  timer2.attachInterrupt(isr_Timer_0_1s); // ISR mit Timer verbinden
}

void setup()
{
  initLCD();
  initTimers();
  timer2.resume();	

  pinMode(PB0, INPUT_PULLDOWN); 
  pinMode(PB3, INPUT_PULLDOWN);
  pinMode(PC13, INPUT_PULLDOWN); 

  attachInterrupt(digitalPinToInterrupt(PB0), isr_Start_Timer, RISING); 
  attachInterrupt(digitalPinToInterrupt(PB3), isr_Stop_Timer, RISING); 
  attachInterrupt(digitalPinToInterrupt(PC13), isr_Rst, RISING); 
}

void loop()
{
  if (zustand == LAEUFT)
  {
    Str_zustand = "Timer läuft"; 
  }
  else if (zustand == STOP)
  {
    Str_zustand = "Timer gestoppt"; 
  }

  lcdWrite(String(minuten) + ":" + String(sekunden) + "." + String(zehntelSekunden), Str_zustand);
  delay(100); 
}
#endif