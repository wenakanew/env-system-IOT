// GAS SENSOR BOARD (MQ-135)
// Sends real sensor data to WiFi module via Serial

#define MQ135_PIN A0   // analog input pin

void setup() {
  Serial.begin(115200);  // Serial to WiFi module
  delay(1000);
  Serial.println("MQ-135 Gas Sensor Board Starting...");
}

void loop() {
  int rawValue = analogRead(MQ135_PIN);

  // MQ-135 typical values: 20-80 for normal air
  float airQuality = map(rawValue, 0, 1023, 0, 100);  // scaled to 0-100%
  if (airQuality > 100) airQuality = 100; // clamp max

  // Send JSON-like string to ESP8266
  Serial.print("{\"air_quality\": ");
  Serial.print(airQuality, 2);
  Serial.println("}");

  delay(3000);  // optional: slow down board readings
}
