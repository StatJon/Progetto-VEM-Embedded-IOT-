#pragma once // Avoids duplicates at runtime

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>

#include <Adafruit_Sensor.h>    //Adafruit sensors dependency
#include <Adafruit_MPU6050.h>   //Accel & Gyro MPU6050 dependencies
#include <Adafruit_HMC5883_U.h> //Compass chip dependencies
#include <Adafruit_BMP280.h>    //BMP280 Barometer chip dependencies
#include "NMEA.h"               //GPS chip dependencies, custom library in ./lib/NMEA

// -- Structs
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
  uint32_t time;
  bool geofenceAlert;
};

// -- Constants

const int pinGPS_RX = 16;   // SERIAL GPS RX
const int pinGPS_TX = 17;   // SERIAL GPS TX
const int pinSDA = 21;      // I2C Clock
const int pinSCL = 22;      // I2C Line
const int pinSCK = 18;      // SPI Clock
const int pinSDO = 19;      // SPI Master In Slave Out 
const int pinSDI = 23;      // SPI Master Out Slave In
const int pinBMP_CS = 5;    // SPI BMP Slave Select

const float seaLevelPressure_hPa = 1013.25f; 
const float declinationAngle_Rad = 0.22f;

// -- Globals

extern Adafruit_MPU6050 mpu;            // MotionProcessingUnit (AccelGyro)
extern Adafruit_BMP280 bmp;             // BarometricPressure (Barometer)
extern Adafruit_HMC5883_Unified hmc;    // HoneywellMagneticCompass (Compass)
extern NMEA gps;                        // NationalMarineElectronicsAssociation (GPS), GPS+RecommendedMinumumSpecificGNSSData

extern Telemetry telemetry;             // Telemetry Global

// -- Functions

void initI2C(int sda, int scl);
void initSPI(int sck, int sdo, int sdi);

void initMPU();
void initBMP();
void initHMC();
void initGPS();

void outMPU(Telemetry &t);
void outBMP(Telemetry &t);
void outHMC(Telemetry &t);
void outGPS(Telemetry &t);
void outTime(Telemetry &t);

void printTelemetry(const Telemetry &t);
void telemetryAndSensorsLoop(Telemetry &t);