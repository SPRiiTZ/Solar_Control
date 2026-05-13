#ifndef MQTTPUBSUB_HPP
#define MQTTPUBSUB_HPP

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

#define wifiSSID "SPRiiTZ"
#define wifiPASS "Hotspot1"
#define mqttSERVER "172.20.10.3"
#define mqttPORT 1883

WiFiClient espClient;
PubSubClient client(espClient);

struct struct_Wifi{
  void setup(){
    WiFi.begin(wifiSSID, wifiPASS);

    while(WiFi.status() != WL_CONNECTED){
      delay(500);
      Serial.print("-");
    }

    Serial.print("\nConnected to ");
    Serial.println(wifiSSID);
    Serial.print("\nIP address: ");
    Serial.println(WiFi.localIP());
    }
};

struct struct_MQTT{
  
  static int stepperPosition;

  void MQTTConnect(){
    client.setServer(mqttSERVER, mqttPORT);
    client.setCallback(callback);
    
    if (!client.connected()) {
      if (client.connect("ESP32Client")) {
        Serial.println("Connected to MQTT");
        client.subscribe("esp32/stepper");
      }
    }
  }

  void MQTTSubscribe(char* TOPIC){
    client.subscribe(TOPIC);
  }

  static void callback(char* topic, byte* message, unsigned int length) {
    Serial.print("Message arrived on topic: ");
    Serial.print(topic);
    Serial.print(". Message: ");
    String messageTemp;
    
    for (int i = 0; i < length; i++) {
      Serial.print((char)message[i]);
      messageTemp += (char)message[i];
    }
    Serial.println();

    // Feel free to add more if statements to control more GPIOs with MQTT

    // If a message is received on the topic esp32/output, you check if the message is either "on" or "off". 
    // Changes the output state according to the message

    if (String(topic) == "esp32/stepper")
    {
      if (messageTemp == "10"){
        stepperPosition = 10;
      }
      if (messageTemp == "20"){
        stepperPosition = 20;
      }
    }
    

    /*
    if (String(topic) == "esp32/output") {
      Serial.print("Changing output to ");
      if(messageTemp == "on"){
        Serial.println("on");
        digitalWrite(ledPin, HIGH);
      }
      else if(messageTemp == "off"){
        Serial.println("off");
        digitalWrite(ledPin, LOW);
      }
    }
    */
  }

  void sendData(char* topic, float payload){
    if (!client.connected()) MQTTConnect();
    client.loop();
    if (topic == "esp32/temp"){
      if (isnan(payload)) {
        Serial.println("Fejl: Kunne ikke læse Dallas!");
        return;
      }
      client.publish(topic, (String(payload) + " °C").c_str());
    }
    if (topic == "esp32/ldr"){
      client.publish(topic, (String(payload) + " %").c_str());
    }
  }

  void receiveData(){
    if (!client.connected()) MQTTConnect();
    client.loop();
  }
};

int struct_MQTT::stepperPosition = 0;  // add this
#endif