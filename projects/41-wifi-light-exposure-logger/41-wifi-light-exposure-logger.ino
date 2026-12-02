// Project 41 - Wi-Fi Light Exposure Logger
// LM393 LDR module: DO -> GPIO 27; SSD1306: SDA -> GPIO 21, SCL -> GPIO 22.
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

constexpr uint8_t LIGHT_PIN = 27;
constexpr uint8_t BRIGHT_LEVEL = HIGH;  // Change to LOW if your module is inverted.
constexpr uint32_t SAMPLE_MS = 1000;
constexpr size_t HISTORY_SIZE = 120;
constexpr char AP_NAME[] = "LightLogger-41";
constexpr char AP_PASSWORD[] = "lightlogger41";

WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

bool displayReady = false;
bool wifiReady = false;
bool bright = false;
bool history[HISTORY_SIZE] = {};
size_t nextSample = 0;
size_t sampleCount = 0;
uint32_t lastSample = 0;
uint64_t brightMs = 0;

void formatBrightTime(char* text, size_t capacity) {
  const unsigned long long seconds = brightMs / 1000;
  snprintf(text, capacity, "%llu:%02llu:%02llu",
           seconds / 3600, seconds / 60 % 60, seconds % 60);
}

void showStatus() {
  if (!displayReady) {
    return;
  }

  char duration[24];
  formatBrightTime(duration, sizeof(duration));
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("LIGHT LOGGER"));
  display.setTextSize(2);
  display.println(bright ? F("BRIGHT") : F("DARK"));
  display.setTextSize(1);
  display.print(F("Bright: "));
  display.println(duration);
  if (wifiReady) {
    display.println(WiFi.softAPIP());
  } else {
    display.println(F("Wi-Fi unavailable"));
  }
  display.display();
}

void recordSample() {
  bright = digitalRead(LIGHT_PIN) == BRIGHT_LEVEL;
  history[nextSample] = bright;
  nextSample = (nextSample + 1) % HISTORY_SIZE;
  if (sampleCount < HISTORY_SIZE) {
    ++sampleCount;
  }
  showStatus();
}

void showDashboard() {
  char duration[24];
  formatBrightTime(duration, sizeof(duration));
  String page;
  page.reserve(1600);
  page += F(
    "<!doctype html><html lang='en'><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<meta http-equiv='refresh' content='2'><title>Light Exposure Logger</title>"
    "<style>body{font:1rem system-ui;margin:2rem auto;padding:0 1rem;max-width:38rem;"
    "background:#f4f7fa;color:#152638}main{padding:1.25rem;background:white;"
    "border:1px solid #d4dde7;border-radius:.75rem}h1{margin-top:0}"
    ".history{display:flex;gap:1px;height:2rem;margin-top:.5rem}"
    ".history span{flex:1}.bright{background:#f2b537}.dark{background:#304864}</style>"
    "<main><h1>Light Exposure Logger</h1><p>Current state <strong>");
  page += bright ? F("Bright") : F("Dark");
  page += F("</strong></p><p>Bright time since startup <strong>");
  page += duration;
  page += F("</strong></p><h2>Recent light history</h2>"
            "<p>Oldest to newest, one sample per second. Gold is bright. Blue is dark.</p>"
            "<div class='history' aria-hidden='true'>");

  const size_t oldest = (nextSample + HISTORY_SIZE - sampleCount) % HISTORY_SIZE;
  for (size_t i = 0; i < sampleCount; ++i) {
    const bool sample = history[(oldest + i) % HISTORY_SIZE];
    page += sample ? F("<span class='bright'></span>") : F("<span class='dark'></span>");
  }

  page += F("</div></main></html>");
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", page);
}

void setup() {
  Serial.begin(115200);
  pinMode(LIGHT_PIN, INPUT);
  Wire.begin(21, 22);
  displayReady = display.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false);
  if (!displayReady) {
    Serial.println(F("OLED unavailable"));
  }

  WiFi.mode(WIFI_AP);
  wifiReady = WiFi.softAP(AP_NAME, AP_PASSWORD);
  if (wifiReady) {
    server.on("/", HTTP_GET, showDashboard);
    server.begin();
    Serial.print(F("Dashboard: http://"));
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println(F("Wi-Fi access point failed to start"));
  }

  lastSample = millis();
  recordSample();
}

void loop() {
  const uint32_t now = millis();
  const uint32_t elapsed = now - lastSample;
  if (elapsed >= SAMPLE_MS) {
    if (bright) {
      brightMs += elapsed;
    }
    lastSample = now;
    recordSample();
  }

  if (wifiReady) {
    server.handleClient();
  }
}
