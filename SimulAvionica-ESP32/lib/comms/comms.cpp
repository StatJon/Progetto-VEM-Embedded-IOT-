/*
File .cpp

Funzioni:
Definisce le variabili e le funzioni esposte nel relativo file .h

Contiene:
- #include al proprio file .h (ricorda che tutte le dipendenze sono nel file .h, quindi questo include prende tutte quelle dipendenze)
- Definizioni di variabili
- Definizioni di funzioni
*/

#include "comms.h"

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);
unsigned long lastMqttReconnectMs = 0;
const unsigned long MQTT_RECONNECT_INTERVAL_MS = 5000;

// -- WiFi
void wifiConnect()
{
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);
    Serial.println("INFO: Connecting to Wifi");
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("INFO: Wifi successfully connected");
    Serial.println("IP : " + WiFi.localIP().toString());
}

void wifiCheck()
{
    if (!wifiClient.connected()){
        Serial.println("ALERT: Wifi connection lost, reconnecting...");
        wifiConnect();
    }
}

// --- Mqtt

void mqttSubscribeAll()
{
    mqttClient.subscribe(MQTT_TOPIC_HELLO_WEB, 1);
    mqttClient.subscribe(MQTT_TOPIC_GEOFENCE, 1);
}

void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    if (strcmp(topic, MQTT_TOPIC_HELLO_WEB) == 0)
    {
        readHelloWeb((const char *)payload, length);
    }
    else if (strcmp(topic, MQTT_TOPIC_GEOFENCE) == 0)
    {
        readJsonGeofence((const char *)payload, length);
    }
    else
    {
        Serial.println("ALERT: Topic not found");
    }
}

void mqttSend()
{
}

void mqttReconnect()
{
    if (!mqttClient.connected())
    {
        Serial.print("INFO: Attempting MQTT connection ");
        if (mqttClient.connect(MQTT_CLIENT_ID))
        {
            Serial.print("INFO: MQTT connection established");
            mqttSubscribeAll();
        }
        else
        {
            Serial.print("ALERT: MQTT Connection failed, rc=");
            Serial.print(mqttClient.state());
            Serial.print("INFO retrying MQTT connection in ");
            Serial.print(MQTT_RECONNECT_INTERVAL_MS);
            Serial.println(" ms");
        }
    }
}

void mqttSetup()
{
    mqttClient.setServer(MQTT_HOST, MQTT_PORT);
    mqttClient.setCallback(mqttCallback);
    mqttClient.connect(MQTT_CLIENT_ID);
    mqttSubscribeAll();
}

void mqttLoop()
{
    if (!mqttClient.connected())
    {
        unsigned long nowMs = millis();
        if (nowMs - lastMqttReconnectMs >= MQTT_RECONNECT_INTERVAL_MS)
        {
            lastMqttReconnectMs = nowMs;
            mqttReconnect();
        }
    }
    mqttClient.loop();
}