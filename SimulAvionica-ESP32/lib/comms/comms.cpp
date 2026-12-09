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

// -- WiFi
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

// --- Mqtt

void mqttSetup(){
    mqttClient.setServer(MQTT_HOST, MQTT_PORT);
    //mqttClient.setCallback(mqttCallback);
}

void mqttCallback(char *topic, byte *payload, unsigned int length) //TODO: controllare tipo di payload
{
    char msg[256];
    memcpy(msg, payload, length);
    msg[length] = '\0';

   if (strcmp(topic, MQTT_TOPIC_HELLO_WEB) == 0 ){
    readHelloWeb((const char *)payload, length);
        

   }else if (strcmp(topic, MQTT_TOPIC_GEOFENCE) == 0){
    readJsonGeofence((const char*)payload, length);
    
   }else{
    Serial.println("ALERT: Topic not found");
   }
}

void mqttSend(){

}

void mqttLoop(){

}