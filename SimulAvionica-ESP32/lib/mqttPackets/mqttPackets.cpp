#include <mqttPackets.h>

char bufferTxMqtt[bufferTxMqtt_size];

void hello() {
    JsonDocument msg;
    msg["msg"] = "Hello from drone!";
    serializeJson(msg, bufferTxMqtt, bufferTxMqtt_size);
}

void writeJsonTelemetry(const Telemetry &t) {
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
    serializeJson(msg, bufferTxMqtt, bufferTxMqtt_size);
}
