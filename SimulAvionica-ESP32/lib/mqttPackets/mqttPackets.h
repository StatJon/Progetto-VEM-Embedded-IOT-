#pragma once

#include <ArduinoJson.h>
#include <comms.h>
#include <telemetry.h>
#include <geofence.h>

// -- Constants
const int bufferMqtt_size = 256;

// -- Globals
// All data must be stored and read from the two mqtt buffers below
extern char bufferTxMqtt[bufferMqtt_size];
extern char bufferRxMqtt[bufferMqtt_size];

// -- Functions

// Mqtt test function
void writeHelloDrone();
void readHelloWeb(const char *payload, unsigned int length);
void writeJsonTelemetry(const Telemetry &t);
void readJsonGeofence(const char *payload, unsigned int length);

