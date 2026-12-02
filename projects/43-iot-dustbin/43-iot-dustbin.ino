#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define TRIG_PIN 5
#define ECHO_PIN 18
#define BUZZER_PIN 25

#define EMPTY_DISTANCE 30.0
#define FULL_DISTANCE 3.0

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

int fillLevel = 0;
String status = "UNKNOWN";
bool validReading = false;

unsigned long lastUpdate = 0;

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(
    ECHO_PIN, HIGH, 30000
  );

  if (duration == 0)
    return -1;

  return duration * 0.0343 / 2.0;
}

void updateDustbin() {
  float distance = getDistance();

  validReading = distance >= 2 && distance <= 400;

  if (validReading) {
    fillLevel = (EMPTY_DISTANCE - distance) * 100
                / (EMPTY_DISTANCE - FULL_DISTANCE);

    fillLevel = constrain(fillLevel, 0, 100);

    if (fillLevel >= 90)
      status = "FULL";
    else if (fillLevel >= 70)
      status = "NEARLY FULL";
    else if (fillLevel >= 20)
      status = "AVAILABLE";
    else
      status = "EMPTY";
  } else {
    status = "SENSOR ERROR";
  }

  if (validReading && fillLevel >= 90)
    tone(BUZZER_PIN, 2000, 200);
  else
    noTone(BUZZER_PIN);

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(30, 2);
  display.println("IOT DUSTBIN");

  if (validReading) {
    display.setTextSize(2);
    display.setCursor(40, 18);
    display.print(fillLevel);
    display.println("%");

    // Fill level progress bar
    display.drawRect(4, 40, 120, 10, WHITE);
    display.fillRect(
      6, 42, fillLevel * 116 / 100, 6, WHITE
    );
  }

  display.setTextSize(1);
  display.setCursor(20, 55);
  display.println(status);

  display.display();
}

void handleRoot() {
  String color = "#16a34a";

  if (!validReading)
    color = "#888888";
  else if (fillLevel >= 90)
    color = "#dc2626";
  else if (fillLevel >= 70)
    color = "#f59e0b";

  String html = "<!DOCTYPE html><html><head>";
  html += "<meta http-equiv='refresh' content='2'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>IoT Dustbin</title>";

  html += "<style>";
  html += "body{font-family:Arial;text-align:center;background:#f4f4f4;padding:25px}";
  html += ".card{background:white;padding:30px;border-radius:16px;max-width:400px;margin:auto}";
  html += ".bar{background:#ddd;height:20px;border-radius:10px;overflow:hidden}";
  html += "</style></head><body>";

  html += "<div class='card'>";
  html += "<h2>IoT Dustbin</h2>";
  html += "<p>Dustbin 01</p>";

  if (validReading) {
    html += "<h1>" + String(fillLevel) + "%</h1>";
    html += "<p>Garbage Fill Level</p>";

    html += "<div class='bar'><div style='height:20px;";
    html += "width:" + String(fillLevel) + "%;";
    html += "background:" + color + "'></div></div>";

    html += "<p>Remaining Capacity: ";
    html += String(100 - fillLevel) + "%</p>";
  }

  html += "<h3 style='color:" + color + "'>";
  html += status;
  html += "</h3></div></body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();
    updateDustbin();
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

