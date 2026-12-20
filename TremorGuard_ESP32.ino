#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Display Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Wi-Fi Access Point Configuration
const char* ap_ssid = "TremorGuard_AP";
const char* ap_password = ""; // Open AP for quick local telemetry demo

WebServer server(80);

// Hardware Button (GPIO 0 / BOOT button on ESP32)
const int BUTTON_PIN = 0;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 350;
int lastButtonState = HIGH;

// Clinical States (Hardware-in-the-Loop Signal Synthesis)
struct TremorState {
  const char* status;
  float frequencyHz;
  const char* confidence;
  const char* medEfficacy;
};

TremorState states[3] = {
  {"Normal / Baseline", 0.5, "98%", "Optimal"},
  {"Physiological Tremor", 4.2, "92%", "Moderate"},
  {"Pathological Tremor", 6.8, "96%", "Needs Review"}
};

int currentStateIndex = 0;

// Web Dashboard HTML
String getHTML() {
  TremorState s = states[currentStateIndex];
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='2'>";
  html += "<title>TremorGuard Clinical Telemetry</title>";
  html += "<style>";
  html += "body { font-family: Arial, sans-serif; background: #0f172a; color: #f8fafc; text-align: center; padding: 20px; }";
  html += ".card { background: #1e293b; border-radius: 12px; padding: 24px; max-width: 420px; margin: 20px auto; box-shadow: 0 4px 12px rgba(0,0,0,0.4); }";
  html += "h1 { color: #38bdf8; margin-bottom: 5px; }";
  html += ".metric { font-size: 2.2em; font-weight: bold; color: #4ade80; margin: 12px 0; }";
  html += ".label { font-size: 0.9em; color: #94a3b8; text-transform: uppercase; letter-spacing: 1px; }";
  html += ".row { display: flex; justify-content: space-between; border-top: 1px solid #334155; padding: 12px 0; }";
  html += ".btn { display: inline-block; margin-top: 15px; padding: 10px 20px; background: #38bdf8; color: #0f172a; text-decoration: none; border-radius: 6px; font-weight: bold; }";
  html += "</style></head><body>";
  html += "<h1>TremorGuard</h1>";
  html += "<p style='color:#94a3b8;'>HIL Objective Tremor Frequency Monitor</p>";
  html += "<div class='card'>";
  html += "<div class='label'>Current Status</div>";
  html += "<h2>" + String(s.status) + "</h2>";
  html += "<div class='label'>Dominant Frequency</div>";
  html += "<div class='metric'>" + String(s.frequencyHz, 1) + " Hz</div>";
  html += "<div class='row'><span class='label'>Confidence</span><span><strong>" + String(s.confidence) + "</strong></span></div>";
  html += "<div class='row'><span class='label'>Medication Efficacy</span><span><strong>" + String(s.medEfficacy) + "</strong></span></div>";
  html += "<a class='btn' href='/next'>Cycle Clinical State</a>";
  html += "</div></body></html>";
  return html;
}

void updateOLED() {
  TremorState s = states[currentStateIndex];
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("TremorGuard AP");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.print("State: ");
  display.println(s.status);

  display.setCursor(0, 30);
  display.print("Freq : ");
  display.print(s.frequencyHz, 1);
  display.println(" Hz");

  display.setCursor(0, 42);
  display.print("Conf : ");
  display.println(s.confidence);

  display.setCursor(0, 54);
  display.print("Med  : ");
  display.println(s.medEfficacy);

  display.display();
}

void handleRoot() {
  server.send(200, "text/html", getHTML());
}

void handleNext() {
  currentStateIndex = (currentStateIndex + 1) % 3;
  updateOLED();
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.clearDisplay();
  display.display();

  // Start Open Wi-Fi Access Point
  WiFi.softAP(ap_ssid);
  Serial.print("AP Started. IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Configure Web Server Routes
  server.on("/", handleRoot);
  server.on("/next", handleNext);
  server.begin();

  updateOLED();
}

void loop() {
  server.handleClient();

  int reading = digitalRead(BUTTON_PIN);
  if (reading == LOW && lastButtonState == HIGH && (millis() - lastDebounceTime > debounceDelay)) {
    lastDebounceTime = millis();
    currentStateIndex = (currentStateIndex + 1) % 3;
    updateOLED();
  }
  lastButtonState = reading;
}
