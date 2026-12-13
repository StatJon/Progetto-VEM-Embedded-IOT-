#include "comms.h"

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);
unsigned long lastMqttReconnectMs = MQTT_RECONNECT_INTERVAL_MS;
unsigned long lastMqttPublishMs = MQTT_PUBLISH_INTERVAL_MS;
char mqttClientId[32];
char bufferTxMqtt[MQTT_BUFFER_SIZE];
char bufferRxMqtt[MQTT_BUFFER_SIZE];
