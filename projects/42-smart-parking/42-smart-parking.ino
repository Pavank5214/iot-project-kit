#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define TRIG_PIN 5
#define ECHO_PIN 18
#define PARKING_DISTANCE 20

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

float distance = -1;
String status = "UNKNOWN";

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

void updateParking() {
  distance = getDistance();

  if (distance < 2 || distance > 400)
    status = "UNKNOWN";
  else if (distance <= PARKING_DISTANCE)
    status = "OCCUPIED";
  else
    status = "AVAILABLE";

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(25, 5);
  display.println("SMART PARKING");

  display.setTextSize(2);
  display.setCursor(5, 25);
  display.println(status);

  display.setTextSize(1);
  display.setCursor(5, 52);

  if (distance >= 2 && distance <= 400) {
    display.print("Distance: ");
    display.print(distance, 1);
    display.print(" cm");
  } else {
    display.print("No valid reading");
  }

  display.display();
}

void handleRoot() {
  String color = "#888888";

  if (status == "OCCUPIED")
    color = "#dc2626";
  else if (status == "AVAILABLE")
    color = "#16a34a";

  String html = "<!DOCTYPE html><html><head>";
  html += "<meta http-equiv='refresh' content='2'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>Smart Parking</title>";

  html += "<style>";
  html += "body{font-family:Arial;text-align:center;background:#f4f4f4;padding:30px}";
  html += ".card{background:white;padding:30px;border-radius:16px;max-width:400px;margin:auto}";
  html += "</style></head><body>";

  html += "<div class='card'>";
  html += "<h2>Smart Parking</h2>";
  html += "<p>Parking Slot 01</p>";
  html += "<h1 style='color:" + color + "'>";
  html += status;
  html += "</h1></div></body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  if (millis() - lastUpdate >= 500) {
    lastUpdate = millis();
    updateParking();
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

