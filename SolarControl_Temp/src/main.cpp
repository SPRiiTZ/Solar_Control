#include <Arduino.h>
#include <DHT.h>
#include <MQTTPubSub.hpp>

#define DHT11_PIN 18
#define TOPIC "esp32/temp"

DHT dht(DHT11_PIN, DHT11);

struct_Wifi WIFI;
struct_MQTT MQTT;

void setup() {
  Serial.begin(9600);
  WIFI.setup();
  MQTT.MQTTConnect();

  dht.begin();
}

void loop() {
  MQTT.sendData(TOPIC, dht.readTemperature());
  delay(500);
}