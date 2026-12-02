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

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""
#define MQTT_HOST "broker.hivemq.com"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "simulavionica-esp32"
#define MQTT_TOPIC_PREFIX "jonhiba/drone"

extern WiFiClient avionicaClient;
extern PubSubClient mqttClient;

void mqttCallback(char *topic, byte *payload, unsigned int length);
void wifiConnect();
void mqttSetup();
