#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define DOOR_PIN 4
#define PIR_PIN 27
#define BUZZER_PIN 25

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

bool armed = false;
bool doorOpen = false;
bool motion = false;
bool alarmActive = false;

unsigned long lastUpdate = 0;

void updateSecurity() {
  doorOpen = digitalRead(DOOR_PIN) == HIGH;
  motion = digitalRead(PIR_PIN) == HIGH;

  // Trigger alarm when armed
  if (armed && (doorOpen || motion)) {
    alarmActive = true;
  }

  // Reset alarm when disarmed
  if (!armed) {
    alarmActive = false;
  }

  if (alarmActive) {
    tone(BUZZER_PIN, 2000);
  } else {
    noTone(BUZZER_PIN);
  }

  // OLED display
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(10, 2);
  display.println("SMART DOOR SECURITY");

  display.setCursor(5, 17);
  display.print("Door: ");
  display.println(doorOpen ? "OPEN" : "CLOSED");

  display.setCursor(5, 29);
  display.print("Motion: ");
  display.println(motion ? "YES" : "NO");

  display.setTextSize(2);
  display.setCursor(5, 46);

  if (alarmActive)
    display.println("ALARM!");
  else if (armed)
    display.println("ARMED");
  else
    display.println("DISARMED");

  display.display();
}

void handleRoot() {
  String color = alarmActive ? "#dc2626" :
                 armed ? "#16a34a" : "#888888";

  String html = "<!DOCTYPE html><html><head>";

  html += "<meta http-equiv='refresh' content='2'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>Smart Door Security</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f4f4f4;padding:20px;text-align:center}";
  html += ".card{background:white;padding:25px;border-radius:16px;max-width:400px;margin:auto}";
  html += "button{padding:14px 25px;border:0;border-radius:8px;color:white;margin:5px;cursor:pointer}";
  html += "</style></head><body>";

  html += "<div class='card'>";
  html += "<h2>Smart Door Security</h2>";

  html += "<h1 style='color:" + color + "'>";

  html += alarmActive ? "ALARM ACTIVE" :
          armed ? "ARMED" : "DISARMED";

  html += "</h1>";

  html += "<p>Door: <b>";
  html += doorOpen ? "OPEN" : "CLOSED";
  html += "</b></p>";

  html += "<p>Motion: <b>";
  html += motion ? "DETECTED" : "NO MOTION";
  html += "</b></p>";

  html += "<form action='/arm' method='POST'>";
  html += "<button style='background:#16a34a'>ARM</button>";
  html += "</form>";

  html += "<form action='/disarm' method='POST'>";
  html += "<button style='background:#dc2626'>DISARM</button>";
  html += "</form>";

  html += "</div></body></html>";

  server.send(200, "text/html", html);
}

void armSystem() {
  armed = true;
  updateSecurity();

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

void disarmSystem() {
  armed = false;
  alarmActive = false;

  updateSecurity();

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

void setup() {
  Serial.begin(115200);

  // Two-wire reed switch: internal pull-up
  pinMode(DOOR_PIN, INPUT_PULLUP);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);
  server.on("/arm", HTTP_POST, armSystem);
  server.on("/disarm", HTTP_POST, disarmSystem);

  server.begin();

  updateSecurity();
}

void loop() {
  server.handleClient();

  if (millis() - lastUpdate >= 200) {
    lastUpdate = millis();
    updateSecurity();
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

