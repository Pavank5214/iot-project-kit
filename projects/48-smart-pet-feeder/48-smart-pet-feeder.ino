#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

#define SERVO_PIN 13
#define BUTTON_PIN 4

#define CLOSED_ANGLE 0
#define OPEN_ANGLE 90
#define DISPENSE_TIME 2000

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

WebServer server(80);
Servo feederServo;

Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Automatic feeding every 60 seconds for demo
unsigned long feedingInterval = 60000;

unsigned long lastFeed = 0;
unsigned long dispenseStart = 0;
unsigned long lastDisplay = 0;
unsigned long lastButton = 0;

bool dispensing = false;
bool autoFeed = true;
bool previousButton = HIGH;

int feedCount = 0;

void startFeeding() {
  if (dispensing)
    return;

  dispensing = true;
  dispenseStart = millis();

  feederServo.write(OPEN_ANGLE);
}

void updateFeeder() {
  unsigned long now = millis();

  if (dispensing &&
      now - dispenseStart >= DISPENSE_TIME) {

    feederServo.write(CLOSED_ANGLE);

    dispensing = false;
    feedCount++;
    lastFeed = now;
  }

  if (autoFeed && !dispensing &&
      now - lastFeed >= feedingInterval) {

    startFeeding();
  }
}

unsigned long remainingTime() {
  unsigned long elapsed = millis() - lastFeed;

  if (elapsed >= feedingInterval)
    return 0;

  return (feedingInterval - elapsed) / 1000;
}

void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(1);

  display.setCursor(15, 2);
  display.println("SMART PET FEEDER");

  display.setCursor(5, 17);
  display.print("Auto Feed: ");
  display.println(autoFeed ? "ON" : "OFF");

  display.setCursor(5, 29);
  display.print("Feed Count: ");
  display.println(feedCount);

  display.setCursor(5, 41);

  if (dispensing) {
    display.println("DISPENSING FOOD");
  } else if (autoFeed) {
    display.print("Next Feed: ");
    display.print(remainingTime());
    display.println("s");
  } else {
    display.println("Manual Mode");
  }

  display.setCursor(5, 53);
  display.print("Status: ");
  display.println(dispensing ? "OPEN" : "READY");

  display.display();
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";

  html += "<meta http-equiv='refresh' content='2'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>Smart Pet Feeder</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f4f4f4;text-align:center;padding:20px}";
  html += ".card{background:white;padding:25px;border-radius:16px;max-width:400px;margin:auto}";
  html += "button{padding:14px 25px;border:0;border-radius:8px;color:white;margin:5px}";
  html += "</style></head><body>";

  html += "<div class='card'>";
  html += "<h2>Smart Pet Feeder</h2>";

  html += "<h1>";
  html += dispensing ? "DISPENSING" : "READY";
  html += "</h1>";

  html += "<p>Total Feedings: ";
  html += String(feedCount);
  html += "</p>";

  html += "<p>Automatic Feeding: ";
  html += autoFeed ? "ON" : "OFF";
  html += "</p>";

  if (autoFeed && !dispensing) {
    html += "<p>Next Feeding: ";
    html += String(remainingTime());
    html += " seconds</p>";
  }

  html += "<form action='/feed' method='POST'>";
  html += "<button style='background:#16a34a'";
  if (dispensing)
    html += " disabled";
  html += ">Feed Now</button></form>";

  html += "<form action='/auto' method='POST'>";
  html += "<button style='background:#2563eb'>";
  html += autoFeed ? "Disable Auto Feed" :
                     "Enable Auto Feed";
  html += "</button></form>";

  html += "</div></body></html>";

  server.send(200, "text/html", html);
}

void handleFeed() {
  startFeeding();

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

void handleAuto() {
  autoFeed = !autoFeed;

  if (autoFeed)
    lastFeed = millis();

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  feederServo.setPeriodHertz(50);
  feederServo.attach(SERVO_PIN, 500, 2400);
  feederServo.write(CLOSED_ANGLE);

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);
  server.on("/feed", HTTP_POST, handleFeed);
  server.on("/auto", HTTP_POST, handleAuto);

  server.begin();

  lastFeed = millis();
}

void loop() {
  server.handleClient();

  bool button = digitalRead(BUTTON_PIN);

  if (previousButton == HIGH &&
      button == LOW &&
      millis() - lastButton >= 250) {

    startFeeding();
    lastButton = millis();
  }

  previousButton = button;

  updateFeeder();

  if (millis() - lastDisplay >= 200) {
    lastDisplay = millis();
    updateDisplay();
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

