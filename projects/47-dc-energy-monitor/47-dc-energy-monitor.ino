#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define CURRENT_PIN 34
#define VOLTAGE_PIN 35

#define SHUNT_RESISTANCE 1.0
#define DIVIDER_RATIO 2.0

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

float supplyVoltage = 0;
float loadVoltage = 0;
float shuntVoltage = 0;
float current = 0;
float power = 0;

double energy = 0;

unsigned long lastUpdate = 0;

// Average ADC readings to reduce noise
float readVoltage(int pin) {
  unsigned long sum = 0;

  for (int i = 0; i < 32; i++) {
    sum += analogReadMilliVolts(pin);
    delayMicroseconds(200);
  }

  return sum / 32000.0;
}

void updateEnergy() {
  unsigned long now = millis();
  unsigned long elapsed = now - lastUpdate;
  lastUpdate = now;

  // Measure supply voltage
  supplyVoltage = readVoltage(VOLTAGE_PIN)
                  * DIVIDER_RATIO;

  // Measure voltage across shunt resistor
  shuntVoltage = readVoltage(CURRENT_PIN);

  // Calculate current using Ohm's law
  current = shuntVoltage / SHUNT_RESISTANCE;

  // Calculate actual load voltage
  loadVoltage = supplyVoltage - shuntVoltage;

  if (loadVoltage < 0)
    loadVoltage = 0;

  // Calculate power in watts
  power = loadVoltage * current;

  // Accumulate energy in Wh
  energy += power * elapsed / 3600000.0;

  // OLED display
  display.clearDisplay();
  display.setTextSize(1);

  display.setCursor(10, 2);
  display.println("DC ENERGY MONITOR");

  display.setCursor(5, 17);
  display.print("Voltage: ");
  display.print(loadVoltage, 2);
  display.println(" V");

  display.setCursor(5, 29);
  display.print("Current: ");
  display.print(current * 1000, 1);
  display.println(" mA");

  display.setCursor(5, 41);
  display.print("Power: ");
  display.print(power, 3);
  display.println(" W");

  display.setCursor(5, 53);
  display.print("Energy: ");
  display.print(energy, 4);
  display.println(" Wh");

  display.display();

  // Serial monitor
  Serial.print("Voltage: ");
  Serial.print(loadVoltage, 2);
  Serial.print(" V | Current: ");
  Serial.print(current * 1000, 1);
  Serial.print(" mA | Power: ");
  Serial.print(power, 3);
  Serial.print(" W | Energy: ");
  Serial.print(energy, 4);
  Serial.println(" Wh");
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";

  html += "<meta http-equiv='refresh' content='2'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>DC Energy Monitor</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f4f4f4;text-align:center;padding:20px}";
  html += ".grid{display:grid;grid-template-columns:repeat(2,1fr);gap:12px;max-width:600px;margin:auto}";
  html += ".card{background:white;padding:20px;border-radius:12px}";
  html += "h2{color:#2563eb}";
  html += "button{background:#2563eb;color:white;border:0;padding:14px 25px;border-radius:8px;margin:20px}";
  html += "</style></head><body>";

  html += "<h1>DC Energy Monitor</h1>";
  html += "<div class='grid'>";

  html += "<div class='card'><p>Voltage</p>";
  html += "<h2>" + String(loadVoltage, 2);
  html += " V</h2></div>";

  html += "<div class='card'><p>Current</p>";
  html += "<h2>" + String(current * 1000, 1);
  html += " mA</h2></div>";

  html += "<div class='card'><p>Power</p>";
  html += "<h2>" + String(power, 3);
  html += " W</h2></div>";

  html += "<div class='card'><p>Energy</p>";
  html += "<h2>" + String(energy, 4);
  html += " Wh</h2></div>";

  html += "</div>";

  html += "<form action='/reset' method='POST'>";
  html += "<button>Reset Energy</button>";
  html += "</form>";

  html += "</body></html>";

  server.send(200, "text/html", html);
}

void resetEnergy() {
  energy = 0;
  lastUpdate = millis();

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

void setup() {
  Serial.begin(115200);

  pinMode(CURRENT_PIN, INPUT);
  pinMode(VOLTAGE_PIN, INPUT);

  analogReadResolution(12);

  analogSetPinAttenuation(CURRENT_PIN, ADC_0db);
  analogSetPinAttenuation(VOLTAGE_PIN, ADC_11db);

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);
  server.on("/reset", HTTP_POST, resetEnergy);

  server.begin();

  lastUpdate = millis();
}

void loop() {
  server.handleClient();

  if (millis() - lastUpdate >= 1000) {
    updateEnergy();
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

