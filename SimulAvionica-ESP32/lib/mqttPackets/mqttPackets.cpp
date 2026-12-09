#include <mqttPackets.h>

char bufferTxMqtt[bufferMqtt_size];
char bufferRxMqtt[bufferMqtt_size];

void writeHelloDrone()
{
    JsonDocument msg;
    msg["msg"] = "Hello from drone!";
    serializeJson(msg, bufferTxMqtt, bufferMqtt_size);
}

void readHelloWeb(const char *payload, unsigned int length)
{
    JsonDocument msg;
    DeserializationError error = deserializeJson(msg, payload, length);
    if (error)
    {
        Serial.print(F("deserializeJson() failed: "));
        Serial.println(error.f_str());
        return;
    }
    Serial.print("INFO: HelloWeb received: ");
    Serial.println(msg["msg"].as<const char *>());
}

void writeJsonTelemetry(const Telemetry &t)
{
    JsonDocument msg;
    msg["timestamp"] = t.time;
    msg["accelx"] = t.mpuOut.accelx;
    msg["accely"] = t.mpuOut.accely;
    msg["accelz"] = t.mpuOut.accelz;
    msg["gyrox"] = t.mpuOut.gyrox;
    msg["gyroy"] = t.mpuOut.gyroy;
    msg["gyroz"] = t.mpuOut.gyroz;
    msg["temp"] = t.bmpOut.temp;
    msg["pressure"] = t.bmpOut.pressure;
    msg["altitude"] = t.bmpOut.altitude;
    msg["heading"] = t.hmcOut.heading;
    msg["lat"] = t.gpsOut.lat;
    msg["lon"] = t.gpsOut.lon;
    msg["speed"] = t.gpsOut.speed;
    msg["geofenceAlert"] = t.geofenceAlert;
    serializeJson(msg, bufferTxMqtt, bufferMqtt_size);
}

void readJsonGeofence(const char *payload, unsigned int length) //TODO, temp confermare dopo creazione pubsubclient
{
    JsonDocument msg;
    DeserializationError error = deserializeJson(msg, payload, length);
    if (error)
    {
        Serial.print(F("deserializeJson() failed: "));
        Serial.println(error.f_str());
        return;
    }
    geofenceDataDrone.lat = msg["lat"];
    geofenceDataDrone.lon = msg["lon"];
    geofenceDataDrone.radiusM = msg["radiusM"];
}
