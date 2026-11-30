//--- Libraries------------------------------------------------//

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

//--- Credentials

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

#define MQTT_HOST "broker.hivemq.com"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "simulavionica-esp32"

#define MQTT_TOPIC_PREFIX "jonhiba/drone"

//---  Constants


//------------------------------------------------------------//
//---Functions------------------------------------------------//




//------------------------------------------------------------//
//---loop-----------------------------------------------------//

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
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