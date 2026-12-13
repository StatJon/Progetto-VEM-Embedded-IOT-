// --- Dependencies

// General dependencies
#include <Arduino.h>
#include <Wire.h>

// Modules
#include "comms.h"
#include "geofence.h"
#include "mqttPackets.h"
#include "sensors.h"
#include "telemetry.h"

unsigned long lastTelemetryMs;
const unsigned long TELEMETRY_INTERVAL_MS = 1000;

// --- MAIN

void setup()
{
  Serial.begin(115200);
  Serial.println("INFO: Setup start");

  resetGeofence();

  initI2C(pinSDA, pinSCL);
  initSPI(pinSCK, pinSDO, pinSDI);
  initMPU();
  initBMP();
  initHMC();
  initGPS();

  wifiConnect();
  mqttSetup();

  Serial.println("INFO: Setup finish");
}

void loop()
{
  wifiCheck();
  mqttLoop();

  // Loop telemetry, valutare se spostare in telemetry.h/cpp
  unsigned long nowMs = millis();
  if (nowMs - lastTelemetryMs >= TELEMETRY_INTERVAL_MS)
  {
    lastTelemetryMs = nowMs;
    Serial.println("INFO: New Telemetry Loop");

    outTime(telemetry);
    outMPU(telemetry);
    outBMP(telemetry);
    outHMC(telemetry);
    outGPS(telemetry);
    geofenceCheckAndAlert(telemetry);
    printTelemetry(telemetry);

  }
}
