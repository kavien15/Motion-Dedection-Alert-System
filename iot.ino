#include <WiFi.h>
#include <HTTPClient.h>

// ===== WIFI DETAILS =====
const char* ssid = "1234";
const char* password = "12345678";

// ===== PYTHON SERVER IP =====
const char* serverUrl = "http://10.108.242.142:5000/trigger";

// ===== PIR PIN =====
#define PIR_PIN 4

bool motionState = false;  // to prevent multiple triggers

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);

  // ===== CONNECT TO WIFI =====
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    retry++;

    if (retry > 20) {
      Serial.println("\n❌ Failed to connect WiFi");
      return;
    }
  }

  Serial.println("\n✅ WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  int motion = digitalRead(PIR_PIN);

  // ===== MOTION DETECTED =====
  if (motion == HIGH && motionState == false) {
    Serial.println("🚨 Motion Detected!");

    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;

      http.begin(serverUrl);
      int httpResponseCode = http.GET();

      Serial.print("Server Response: ");
      Serial.println(httpResponseCode);

      http.end();
    } else {
      Serial.println("❌ WiFi Disconnected");
    }

    motionState = true;  // prevent repeated triggers
    delay(10000);        // 10 sec delay
  }

  // ===== RESET WHEN NO MOTION =====
  if (motion == LOW) {
    motionState = false;
  }

  delay(200);
}