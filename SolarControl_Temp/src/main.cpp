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
//  MQTT.sendData(TOPIC, dht.readTemperature());


  if (!client.connected()) MQTT.MQTTConnect();
  client.loop();
  if (isnan(dht.readTemperature())) {
    Serial.println("Fejl: Kunne ikke læse DHT11!");
    return;
  }
  client.publish(TOPIC, (String(dht.readTemperature()) + " °C").c_str());
  Serial.println(dht.readTemperature());

  delay(500);
}