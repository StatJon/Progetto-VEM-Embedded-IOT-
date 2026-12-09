#include "telemetry.h"

Telemetry telemetry;

void printTelemetry(const Telemetry &t)
{
  Serial.print("Timestamp ");
  Serial.println(t.time);

  Serial.print("MPU accel X:");
  Serial.print(t.mpuOut.accelx);
  Serial.print(" Y:");
  Serial.print(t.mpuOut.accely);
  Serial.print(" Z:");
  Serial.print(t.mpuOut.accelz);
  Serial.println(" m/s^2");

  Serial.print("MPU gyro  X:");
  Serial.print(t.mpuOut.gyrox);
  Serial.print(" Y:");
  Serial.print(t.mpuOut.gyroy);
  Serial.print(" Z:");
  Serial.print(t.mpuOut.gyroz);
  Serial.println(" rad/s");

  Serial.print("MPU temp  ");
  Serial.print(t.mpuOut.temp);
  Serial.println(" C");

  Serial.print("BMP temp  ");
  Serial.print(t.bmpOut.temp);
  Serial.println(" C");
  Serial.print("BMP press ");
  Serial.print(t.bmpOut.pressure);
  Serial.println(" hPa");
  Serial.print("BMP alt   ");
  Serial.print(t.bmpOut.altitude);
  Serial.println(" m");

  Serial.print("HMC heading ");
  Serial.print(t.hmcOut.heading);
  Serial.println(" deg");

  Serial.print("GPS lat ");
  Serial.print(t.gpsOut.lat);
  Serial.print(" deg, lon ");
  Serial.print(t.gpsOut.lon);
  Serial.print(" deg, speed ");
  Serial.print(t.gpsOut.speed);
  Serial.println(" m/s");

  Serial.print("Geofence Alert: ");
  Serial.println(t.geofenceAlert);
}