#include <ESP8266WiFi.h>
#include "ThingSpeak.h"
#include <DHT.h>

// --- WiFi ---
#define WIFI_SSID "Devil"
#define WIFI_PASSWORD "kaviyabaskaran"

// --- ThingSpeak ---
unsigned long myChannelNumber = 123456;   // Replace with your ThingSpeak Channel ID
const char * myWriteAPIKey = "YOUR_API_KEY"; // Replace with your ThingSpeak Write API Key

WiFiClient client;

// --- Pins ---
const int enaPin = D3;   // L298N Speed
const int in1Pin = D1;   // L298N Dir 1
const int in2Pin = D2;   // L298N Dir 2
const int sensorPin = A0; // MQ-135 Analog
const int soundPin = D0;  // Sound Sensor
#define DHTPIN D4
#define DHTTYPE DHT11

// --- Thresholds ---
int motorSpeed = 200;
int airThreshold = 400;
float tempThreshold = 40.0;

// Objects
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  // Motor Pins
  pinMode(enaPin, OUTPUT);
  pinMode(in1Pin, OUTPUT);
  pinMode(in2Pin, OUTPUT);

  // Sensors
  pinMode(soundPin, INPUT);
  dht.begin();

  // WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");

  // ThingSpeak
  ThingSpeak.begin(client);

  Serial.println("System Ready. Warming up sensors...");
  delay(3000);
}

void loop() {
  // 1. Read Sensors
  int airQuality = analogRead(sensorPin);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int sound = digitalRead(soundPin);

  // 2. Print Status
  Serial.println("--- MONITORING ---");
  Serial.printf("Air: %d | Temp: %.1fC | Hum: %.1f%% | Sound: %s\n",
                airQuality, temp, hum, (sound == LOW ? "DETECTED" : "SILENT"));

  // 3. Control Fan
  if (airQuality > airThreshold || temp > tempThreshold) {
    Serial.println("Action: FAN ON (High Load)");
    digitalWrite(in1Pin, HIGH);
    digitalWrite(in2Pin, LOW);
    analogWrite(enaPin, motorSpeed);
  } else {
    Serial.println("Action: FAN OFF (Safe)");
    analogWrite(enaPin, 0);
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, LOW);
  }

  // 4. Upload to ThingSpeak
  ThingSpeak.setField(1, airQuality);
  ThingSpeak.setField(2, temp);
  ThingSpeak.setField(3, hum);
  ThingSpeak.setField(4, (sound == LOW ? 1 : 0)); // 1 = Sound detected, 0 = Silent

  int status = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (status == 200) {
    Serial.println("Data sent to ThingSpeak successfully");
  } else {
    Serial.println("Error sending data to ThingSpeak");
  }

  delay(15000); // ThingSpeak requires at least 15s between updates
}
