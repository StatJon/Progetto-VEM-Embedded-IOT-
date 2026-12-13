// --- Dependencies

// General dependencies
#include <Arduino.h>
#include <Wire.h>

// Modules
#include "comms.h"
#include "geofence.h"
#include "mqttPackets.h"
#include "sensors.h"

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
  telemetryAndSensorsLoop(telemetry);
  geofenceCheckAndAlert(telemetry);
  mqttSendTelemetry(telemetry);
}
