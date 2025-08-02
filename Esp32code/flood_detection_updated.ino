#define BLYNK_TEMPLATE_ID "TMPL3Y-oMpq2D"
#define BLYNK_TEMPLATE_NAME "Flood Detection"

#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "secrets.h"  // Include a separate file for credentials

#define WATER_SENSOR_1 12
#define WATER_SENSOR_2 13
#define BUTTON 19 
#define BUZZER 25

void setup() {
  pinMode(WATER_SENSOR_1, INPUT_PULLUP);
  pinMode(WATER_SENSOR_2, INPUT_PULLUP);
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(115200);

  // Connect to WiFi and Blynk
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");
  Blynk.begin(BLYNK_AUTH, WIFI_SSID, WIFI_PASS);
}

bool flag = true;

void loop() {
  Blynk.run();

  int sensor1 = digitalRead(WATER_SENSOR_1);
  int sensor2 = digitalRead(WATER_SENSOR_2);
  int buttonState = digitalRead(BUTTON);

  Serial.print("Sensor 1: ");
  Serial.print(sensor1);
  Serial.print(" - ");
  Serial.println(sensor1 == LOW ? "Water Detected" : "No Water");

  Serial.print("Sensor 2: ");
  Serial.print(sensor2);
  Serial.print(" - ");
  
  if (sensor2 == LOW) {
    Serial.println("Water Detected");
    Blynk.logEvent("flood_detected");
  } else {
    Serial.println("No Water");
  }

  // **Buzzer Control**
  if (sensor1 == LOW && flag) {
    digitalWrite(BUZZER, HIGH);
  } if(sensor1 == HIGH){
    flag = true;
  }

  // **Reset the Buzzer when Button is Pressed**
  if (buttonState == LOW) {
    Serial.println("Reset Button Pressed");
    flag = false; 
    digitalWrite(BUZZER, LOW);
    delay(300);  // Debounce delay
  }

  // Send data to Blynk
  Blynk.virtualWrite(V1, sensor1);
  Blynk.virtualWrite(V2, sensor2);

  delay(500);
}
