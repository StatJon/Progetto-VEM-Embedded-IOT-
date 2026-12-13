#include "comms.h"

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

void mqttSendHello()
{
    writeHelloDrone();
    mqttClient.publish(MQTT_TOPIC_HELLO_DRONE, bufferTxMqtt);
}

void mqttSendTelemetry(const Telemetry &t)
{
    unsigned long nowMs = millis();
    if (nowMs - lastMqttPublishMs >= MQTT_PUBLISH_INTERVAL_MS)
    {
        lastMqttPublishMs = nowMs;

        writeJsonTelemetry(t);
        if (!mqttClient.publish(MQTT_TOPIC_TELEMETRY, bufferTxMqtt))
        {
            Serial.println("ALERT: MQTT telemetry publish failed");
        };
    }
}

void mqttReconnect()
{
    if (!mqttClient.connected())
    {
        Serial.print("INFO: Attempting MQTT connection ");
        if (mqttClient.connect(mqttClientId))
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
    mqttClient.setBufferSize(MQTT_BUFFER_SIZE);
    snprintf(mqttClientId, sizeof(mqttClientId), "%s%08lX", MQTT_CLIENT_ID_PREFIX, (unsigned long)esp_random()); // Stringa generata per debugging
    Serial.print("INFO: MQTT client id ");
    Serial.println(mqttClientId);
    while (!mqttClient.connect(mqttClientId))
    {
        Serial.print("ALERT: initial MQTT connect failed, rc=");
        Serial.println(mqttClient.state());
        delay(5000);
    }
    mqttSubscribeAll();
    mqttSendHello();
}

void mqttLoop()
{
    if (mqttClient.state() != MQTT_CONNECTED)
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