//---Libraries------------------------------------------------//

//General dependencies
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <HelloWorld.h> //testing

//Compass chip dependencies
#include <HMC5883L.h>

//BMP280 Barometer chip dependencies
#include <Adafruit_BMP280.h>

//GPS chip dependencies
#include "NMEA.h" //custom library in ./lib/NMEA

//------------------------------------------------------------//
//---Functions------------------------------------------------//


//------------------------------------------------------------//
//---loop-----------------------------------------------------//

void setup() {
  // put your setup code here, to run once:
  Serial.begin(11200);
  Serial.print("Hello, World!");
}

void loop() {
  HelloWorldClass Hello;
  Hello.printHelloWorld();

  // put your main code here, to run repeatedly:
}
//------------------------------------------------------------//
