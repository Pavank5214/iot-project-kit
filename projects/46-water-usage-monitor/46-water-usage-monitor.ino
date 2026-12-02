#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define FLOW_PIN 27

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

volatile unsigned long pulseCount = 0;
portMUX_TYPE pulseMux = portMUX_INITIALIZER_UNLOCKED;

const float calibrationFactor = 7.5;

float flowRate = 0;
float totalLitres = 0;

unsigned long lastUpdate = 0;

void IRAM_ATTR countPulse() {
  portENTER_CRITICAL_ISR(&pulseMux);
  pulseCount++;
  portEXIT_CRITICAL_ISR(&pulseMux);
}

void updateWaterUsage() {
  unsigned long now = millis();
  unsigned long elapsed = now - lastUpdate;

  portENTER_CRITICAL(&pulseMux);
  unsigned long pulses = pulseCount;
  pulseCount = 0;
  portEXIT_CRITICAL(&pulseMux);

  lastUpdate = now;

  // Calculate flow rate in litres per minute
  flowRate = (pulses * 1000.0 / elapsed)
             / calibrationFactor;

  // Calculate total water consumption
  totalLitres += pulses / (calibrationFactor * 60.0);

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(10, 2);
  display.println("WATER USAGE MONITOR");

  display.setCursor(5, 16);
  display.println("Flow Rate:");

  display.setTextSize(2);
  display.setCursor(5, 27);
  display.print(flowRate, 1);

  display.setTextSize(1);
  display.print(" L/min");

  display.setCursor(5, 52);
  display.print("Total: ");
  display.print(totalLitres, 2);
  display.print(" L");

  display.display();
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";

  html += "<meta http-equiv='refresh' content='2'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>Water Usage Monitor</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f4f4f4;padding:20px;text-align:center}";
  html += ".card{background:white;padding:25px;border-radius:16px;max-width:400px;margin:15px auto}";
  html += "h1{color:#2563eb}";
  html += "button{background:#2563eb;color:white;border:0;padding:14px 25px;border-radius:8px}";
  html += "</style></head><body>";

  html += "<h2>Water Usage Monitor</h2>";

  html += "<div class='card'>";
  html += "<p>Current Flow Rate</p>";
  html += "<h1>" + String(flowRate, 2);
  html += " L/min</h1>";

  html += "<p>";
  html += flowRate > 0 ? "Water Flowing" : "No Flow Detected";
  html += "</p></div>";

  html += "<div class='card'>";
  html += "<p>Total Water Consumption</p>";
  html += "<h1>" + String(totalLitres, 2);
  html += " L</h1>";

  html += "<form action='/reset' method='POST'>";
  html += "<button>Reset Usage</button>";
  html += "</form></div>";

  html += "</body></html>";

  server.send(200, "text/html", html);
}

void resetUsage() {
  portENTER_CRITICAL(&pulseMux);
  pulseCount = 0;
  portEXIT_CRITICAL(&pulseMux);

  totalLitres = 0;
  flowRate = 0;
  lastUpdate = millis();

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

void setup() {
  Serial.begin(115200);

  pinMode(FLOW_PIN, INPUT);

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  lastUpdate = millis();

  attachInterrupt(
    digitalPinToInterrupt(FLOW_PIN),
    countPulse,
    RISING
  );

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);
  server.on("/reset", HTTP_POST, resetUsage);

  server.begin();
}

void loop() {
  server.handleClient();

  if (millis() - lastUpdate >= 1000) {
    updateWaterUsage();
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

