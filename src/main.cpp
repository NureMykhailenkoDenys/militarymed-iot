#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* serverUrl = "https://militarymed-backend.onrender.com/api/sensor-data";

const int deviceId = 2;

void sendSensorData(String parameter, float value) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.begin(client, serverUrl);
  http.addHeader("Content-Type", "application/json");

  String payload = "{";
  payload += "\"deviceId\":" + String(deviceId) + ",";
  payload += "\"parameter\":\"" + parameter + "\",";
  payload += "\"value\":" + String(value);
  payload += "}";

  int responseCode = http.POST(payload);

  Serial.print("Sent ");
  Serial.print(parameter);
  Serial.print(": ");
  Serial.print(value);
  Serial.print(" | HTTP ");
  Serial.println(responseCode);

  if (responseCode > 0) {
    Serial.println(http.getString());
  }

  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");
}

void loop() {
  sendSensorData("temperature", random(360, 380) / 10.0);
  delay(2000);

  sendSensorData("heart_rate", random(60, 100));
  delay(2000);

  sendSensorData("oxygen_level", random(95, 99));
  delay(2000);

  sendSensorData("blood_pressure", random(110, 130));
  delay(5000);
}
