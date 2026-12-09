#pragma once

#include <Arduino.h>

// -- Structs
struct MpuOut
{
  float accelx, accely, accelz, gyrox, gyroy, gyroz, temp;
};
struct BmpOut
{
  float temp, pressure, altitude;
};
struct HmcOut
{
  float heading;
};
struct GpsOut
{
  float lat, lon, speed;
};
struct Telemetry
{
  MpuOut mpuOut;
  BmpOut bmpOut;
  HmcOut hmcOut;
  GpsOut gpsOut;
  uint32_t time;
  bool geofenceAlert;
  
};

// -- Globals
extern Telemetry telemetry;

// -- Functions
void printTelemetry(const Telemetry &t);
