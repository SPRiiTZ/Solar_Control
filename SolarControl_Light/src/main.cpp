#include <Arduino.h>
#include "MQTTPub.hpp"

structWifi wifi;

void setup() {
  Serial.begin(9600);
  wifi.setup();
}

void loop() {
  wifi.sendData(50.0);
  delay(5000);
}