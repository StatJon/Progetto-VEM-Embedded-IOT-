#pragma once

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
};

extern Telemetry telemetry;

void printTelemetry(const Telemetry &t);