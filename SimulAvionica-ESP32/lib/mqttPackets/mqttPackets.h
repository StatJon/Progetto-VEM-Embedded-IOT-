#pragma once

#include <ArduinoJson.h>
#include <comms.h>
#include <telemetry.h>

const int bufferTxMqtt_size = 256;

extern char bufferTxMqtt[bufferTxMqtt_size];

void hello();
void writeJsonTelemetry(const Telemetry &t);


