#include <WiFi.h>
#include <ThingSpeak.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>
// WIFI
const char* ssid = "WIFI_NAME";
const char* password = "WIFI_PASSWORD";
// THINGSPEAK
unsigned long channelID = CHANNEL ID;
const char* writeAPIKey = "API_KEY";
WiFiClient client;
// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);
// IR SENSORS AND LEDS
const int irPin1 = 33;
const int ledPin1 = 32;
const int irPin2 = 26;
const int ledPin2 = 25;
// ULTRASONIC SENSOR
const int trigPin = 5;
const int echoPin = 19;
// SERVO MOTOR
const int servoPin = 18;
Servo gateServo;
// GATE SETTINGS
const int openAngle = 90;
const int closeAngle = 0;
const int detectionDistance = 15;
bool gateOpen = false;
unsigned long lastDetectionTime = 0;
const unsigned long gateCloseDelay = 3000;
// PARKING STATUS
int slot1 = 0;
int slot2 = 0;
int availableSlots = 2;
// DISTANCE
float distance = 0;
// TIMERS
unsigned long previousUpload = 0;
unsigned long previousWiFiAttempt = 0;
const unsigned long uploadInterval = 20000;
const unsigned long wifiRetryInterval = 10000;
// FUNCTION: READ DISTANCE
float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return 0;
  }
  return duration * 0.0343 / 2;
}
// SETUP
void setup() {
  Serial.begin(115200);
  // IR SENSORS AND LEDS
  pinMode(irPin1, INPUT);
  pinMode(ledPin1, OUTPUT);
  pinMode(irPin2, INPUT);
  pinMode(ledPin2, OUTPUT);
  // ULTRASONIC SENSOR
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  // SERVO
  gateServo.setPeriodHertz(50);
  gateServo.attach(servoPin, 500, 2400);
  gateServo.write(closeAngle);
  // OLED
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED initialization failed!");
    while (true);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  // WIFI
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  // THINGSPEAK
  ThingSpeak.begin(client);
  Serial.println("SmartPark Lite Started");
}
// MAIN LOOP
void loop() {
  // READ IR SENSORS
  slot1 = (digitalRead(irPin1) == LOW) ? 1 : 0;
  slot2 = (digitalRead(irPin2) == LOW) ? 1 : 0;
  // CONTROL LEDS
  digitalWrite(ledPin1, slot1);
  digitalWrite(ledPin2, slot2);
  // AVAILABLE SLOTS
  availableSlots = 2 - slot1 - slot2;
  // READ ULTRASONIC DISTANCE
  distance = readDistance();
  // AUTOMATIC GATE CONTROL
  if (distance > 0 && distance <= detectionDistance) {
    lastDetectionTime = millis();
    if (!gateOpen) {
      gateServo.write(openAngle);
      gateOpen = true;
      Serial.println("Vehicle detected - Gate OPEN");
    }
  }
  else if (gateOpen &&
           millis() - lastDetectionTime >= gateCloseDelay) {
    gateServo.write(closeAngle);
    gateOpen = false;
    Serial.println("Vehicle moved away - Gate CLOSED");
  }
  // UPDATE OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART PARKING");
  display.setCursor(0, 16);
  display.print("Slot 1: ");
  display.println(slot1 ? "Occupied" : "Vacant");
  display.setCursor(0, 28);
  display.print("Slot 2: ");
  display.println(slot2 ? "Occupied" : "Vacant");
  display.setCursor(0, 40);
  display.print("Available: ");
  display.println(availableSlots);
  display.setCursor(0, 52);
  display.print("Gate: ");
  display.println(gateOpen ? "OPEN" : "CLOSED");
  display.display();
  // WIFI RECONNECTION
  if (WiFi.status() != WL_CONNECTED &&
      millis() - previousWiFiAttempt >= wifiRetryInterval) {
    previousWiFiAttempt = millis();
    Serial.println("Reconnecting to WiFi...");
    WiFi.begin(ssid, password);
  }
  // SEND DATA TO THINGSPEAK
  if (WiFi.status() == WL_CONNECTED &&
      millis() - previousUpload >= uploadInterval) {
    previousUpload = millis();
    ThingSpeak.setField(1, slot1);
    ThingSpeak.setField(2, slot2);
    ThingSpeak.setField(3, availableSlots);
    ThingSpeak.setField(4, gateOpen ? 1 : 0);
    int response = ThingSpeak.writeFields(
      channelID, writeAPIKey
    );
    if (response == 200) {
      Serial.println("Cloud update successful!");
    }
    else {
      Serial.print("Cloud update failed. Error: ");
      Serial.println(response);
    }
  }
  // SERIAL MONITOR
  Serial.print("Slot 1: ");
  Serial.print(slot1);
  Serial.print(" | Slot 2: ");
  Serial.print(slot2);
  Serial.print(" | Available: ");
  Serial.print(availableSlots);
  Serial.print(" | Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Gate: ");
  Serial.println(gateOpen ? "OPEN" : "CLOSED");
}