#include <Arduino.h>
#include "telemetry.h"

Telemetry telemetry;

void printTelemetry(const Telemetry &t){
  Serial.print("MPU accel X:");
  Serial.print(telemetry.mpuOut.accelx);
  Serial.print(" Y:");
  Serial.print(telemetry.mpuOut.accely);
  Serial.print(" Z:");
  Serial.println(telemetry.mpuOut.accelz);
  Serial.print("MPU gyro  X:");
  Serial.print(telemetry.mpuOut.gyrox);
  Serial.print(" Y:");
  Serial.print(telemetry.mpuOut.gyroy);
  Serial.print(" Z:");
  Serial.println(telemetry.mpuOut.gyroz);
  Serial.print("MPU temp  ");
  Serial.println(telemetry.mpuOut.temp);
}