#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define BTN_PIN 0                          // BOOT button
#define LED_PIN 2                          // onboard LED
const int RELAY_PINS[3] = {32, 33, 25};    // low, normal, high (optional)

WebServer server(80);
int level = 0;   // 0, 33, 66, 100

void applyLevel(int newLevel) {
  level = newLevel;
  digitalWrite(RELAY_PINS[0], level == 33  ? HIGH : LOW);
  digitalWrite(RELAY_PINS[1], level == 66  ? HIGH : LOW);
  digitalWrite(RELAY_PINS[2], level == 100 ? HIGH : LOW);
  digitalWrite(LED_PIN, level > 0 ? HIGH : LOW);
  Serial.printf("Fan level: %d\n", level);
}

int normalize(int v) {
  if (v <= 0)  return 0;
  if (v <= 33) return 33;
  if (v <= 66) return 66;
  return 100;
}

String page() {
  String h = "<html><head><meta name='viewport' content='width=device-width, initial-scale=1'>";
  h += "<title>Smart Fan</title></head>";
  h += "<body style='font-family:sans-serif;text-align:center'>";
  h += "<h1>Smart Fan</h1><h2>Level: " + String(level) + "%</h2>";
  h += "<p><a href='/set?level=0'><button style='font-size:20px;margin:5px'>OFF</button></a>";
  h += "<a href='/set?level=33'><button style='font-size:20px;margin:5px'>LOW</button></a>";
  h += "<a href='/set?level=66'><button style='font-size:20px;margin:5px'>NORMAL</button></a>";
  h += "<a href='/set?level=100'><button style='font-size:20px;margin:5px'>HIGH</button></a></p>";
  h += "<form action='/cmd' method='get'>";
  h += "<input name='text' placeholder='set fan to 50' style='font-size:18px'>";
  h += "<button style='font-size:18px'>Send</button></form>";
  h += "</body></html>";
  return h;
}

void handleRoot() {
  server.send(200, "text/html", page());
}

void handleSet() {
  if (server.hasArg("level")) {
    applyLevel(normalize(server.arg("level").toInt()));
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleCmd() {
  if (server.hasArg("text")) {
    String t = server.arg("text");
    t.toLowerCase();
    String digits = "";
    for (unsigned int i = 0; i < t.length(); i++) {
      if (isDigit(t[i])) digits += t[i];
    }
    if (digits.length() > 0)                                         applyLevel(normalize(digits.toInt()));
    else if (t.indexOf("off") >= 0)                                  applyLevel(0);
    else if (t.indexOf("low") >= 0)                                  applyLevel(33);
    else if (t.indexOf("normal") >= 0 || t.indexOf("medium") >= 0)   applyLevel(66);
    else if (t.indexOf("high") >= 0 || t.indexOf("full") >= 0)       applyLevel(100);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  for (int i = 0; i < 3; i++) pinMode(RELAY_PINS[i], OUTPUT);
  applyLevel(0);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Open in browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.on("/cmd", handleCmd);
  server.begin();
}

void loop() {
  server.handleClient();

  static bool lastState = HIGH;
  static unsigned long lastChange = 0;
  bool nowState = digitalRead(BTN_PIN);
  if (nowState != lastState && millis() - lastChange > 50) {
    lastChange = millis();
    lastState = nowState;
    if (nowState == LOW) {   // button pressed: cycle the level
      int next = (level == 0) ? 33 : (level == 33) ? 66 : (level == 66) ? 100 : 0;
      applyLevel(next);
    }
  }
}