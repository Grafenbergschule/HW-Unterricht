#include <Arduino.h>
#include <ESP8266_AT_WebServer.h>
#include "Settings.h"
#include "DisplayInit.h"
#include "WifiConnect.h"

// Webserver-Objekt erstellen, lauscht auf Port 80 (Standard НТТР-Port)
ESP8266_AT_WebServer server(80);
volatile bool buttonEvent = false;
volatile float voltage = 0.0;

// Funktion: JavaScript-Code für automatisches Neuladen der Seite generieren
String getJavaScript() {
  // JavaScript das die Seite alle 5 Sekunden (5000ms) automatisch aktualisiert
  String script = "\
<script>\n\
function timedRefresh(timeoutPeriod) {\n\
  setTimeout(function () { window.location.reload(); }, timeoutPeriod);\n\
}\n\
timedRefresh(5000);\n\
</script>";
  return script;
}

// Funktion: HTML-Code für die Hauptseite generieren
String getRootPage()
{

  // Statische Variable zählt Seitenaufrufe (bleibt zwischen Aufrufen erhalten)
  static int pageRequests = 0;
  pageRequests++; // Bei jedem Aufruf um 1 erhöhen
  // Betriebszeit in Sekunden berechnen (millis() liefert Millisekunden seit Start)
  int upTime = millis() / 1000;
  // Character-Array für HTML-Seite (max. 400 Zeichen)
  char page[400];
  // HTML-Code mit sprintf formatieren und in Array schreiben
  int count = sprintf(page, "\
    <!DOCTYPE html>\n\
    <html>\n\
      <head> \n\
        <title>First Webpage</title>\n\
      </head>\n\
      <body>\n\
        <h1>Hello from Nucleo-System</h1>\n\
        <p>Page requests: %d</p>\n\
        <p>Up Time: %02d:%02d</p>\n\
        <p>Button Event: %d</p>\n\
        <p>Voltage: %.2f V</p>\n\
      </body>\n\
    </html>\n",
  pageRequests, upTime / 60, upTime % 60, buttonEvent, voltage); // Minuten:Sekunden
  // Debug-Ausgabe (auskommentiert): Zeigt Anzahl geschriebener Zeichen
  // Serial.print("**count: "+String(count)+"**");
  // Character-Array in String konvertieren und zurückgeben
  return String(page);
}

// Funktion: HTML-Code für 404-Fehlerseite generieren
String getNotFoundPage()
{
  // HTML-Seite als string-Literal mit Zeilenumbrüchen (\n)
  String page = "\
    <!DOCTYPE html>\n\
    <html>\n\
      <head> \n\
        <title>404 Not Found</title>\n\
      </head>\n\
      <body>\n\
        <h1>Page Not Found</h1>\n\
        <a href=\"/\">back to root page</a>\n\
      </body>\n\
    </html>\n";
  return page;
}

// Handler-Funktion: Wird aufgerufen, wenn Root-URL "/" angefragt wird
void handleRoot()
{
  String page = getRootPage();
  page.replace("</body>", getJavaScript() + "</body>");
  server.send(200, "text/html", page);
}

// Handler-Funktion: Wird aufgerufen, wenn nichtexistierende URL angefragt wird
void handleNotFound()
{
  // HTTP-Response senden: Status 404 (Not Found), Content-Type HTML, Fehlerseite
  server.send(404, "text/html; charset=utf-8", getNotFoundPage());
}

void buttonStateChanged()
{
  buttonEvent = digitalRead(PB0) == HIGH;
}

void setup()
{
  // Serielle Schnittstelle für Debug-Ausgaben starten (115200 Baud)
  Serial.begin(115200);

  // WLAN-Verbindung herstellen (Funktion aus WifiConnect.h)
  connectToWiFi();

  // I2C LCD Display initialisieren (Funktion aus DisplayInit.h)
  initI2CDisplay();

  // Erhaltene IP-Adresse auf dem LCD anzeigen
  lcd.print(WiFi.localIP());

  // Webserver konfigurieren und starten
  server.on("/", handleRoot);          // Handler für Root-URL registrieren
  server.onNotFound(handleNotFound);   // Handler für nicht existierende URLs registrieren
  server.begin();                      // Webserver starten
  Serial.println("Server started");    // Bestätigung auf Serial Monitor ausgeben

  pinMode(PA0, INPUT_ANALOG); // Set PA0 as analog input for ADC
  analogReadResolution(12); // Set ADC resolution to 12 bits

  pinMode(PB0, INPUT_PULLDOWN); // Button wired between PB0 and 3.3 V
  attachInterrupt(digitalPinToInterrupt(PB0), buttonStateChanged, CHANGE);
}

float calculateVoltage()
{
  int analogValue = analogRead(PA0); // Read the analog value from PA0
  float voltage = (analogValue / 4095.0) * 3.3; // Convert to voltage (assuming 12-bit ADC and 3.3V reference)
  return voltage;
}

void loop()
{
  noInterrupts();
  bool currentButtonEvent = buttonEvent;
  interrupts();

  static bool previousButtonEvent = false;
  if (currentButtonEvent != previousButtonEvent)
  {
    Serial.println(currentButtonEvent ? "Button pressed!" : "Button released!");
    previousButtonEvent = currentButtonEvent;
  }

  // Eingehende HTTP-Anfragen verarbeiten (muss ständig aufgerufen werden)
  server.handleClient();

  // Analogwert auf Serial Monitor ausgeben
  voltage = calculateVoltage();
  Serial.println(voltage);
}