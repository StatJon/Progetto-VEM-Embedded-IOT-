//--- Libraries

//General dependencies
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <WiFi.h>

//Sensors
#include <Adafruit_Sensor.h> //Adafruit sensors dependency
#include <Adafruit_MPU6050.h> //Accel & Gyro MPU6050 dependencies
#include <Adafruit_HMC5883_U.h> //Compass chip dependencies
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


WiFiClient avionicaClient;
PubSubClient mqttClient(avionicaClient);





//---  Globals

const int pinGPS_RX = 16;
const int pinGPS_TX = 17;

const int pinSDA = 21;
const int pinSCL = 22;

Adafruit_MPU6050 mpu; // MotionProcessingUnit (AccelGyro)
Adafruit_BMP280 bmp; // BarometricPressure (Barometer)
Adafruit_HMC5883_Unified hmc; //HoneywellMagneticCompass (Compass)
NMEA gps(GPRMC); // NationalMarineElectronicsAssociation (GPS), GPS+RecommendedMinumumSpecificGNSSData
//---Mqtt
void mqttCallback (char* topic, byte* payload, unsigned int length){
  char msg[128];
  memcpy(msg, payload, length);
  msg[length] = '\0';
  

}

//---Init Functions

void initI2C(int sda, int scl) {
  Wire.begin(sda, scl);
  Serial.print("INFO: I2C initialized on pins: ");
  Serial.print(sda);
  Serial.print("; ");
  Serial.println(scl);
}

void initMPU() {
  if (!mpu.begin()) {
    Serial.println("ERROR: MPU sensor not found");
  } else {
    Serial.println("INFO: MPU sensor connected and ready");
    mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
    mpu.setGyroRange(MPU6050_RANGE_250_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    Serial.print("INFO: MPU sensor configured: ");
    Serial.print(mpu.getAccelerometerRange());
    Serial.print("; ");
    Serial.print(mpu.getGyroRange());
    Serial.print("; ");
    Serial.println(mpu.getFilterBandwidth());
  }
}

void initBMP() {
  
}

void initHMC() {

}

void initGPS() {

}

//---Test Functions--------------------------------------------//

void testMPU() {

};

void testBMP() {

};

void testHMC() {

};

void testGPS() {

};


//---loop-----------------------------------------------------//


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, World!");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6 );

  Serial.println("Connessione in corso ");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("Wifi connesso con successo");
  Serial.println("IP : "+ WiFi.localIP());

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  

  initI2C(pinSDA,pinSCL);
  initMPU();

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