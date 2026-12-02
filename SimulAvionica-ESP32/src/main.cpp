// --- Libraries

// General dependencies
#include <Arduino.h>
#include <Wire.h>

#include <WiFi.h>

// Sensors
#include <Adafruit_Sensor.h>    //Adafruit sensors dependency
#include <Adafruit_MPU6050.h>   //Accel & Gyro MPU6050 dependencies
#include <Adafruit_HMC5883_U.h> //Compass chip dependencies
#include <Adafruit_BMP280.h>    //BMP280 Barometer chip dependencies
#include "NMEA.h"               //GPS chip dependencies, custom library in ./lib/NMEA

// Comunication
#include <PubSubClient.h> //Client MQTT
#include <ArduinoJson.h>  //Parser JSON

// --- Definitions and constants

// Credentials

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

#define MQTT_HOST "broker.hivemq.com"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "simulavionica-esp32"

#define MQTT_TOPIC_PREFIX "jonhiba/drone"


WiFiClient avionicaClient;
PubSubClient mqttClient(avionicaClient);



// Structs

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

// Globals

Telemetry telemetry;

const int pinGPS_RX = 16;
const int pinGPS_TX = 17;

const int pinSDA = 21;
const int pinSCL = 22;

Adafruit_MPU6050 mpu;                                       // MotionProcessingUnit (AccelGyro)
Adafruit_BMP280 bmp;                                        // BarometricPressure (Barometer)
Adafruit_HMC5883_Unified hmc = Adafruit_HMC5883_Unified(1); // HoneywellMagneticCompass (Compass)
NMEA gps(GPRMC);                                            // NationalMarineElectronicsAssociation (GPS), GPS+RecommendedMinumumSpecificGNSSData

// --- Mqtt
void mqttCallback (char* topic, byte* payload, unsigned int length){
  char msg[128];
  memcpy(msg, payload, length);
  msg[length] = '\0';
  

}

// --- Init Functions

void initI2C(int sda, int scl)
{
  Wire.begin(sda, scl);
  Serial.print("INFO: I2C initialized on pins: ");
  Serial.print(sda);
  Serial.print("; ");
  Serial.println(scl);
}

void initMPU()
{
  if (!mpu.begin())
  {
    Serial.println("ERROR: MPU sensor not found");
  }
  else
  {
    mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
    mpu.setGyroRange(MPU6050_RANGE_250_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    Serial.println("INFO: MPU sensor is connected and ready");
  }
}

void initBMP()
{
  if (!bmp.begin())
  {
    Serial.println("ERROR: BMP sensor not found");
  }
  else
  {
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                    Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16,
                    Adafruit_BMP280::FILTER_X16,
                    Adafruit_BMP280::STANDBY_MS_500);
    Serial.println("INFO: BMP sensor is connected and ready");
  }
}

void initHMC()
{
  if (!hmc.begin())
  {
    Serial.println("ERROR: HMC sensor not found");
  }
  else
  {
    hmc.setMagGain(HMC5883_MAGGAIN_1_3);
    Serial.println("INFO: HMC sensor is connected and ready");
  }
}

void initGPS() // Warning: uses gps-fake, only prints out predetermined gps NMEA data, not a real sensor
{
  Serial2.begin(9600, SERIAL_8N1, pinGPS_RX, pinGPS_TX);
  Serial.println("INFO: GPS initialized - Serial2, 9600 baud");
}

// --- Sensor output Functions

bool outMPU(Telemetry &telemetry)
{

  sensors_event_t accel, gyro, temp;

  mpu.getAccelerometerSensor()->getEvent(&accel);
  mpu.getGyroSensor()->getEvent(&gyro);
  mpu.getTemperatureSensor()->getEvent(&temp);

  telemetry.mpuOut.accelx = accel.acceleration.x;
  telemetry.mpuOut.accely = accel.acceleration.y;
  telemetry.mpuOut.accelz = accel.acceleration.z;
  telemetry.mpuOut.gyrox = gyro.gyro.x;
  telemetry.mpuOut.gyroy = gyro.gyro.y;
  telemetry.mpuOut.gyroz = gyro.gyro.z;
  telemetry.mpuOut.temp = temp.temperature;

  return true;
}

void outBMP()
{
}

void outHMC()
{
}

void outGPS()
{
}

// --- Helper Functions

void printTelemetry(Telemetry &telemetry){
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

// --- MAIN

void setup()
{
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
  initBMP();
  initHMC();
  initGPS();
}

void loop()
{
  outMPU(telemetry);
  printTelemetry(telemetry);
  delay(500); //TODO Substitute with millis when implementing MQTT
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