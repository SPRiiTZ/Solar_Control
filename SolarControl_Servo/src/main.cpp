#include <Arduino.h>
#include <WiFi.h>
#include <MQTTPubSub.hpp>

#define TOPIC "esp32/stepper"
#define STEP 16
#define DIR 17

struct_Wifi WIFI;
struct_MQTT MQTT;

void setup() {
  Serial.begin(9600);
  WIFI.setup();
  MQTT.MQTTConnect();
  MQTT.MQTTSubscribe(TOPIC);

  pinMode(STEP, OUTPUT);
  pinMode(DIR, OUTPUT);

}

void loop() {
  MQTT.receiveData();
  Serial.println(MQTT.stepperPosition);

  if (MQTT.stepperPosition == 10)
  {
    digitalWrite(DIR, HIGH);
    for (int i = 0; i < 1000; i++)
    {
      digitalWrite(STEP, HIGH);
      delayMicroseconds(1000);
      digitalWrite(STEP, LOW);
      delayMicroseconds(1000);
    }
    delay(1000);
  }
  if (MQTT.stepperPosition == 20)
  {
    digitalWrite(DIR, LOW);
    for (int i = 0; i < 1000; i++)
    {
      digitalWrite(STEP, HIGH);
      delayMicroseconds(1000);
      digitalWrite(STEP, LOW);
      delayMicroseconds(1000);
    }
    delay(1000);
  }
  
  
}