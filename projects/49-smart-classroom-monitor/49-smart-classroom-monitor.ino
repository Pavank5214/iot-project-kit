#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define DHT_PIN 4
#define DHT_TYPE DHT11
#define PIR_PIN 27
#define LDR_PIN 34

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

WebServer server(80);
DHT dht(DHT_PIN, DHT_TYPE);

Adafruit_SSD1306 display(128, 64, &Wire, -1);

float temperature = 0;
float humidity = 0;

int lightLevel = 0;

bool motion = false;
bool sensorValid = false;

String lightStatus = "NORMAL";
String roomStatus = "NORMAL";

unsigned long lastUpdate = 0;

void updateClassroom() {
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  sensorValid = !isnan(temperature) &&
                !isnan(humidity);

  int lightRaw = analogRead(LDR_PIN);

  lightLevel = map(lightRaw, 4095, 0, 0, 100);
  lightLevel = constrain(lightLevel, 0, 100);

  motion = digitalRead(PIR_PIN) == HIGH;

  if (lightLevel < 30)
    lightStatus = "DIM";
  else if (lightLevel > 75)
    lightStatus = "BRIGHT";
  else
    lightStatus = "NORMAL";

  if (!sensorValid)
    roomStatus = "SENSOR ERROR";
  else if (temperature > 30)
    roomStatus = "TOO HOT";
  else if (temperature < 18)
    roomStatus = "TOO COLD";
  else if (humidity > 70)
    roomStatus = "HIGH HUMIDITY";
  else if (humidity < 30)
    roomStatus = "LOW HUMIDITY";
  else if (lightLevel < 30)
    roomStatus = "LOW LIGHT";
  else
    roomStatus = "COMFORTABLE";

  display.clearDisplay();
  display.setTextSize(1);

  display.setCursor(10, 2);
  display.println("CLASSROOM MONITOR");

  display.setCursor(5, 15);

  if (sensorValid) {
    display.print("Temp: ");
    display.print(temperature, 1);
    display.println(" C");

    display.setCursor(5, 26);
    display.print("Humidity: ");
    display.print(humidity, 0);
    display.println("%");
  } else {
    display.println("DHT SENSOR ERROR");
  }

  display.setCursor(5, 37);
  display.print("Light: ");
  display.println(lightStatus);

  display.setCursor(5, 48);
  display.print("Motion: ");
  display.println(motion ? "YES" : "NO");

  display.display();
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";

  html += "<meta http-equiv='refresh' content='2'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>Smart Classroom</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f4f4f4;text-align:center;padding:20px}";
  html += ".grid{display:grid;grid-template-columns:repeat(2,1fr);gap:12px;max-width:600px;margin:auto}";
  html += ".card{background:white;padding:20px;border-radius:12px}";
  html += "h2{color:#2563eb}";
  html += "</style></head><body>";

  html += "<h1>Smart Classroom Monitor</h1>";
  html += "<div class='grid'>";

  html += "<div class='card'><p>Temperature</p><h2>";
  html += sensorValid ?
          String(temperature, 1) + " C" : "Error";
  html += "</h2></div>";

  html += "<div class='card'><p>Humidity</p><h2>";
  html += sensorValid ?
          String(humidity, 0) + "%" : "Error";
  html += "</h2></div>";

  html += "<div class='card'><p>Light Level</p>";
  html += "<h2>" + String(lightLevel) + "%</h2>";
  html += "<p>" + lightStatus + "</p></div>";

  html += "<div class='card'><p>Motion</p><h2>";
  html += motion ? "DETECTED" : "NO MOTION";
  html += "</h2></div>";

  html += "</div>";

  String color = roomStatus == "COMFORTABLE" ?
                 "#16a34a" : "#dc2626";

  html += "<h3>Classroom Condition</h3>";
  html += "<h2 style='color:" + color + "'>";
  html += roomStatus + "</h2>";

  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);

  analogReadResolution(12);

  dht.begin();

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  if (millis() - lastUpdate >= 2000) {
    lastUpdate = millis();
    updateClassroom();
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

