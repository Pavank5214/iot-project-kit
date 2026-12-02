#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <ESP32Servo.h>

#define DHT_PIN 4
#define DHT_TYPE DHT11
#define LDR_PIN 34
#define PIR_PIN 27
#define SERVO_PIN 13
#define FAN_PIN 26
#define LIGHT_PIN 23
#define BUZZER_PIN 25

#define RELAY_ON LOW
#define RELAY_OFF HIGH

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

WebServer server(80);
DHT dht(DHT_PIN, DHT_TYPE);
Servo doorServo;

Adafruit_SSD1306 display(128, 64, &Wire, -1);

float temperature = 0;
float humidity = 0;

int lightLevel = 0;

bool sensorValid = false;
bool motion = false;
bool lightOn = false;
bool fanOn = false;
bool doorLocked = true;
bool securityArmed = false;
bool alarmActive = false;

bool autoLight = true;
bool autoFan = true;

unsigned long lastSensorUpdate = 0;
unsigned long lastDisplayUpdate = 0;

void updateSensors() {
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  sensorValid = !isnan(temperature) &&
                !isnan(humidity);

  int raw = analogRead(LDR_PIN);

  lightLevel = map(raw, 4095, 0, 0, 100);
  lightLevel = constrain(lightLevel, 0, 100);
}

void updateAutomation() {
  motion = digitalRead(PIR_PIN) == HIGH;

  // Automatic lighting with hysteresis
  if (autoLight) {
    if (lightLevel < 30)
      lightOn = true;
    else if (lightLevel > 45)
      lightOn = false;
  }

  // Automatic fan with hysteresis
  if (autoFan) {
    if (!sensorValid)
      fanOn = false;
    else if (temperature >= 30)
      fanOn = true;
    else if (temperature <= 28)
      fanOn = false;
  }

  // Security alarm
  if (securityArmed && motion)
    alarmActive = true;

  if (!securityArmed)
    alarmActive = false;

  digitalWrite(LIGHT_PIN, lightOn ? HIGH : LOW);

  digitalWrite(
    FAN_PIN,
    fanOn ? RELAY_ON : RELAY_OFF
  );

  if (alarmActive)
    tone(BUZZER_PIN, 2000);
  else
    noTone(BUZZER_PIN);
}

void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(1);

  display.setCursor(18, 2);
  display.println("MINI SMART HOME");

  display.setCursor(0, 15);

  if (sensorValid) {
    display.print("T:");
    display.print(temperature, 1);
    display.print("C H:");
    display.print(humidity, 0);
    display.println("%");
  } else {
    display.println("DHT SENSOR ERROR");
  }

  display.setCursor(0, 27);
  display.print("Light:");
  display.print(lightOn ? "ON" : "OFF");
  display.print(" Fan:");
  display.println(fanOn ? "ON" : "OFF");

  display.setCursor(0, 39);
  display.print("Door: ");
  display.println(doorLocked ? "LOCKED" : "UNLOCKED");

  display.setCursor(0, 51);

  if (alarmActive)
    display.println("SECURITY ALERT!");
  else
    display.println(
      securityArmed ? "Security: ARMED" :
                      "Security: OFF"
    );

  display.display();
}

String controlCard(String name, String status,
                   String action, String buttonText) {

  String card = "<div class='card'>";

  card += "<p>" + name + "</p>";
  card += "<h2>" + status + "</h2>";

  card += "<form action='" + action;
  card += "' method='POST'>";

  card += "<button>" + buttonText;
  card += "</button></form></div>";

  return card;
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";

  html += "<meta http-equiv='refresh' content='3'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>Mini Smart Home</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f4f4f4;text-align:center;padding:15px}";
  html += ".grid{display:grid;grid-template-columns:repeat(2,1fr);gap:12px;max-width:700px;margin:auto}";
  html += ".card{background:white;padding:15px;border-radius:12px}";
  html += "button{background:#2563eb;color:white;border:0;padding:12px;border-radius:8px;width:100%}";
  html += "h2{color:#2563eb}";
  html += "</style></head><body>";

  html += "<h1>Mini Smart Home</h1>";

  if (alarmActive) {
    html += "<h2 style='color:red'>";
    html += "SECURITY ALERT!</h2>";
  }

  html += "<div class='grid'>";

  html += "<div class='card'><p>Temperature</p><h2>";
  html += sensorValid ?
          String(temperature, 1) + " C" : "Error";
  html += "</h2></div>";

  html += "<div class='card'><p>Humidity</p><h2>";
  html += sensorValid ?
          String(humidity, 0) + "%" : "Error";
  html += "</h2></div>";

  html += controlCard(
    "Room Light",
    lightOn ? "ON" : "OFF",
    "/light",
    "Toggle Light"
  );

  html += controlCard(
    "Room Fan",
    fanOn ? "ON" : "OFF",
    "/fan",
    "Toggle Fan"
  );

  html += controlCard(
    "Door Lock",
    doorLocked ? "LOCKED" : "UNLOCKED",
    "/door",
    doorLocked ? "Unlock" : "Lock"
  );

  html += controlCard(
    "Security",
    securityArmed ? "ARMED" : "DISARMED",
    "/security",
    securityArmed ? "Disarm" : "Arm"
  );

  html += controlCard(
    "Automatic Light",
    autoLight ? "ON" : "OFF",
    "/autolight",
    "Change Mode"
  );

  html += controlCard(
    "Automatic Fan",
    autoFan ? "ON" : "OFF",
    "/autofan",
    "Change Mode"
  );

  html += "<div class='card'><p>Brightness</p>";
  html += "<h2>" + String(lightLevel);
  html += "%</h2></div>";

  html += "<div class='card'><p>Motion</p><h2>";
  html += motion ? "DETECTED" : "CLEAR";
  html += "</h2></div>";

  html += "</div></body></html>";

  server.send(200, "text/html", html);
}

void redirectHome() {
  updateAutomation();

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

void setup() {
  Serial.begin(115200);

  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);

  digitalWrite(FAN_PIN, RELAY_OFF);
  digitalWrite(LIGHT_PIN, LOW);

  analogReadResolution(12);

  dht.begin();

  doorServo.setPeriodHertz(50);
  doorServo.attach(SERVO_PIN, 500, 2400);
  doorServo.write(0);

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);

  server.on("/light", HTTP_POST, []() {
    autoLight = false;
    lightOn = !lightOn;
    redirectHome();
  });

  server.on("/fan", HTTP_POST, []() {
    autoFan = false;
    fanOn = !fanOn;
    redirectHome();
  });

  server.on("/door", HTTP_POST, []() {
    doorLocked = !doorLocked;
    doorServo.write(doorLocked ? 0 : 90);
    redirectHome();
  });

  server.on("/security", HTTP_POST, []() {
    securityArmed = !securityArmed;

    if (!securityArmed)
      alarmActive = false;

    redirectHome();
  });

  server.on("/autolight", HTTP_POST, []() {
    autoLight = !autoLight;
    redirectHome();
  });

  server.on("/autofan", HTTP_POST, []() {
    autoFan = !autoFan;
    redirectHome();
  });

  server.begin();

  updateSensors();
}

void loop() {
  server.handleClient();

  if (millis() - lastSensorUpdate >= 2000) {
    lastSensorUpdate = millis();
    updateSensors();
  }

  updateAutomation();

  if (millis() - lastDisplayUpdate >= 250) {
    lastDisplayUpdate = millis();
    updateDisplay();
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

