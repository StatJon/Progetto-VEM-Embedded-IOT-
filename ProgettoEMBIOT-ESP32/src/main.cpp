//General dependencies
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>

//Compass chip dependencies
#include <HMC5883L.h>

//BMP280 Barometer chip dependencies
#include <Adafruit_BMP280.h>

//GPS chip dependencies
#include "NMEA.h" //custom library in ./lib/NMEA


void setup() {
  // put your setup code here, to run once:
  Serial.begin(11200);
  Serial.print("Hello, World!");
}

void loop() {
  // put your main code here, to run repeatedly:
}

