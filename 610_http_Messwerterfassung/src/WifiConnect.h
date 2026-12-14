#define ACTIVATE_PD_RST true
#include <HardwareSerial.h>
HardwareSerial Serial3(PB11, PB10); // RX, TX

// Funktion: Mit dem WLAN verbinden
void connectToWiFi()
{
#if ACTIVATE_PD_RST
  pinMode(PB13, OUTPUT);
  // ESP-01 ch_pd auf HIGH
  digitalWrite(PB13, HIGH);
  pinMode(PB12, OUTPUT);
  // ESP-01 RST pulsen
  digitalWrite(PB12, LOW);
  delay(100);
  digitalWrite(PB12, HIGH);
#endif
  // WiFi-Initialisierung
  Serial3.begin(115200); // ESP-01 Verbindung
  WiFi.init(&Serial3);

  if (WiFi.status() == WL_NO_SHIELD)
  {
    Serial.println("WiFi-Modul nicht gefunden!");
    lcd.clear();
    lcd.print("ESP Error!");
    while (true)
      ;
  }

  Serial.println("Verbinde mit WiFi...");
  int status = WiFi.begin(ssid, pass);

  while (status != WL_CONNECTED)
  {
    delay(1000);
    Serial.print(".");
    status = WiFi.begin(ssid, pass);
  }

  Serial.println("\nWifi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}
