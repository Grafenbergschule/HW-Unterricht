#define HARDWARE_I2C true

#include <Arduino.h>
#if HARDWARE_I2C
  #include <LiquidCrystal_PCF8574.h>
  // I2C-Display-Objekt
  LiquidCrystal_PCF8574 lcd(0x27); // I2C-Adresse des Displays

  // Funktion: I2C-Display initialisieren
  void initI2CDisplay()
  {
    Wire.setSCL(PB8);
    Wire.setSDA(PB9);
    lcd.begin(16, 2);
    lcd.setBacklight(255);
  }
#else
  #include "LiquidCrystal_PCF8574_SoftWire.h"
  SoftWire wire(PA12, PA11);
  LiquidCrystal_PCF8574_SoftWire lcd(0x27); // set the LCD address to 0x27

  void initI2CDisplay() {
      wire.begin(); 
      wire.setClock(100000); // I2C speed 100kHz 
      lcd.begin(16, 2,wire); // initialize the lcd for a 16 chars and 2 line
      lcd.setBacklight(255); 
  }
#endif
