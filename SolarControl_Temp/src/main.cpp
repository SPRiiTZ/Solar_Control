#include <Arduino.h>
#include <DallasTemperature.h>
#include <OneWire.h>
#include <MQTTPubSub.hpp>

#define TOPIC "esp32/temp"
#define ONE_WIRE_BUS 25 //GPIO pin that DS18B20's data cable is connected to

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

struct_Wifi WIFI;
struct_MQTT MQTT;

void setup() {
  Serial.begin(9600);
  WIFI.setup();
  MQTT.MQTTConnect();

  sensors.begin();
}

void loop() {
  sensors.requestTemperatures();
  Serial.println(sensors.getTempCByIndex(0));
  MQTT.sendData(TOPIC, (String(sensors.getTempCByIndex(0))).c_str());
  delay(1000);
}