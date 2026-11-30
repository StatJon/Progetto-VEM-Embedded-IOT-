//---Libraries------------------------------------------------//

//General dependencies
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>

//Sensors
#include <Adafruit_MPU6050.h> //Accel & Gyro MPU6050 dependencies
#include <HMC5883L.h> //Compass chip dependencies
#include <Adafruit_BMP280.h> //BMP280 Barometer chip dependencies
#include "NMEA.h" //GPS chip dependencies, custom library in ./lib/NMEA

//Comunication
#include <PubSubClient.h> //Client MQTT
#include <ArduinoJson.h> //Parser JSON

//TODO Remove if useless
#include <HelloWorld.h> //testing
#include <MPU6050.h> //repository funzioni x MPU6050

//------------------------------------------------------------//
//---Constants------------------------------------------------//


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