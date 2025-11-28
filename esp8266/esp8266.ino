#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// WiFi credentials
const char* ssid = "Home Wifi";
const char* password = "west7953";

// Your server endpoint
const char* serverUrl = "https://environmental-server-eiwg.onrender.com/send";

WiFiClientSecure client; // HTTPS client

String incomingJson = "";
String lastSentJson = "";

void setup() {
  Serial.begin(115200);   // match your gas board's Serial
  delay(1000);
  Serial.println("ESP8266 Receiver Starting...");

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  // Allow insecure SSL certificates (needed for Render)
  client.setInsecure();
}

void loop() {
  // Check if gas board sent a full line of JSON
  if (Serial.available()) {
    incomingJson = Serial.readStringUntil('\n');
    incomingJson.trim();

    if (incomingJson.length() > 0) {
      Serial.print("Received JSON: ");
      Serial.println(incomingJson);

      // Only send to server if value changed
      if (incomingJson != lastSentJson) {
        lastSentJson = incomingJson;
        sendToServer(incomingJson);
      }
    }
  }
}

void sendToServer(String jsonPayload) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    http.begin(client, serverUrl);
    http.addHeader("Content-Type", "application/json");

    int httpCode = http.POST(jsonPayload);

    Serial.print("HTTP Status: ");
    Serial.println(httpCode);

    if (httpCode > 0) {
      Serial.println("Server Response:");
      Serial.println(http.getString());
    } else {
      Serial.println("Error sending data!");
    }

    http.end();
  } else {
    Serial.println("WiFi disconnected! Reconnecting...");
    WiFi.begin(ssid, password);
  }
}
