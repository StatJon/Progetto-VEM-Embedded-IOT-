#pragma once

#include <WiFi.h> // Networking WiFi
#include <PubSubClient.h> // Client MQTT
#include <ArduinoJson.h>  // Parser JSON
#include <mqttPackets.h>

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""
#define MQTT_HOST "broker.hivemq.com"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "simulavionica-esp32"
#define MQTT_TOPIC_PREFIX "jonhiba_drone"
#define MQTT_TOPIC_HELLO_DRONE MQTT_TOPIC_PREFIX "/HelloDrone"
#define MQTT_TOPIC_HELLO_WEB MQTT_TOPIC_PREFIX "/HelloWeb"
#define MQTT_TOPIC_TELEMETRY MQTT_TOPIC_PREFIX "/Telemetry"
#define MQTT_TOPIC_GEOFENCE MQTT_TOPIC_PREFIX "/Geofence"

extern WiFiClient wifiClient;
extern PubSubClient mqttClient;

void wifiConnect();
void wifiCheck();

void mqttCallback(char *topic, byte *payload, unsigned int length);
void mqttSendTelemetry(const Telemetry &t);
void mqttReconnect();
void mqttSubscribeAll();
void mqttSetup();
void mqttLoop();
