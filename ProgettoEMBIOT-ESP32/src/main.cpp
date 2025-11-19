//General dependencies
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>

//Compass chip dependencies
#include <Adafruit_HMC5883_U.h>

//BMP280 Barometer chip dependencies
#include <Adafruit_BMP280.h>

//GPS chip dependencies
#include "NMEA.h" //custom library in ./lib/NMEA


void setup() {
  // put your setup code here, to run once:
  int result = myFunction(2, 3);
}

void loop() {
  // put your main code here, to run repeatedly:
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}