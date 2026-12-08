#pragma once

#include <ArduinoJson.h>
#include <comms.h>
#include <telemetry.h>
#include <geofence.h>

const int bufferTxMqtt_size = 256;

extern char bufferTxMqtt[bufferTxMqtt_size];

void hello();
void writeJsonTelemetry(const Telemetry &t);
void readJsonGeofence(); //TODO Da completare una volta finita comms.h/.cpp

