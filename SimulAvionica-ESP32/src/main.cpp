// --- Dependencies

// General dependencies
#include <Arduino.h>
#include <Wire.h>

// Modules
#include "sensors.h"
#include "telemetry.h"
#include "comms.h"

// --- MAIN

void setup()
{
  Serial.begin(115200);  
  Serial.println("INFO: Setup start");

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
  Serial.println("INFO: New Loop");
  outMPU(telemetry);
  outBMP(telemetry);
  outHMC(telemetry);
  outGPS(telemetry);
  printTelemetry(telemetry);
  delay(1000); // TODO Substitute with millis when implementing MQTT
}

//------------------------------------------------------------//

/*
accel x
accel y
accel z
gyro x
gyro y
azimut z
height
gps-latitude
gps-longitude
gps-speed

*/