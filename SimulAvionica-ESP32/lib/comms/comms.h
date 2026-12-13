#pragma once

#include <WiFi.h> // Networking WiFi
#include <PubSubClient.h> // Client MQTT
#include <ArduinoJson.h>  // Parser JSON
#include <geofence.h>

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""
#define MQTT_HOST IPAddress(3, 75, 53, 208)
//#define MQTT_HOST "broker.hivemq.com"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID_PREFIX "simulavionica-esp32-"

#define MQTT_TOPIC_PREFIX "jonhiba_drone"
#define MQTT_TOPIC_HELLO_DRONE MQTT_TOPIC_PREFIX "/HelloDrone"
#define MQTT_TOPIC_HELLO_WEB MQTT_TOPIC_PREFIX "/HelloWeb"
#define MQTT_TOPIC_TELEMETRY MQTT_TOPIC_PREFIX "/Telemetry"
#define MQTT_TOPIC_GEOFENCE MQTT_TOPIC_PREFIX "/Geofence"

#define MQTT_BUFFER_SIZE 512
#define MQTT_RECONNECT_INTERVAL_MS 10000
#define MQTT_PUBLISH_INTERVAL_MS 1000

extern WiFiClient wifiClient;
extern PubSubClient mqttClient;
extern unsigned long lastMqttReconnectMs;
extern unsigned long lastMqttPublishMs;
extern char mqttClientId[32];
extern char bufferTxMqtt[MQTT_BUFFER_SIZE];
extern char bufferRxMqtt[MQTT_BUFFER_SIZE];

// -- Wifi
void wifiConnect();
void wifiCheck();

// -- Packets
void writeHelloDrone();
void readHelloWeb(const char *payload, unsigned int length);
void writeJsonTelemetry(const Telemetry &t);
void readJsonGeofence(const char *payload, unsigned int length);

// -- Mqtt
void mqttCallback(char *topic, byte *payload, unsigned int length);
void mqttSendHello();
void mqttSendTelemetry(const Telemetry &t);
void mqttReconnect();
void mqttSubscribeAll();
void mqttSetup();
void mqttLoop();
