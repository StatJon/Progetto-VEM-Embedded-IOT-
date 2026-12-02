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

WiFiClient avionicaClient;
PubSubClient mqttClient(avionicaClient);

// --- Mqtt
void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    char msg[128];
    memcpy(msg, payload, length);
    msg[length] = '\0';
}

void wifiConnect()
{
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

    Serial.println("Connessione in corso ");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("Wifi connesso con successo");
    Serial.println("IP : " + WiFi.localIP().toString());
}

void mqttSetup(){
    mqttClient.setServer(MQTT_HOST, MQTT_PORT);
}