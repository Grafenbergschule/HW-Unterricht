#if 0
#include <Arduino.h>
#include <ezButton.h>
// * Taster-Entprellung für den STM32L152RE mit Arduino Framework
// * Für Taster TB0_P (active high mit internem Pull-Down)
// Pin-Definition für den Taster TB0_P
// Bitte durch den tatsächlichen Pin ersetzen, an dem TB0_P angschlossen ist 
// Parameter für die Entprellung
const int ledC0_P = PC0; 
const int t01 = PB0; 

ezButton button(PB0); 

const unsigned long ENTPRELL_ZEIT = 50; // Entprellungszeit in Millisekunden



void setup()
{
  // Serielle Kommunikation initialisieren
  Serial.begin(115200);
  Serial.println("Taster-Entprellung Programm gestartet");
  // Taster-Pin konfigurieren mit internem Pull-Down-Widerstand
  pinMode(ledC0_P, OUTPUT); 


  button.setDebounceTime(ENTPRELL_ZEIT); 

}
// Funktion, die aufgerufen wird, wenn der Taster gedrückt wird
void tasterAktionGedrueckt()
{
  digitalWrite(ledC0_P, HIGH); 

  // Hier Ihre Aktion einfügen
  // Beispiel: LED einschalten oder andere Aktionen ausführen
}
// Funktion, die aufgerufen wird, wenn der Taster losgelassen wird
void tasterAktionLosgelassen()
{
  digitalWrite(ledC0_P, LOW); 
  // Hier Ihre Aktion einfügen
  // Beispiel: LED ausschalten oder andere Aktionen ausführen
}



void loop()
{
  button.loop(); 
  if (button.getState() == HIGH)
  {
    digitalWrite(ledC0_P, HIGH); 

  }

}

#endif