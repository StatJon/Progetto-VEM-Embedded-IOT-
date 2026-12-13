#pragma once

/*
File .h

Funzioni:
Possiede tutte le dipendenze del proprio file .cpp
Espone le variabili e le funzioni del proprio file .cpp

Contiene:
- #include
- #define
- extern (serve per esporre le variabili all'esterno. | Struttura: extern Tipo nome | Esempio: extern WiFiClient avionicaClient)
- firme delle funzioni (servono per esporre le funzioni all'esterno basta copia incollare la firma della funzione nel file .cpp, la firma è tutto quello che non è il corpo | Esempio: void HelloWorld(int parametro); )
*/

#include <WiFi.h> // Networking WiFi
#include <PubSubClient.h> // Client MQTT
#include <ArduinoJson.h>  // Parser JSON
#include <mqttPackets.h>
#include <telemetry.h>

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
void mqttSend();
void mqttReconnect();
void mqttSubscribeAll();
void mqttSetup();
void mqttLoop();
