#pragma once // Avoids duplicates at runtime

#include <Arduino.h>
#include <Wire.h>

#include "telemetry.h"

#include <Adafruit_Sensor.h>    //Adafruit sensors dependency
#include <Adafruit_MPU6050.h>   //Accel & Gyro MPU6050 dependencies
#include <Adafruit_HMC5883_U.h> //Compass chip dependencies
#include <Adafruit_BMP280.h>    //BMP280 Barometer chip dependencies
#include "NMEA.h"               //GPS chip dependencies, custom library in ./lib/NMEA

const int pinGPS_RX = 16;
const int pinGPS_TX = 17;
const int pinSDA = 21;
const int pinSCL = 22;

extern Adafruit_MPU6050 mpu;                                       // MotionProcessingUnit (AccelGyro)
extern Adafruit_BMP280 bmp;                                        // BarometricPressure (Barometer)
extern Adafruit_HMC5883_Unified hmc;
extern NMEA gps;                                            // NationalMarineElectronicsAssociation (GPS), GPS+RecommendedMinumumSpecificGNSSData

void initI2C(int sda, int scl);

void initMPU();
void initBMP();
void initHMC();
void initGPS();

bool outMPU(Telemetry &t);
bool outBMP(Telemetry &t);
bool outHMC(Telemetry &t);
bool outGPS(Telemetry &t);