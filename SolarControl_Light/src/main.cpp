#include <Arduino.h>
#include "MQTTPubSub.hpp"

#define TOPIC "esp32/ldr"

struct_Wifi wifi;
struct_MQTT MQTT;

const int ldrPin = 32;   // GPIO25 (ADC)

void setup() {
    Serial.begin(115200);

    wifi.setup();
    MQTT.MQTTConnect();

    // ESP32 ADC setup
    analogReadResolution(12); // 0-4095
}

void loop() {
    int rawValue = analogRead(ldrPin); // read ADC (0-4095)

    // Convert to voltage (ESP32 ADC uses 3.3V reference typically)
    float voltage = rawValue * (3.3 / 4095.0);

    int percent = map(rawValue, 2047, 4095, 0, 100);
    percent = constrain(percent, 0, 100);

    Serial.print("Light %: ");
    Serial.println(percent);

    MQTT.sendData(TOPIC, (String(percent)).c_str());

    delay(1000);
}