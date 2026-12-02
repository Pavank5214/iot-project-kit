#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SS_PIN 5
#define RST_PIN 27

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

MFRC522 rfid(SS_PIN, RST_PIN);
WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

struct Student {
  String name;
  String uid;
  bool present;
};

Student students[] = {
  {"Student 1", "A1B2C3D4", false},
  {"Student 2", "11223344", false},
  {"Student 3", "55667788", false}
};

const int totalStudents =
  sizeof(students) / sizeof(students[0]);

unsigned long messageTime = 0;
bool showingMessage = false;

void showMessage(String line1, String line2) {
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(20, 5);
  display.println("RFID ATTENDANCE");

  display.setTextSize(2);
  display.setCursor(5, 25);
  display.println(line1);

  display.setTextSize(1);
  display.setCursor(5, 52);
  display.println(line2);

  display.display();
}

String getUID() {
  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10)
      uid += "0";

    uid += String(rfid.uid.uidByte[i], HEX);
  }

  uid.toUpperCase();
  return uid;
}

void scanCard() {
  if (!rfid.PICC_IsNewCardPresent())
    return;

  if (!rfid.PICC_ReadCardSerial())
    return;

  String uid = getUID();

  Serial.print("Card UID: ");
  Serial.println(uid);

  bool found = false;

  for (int i = 0; i < totalStudents; i++) {
    if (students[i].uid == uid) {
      found = true;

      if (students[i].present) {
        showMessage(
          "ALREADY",
          students[i].name + " - Present"
        );
      } else {
        students[i].present = true;

        showMessage(
          "PRESENT",
          students[i].name
        );
      }

      break;
    }
  }

  if (!found) {
    showMessage("UNKNOWN", "Card not registered");
  }

  messageTime = millis();
  showingMessage = true;

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

void handleRoot() {
  int presentCount = 0;

  for (int i = 0; i < totalStudents; i++) {
    if (students[i].present)
      presentCount++;
  }

  String html = "<!DOCTYPE html><html><head>";
  html += "<meta http-equiv='refresh' content='2'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>RFID Attendance</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f4f4f4;padding:20px}";
  html += ".card{background:white;padding:20px;border-radius:12px;max-width:600px;margin:auto}";
  html += "table{width:100%;border-collapse:collapse}";
  html += "td,th{padding:12px;border-bottom:1px solid #ddd;text-align:left}";
  html += "</style></head><body>";

  html += "<div class='card'>";
  html += "<h2>RFID Attendance</h2>";

  html += "<p>Total Students: ";
  html += String(totalStudents);
  html += "</p>";

  html += "<p>Present: ";
  html += String(presentCount);
  html += "</p>";

  html += "<p>Absent: ";
  html += String(totalStudents - presentCount);
  html += "</p>";

  html += "<table><tr><th>Student</th>";
  html += "<th>Status</th></tr>";

  for (int i = 0; i < totalStudents; i++) {
    html += "<tr><td>" + students[i].name + "</td>";

    if (students[i].present)
      html += "<td style='color:green'>Present</td>";
    else
      html += "<td style='color:red'>Absent</td>";

    html += "</tr>";
  }

  html += "</table></div></body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  SPI.begin(18, 19, 23, SS_PIN);
  rfid.PCD_Init();

  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  showMessage("SCAN CARD", "Ready for attendance");

  WiFi.begin(ssid, password);

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
  scanCard();

  if (showingMessage &&
      millis() - messageTime >= 2000) {

    showMessage("SCAN CARD", "Ready for attendance");
    showingMessage = false;
  }

  static bool ipPrinted = false;

  if (WiFi.status() == WL_CONNECTED && !ipPrinted) {
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    ipPrinted = true;
  }
}

