
#include <WiFi.h>
#include <WebServer.h>

// WiFi settings
const char* ssid = "Layan";
const char* password = "dddddddd";

// LED
const int ledPin = 2;

// Web Server
WebServer server(80);

void setup() {
  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi...");

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nWiFi Connection Failed!");
    return;
  }

  Serial.println("\nConnected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Main webpage
  server.on("/", []() {
    String html = R"rawliteral(
    <!DOCTYPE html>
    <html>
    <head>
      <meta name="viewport" content="width=device-width, initial-scale=1">
      <title>ESP32 LED Control</title>
      <style>
        body {
          text-align: center;
          font-family: Arial;
          background: #f2f2f2;
          padding-top: 60px;
        }
        h1 { color: #222; }
        button {
          padding: 18px 45px;
          font-size: 22px;
          border: none;
          border-radius: 10px;
          color: white;
          margin: 12px;
        }
        .on { background: green; }
        .off { background: red; }
      </style>
    </head>
    <body>
      <h1>ESP32 LED Control</h1>
      <p>Control LED using WiFi</p>
      <a href="/on"><button class="on">ON</button></a>
      <a href="/off"><button class="off">OFF</button></a>
    </body>
    </html>
    )rawliteral";

    server.send(200, "text/html", html);
  });

  // LED ON
  server.on("/on", []() {
    digitalWrite(ledPin, HIGH);
    server.sendHeader("Location", "/");
    server.send(303);
  });

  // LED OFF
  server.on("/off", []() {
    digitalWrite(ledPin, LOW);
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.begin();
  Serial.println("Web Server Started");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    server.handleClient();
  }
}

