#include "comms.h"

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
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("ALERT: Wifi connection lost, reconnecting...");
        wifiConnect();
    }
}