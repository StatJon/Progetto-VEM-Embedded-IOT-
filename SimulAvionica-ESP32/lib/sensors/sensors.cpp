#include "sensors.h"

// --- Definitions

Adafruit_MPU6050 mpu;                                       // MotionProcessingUnit (AccelGyro)
Adafruit_BMP280 bmp;                                        // BarometricPressure (Barometer)
Adafruit_HMC5883_Unified hmc = Adafruit_HMC5883_Unified(1); // HoneywellMagneticCompass (Compass)
NMEA gps(GPRMC);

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

void initGPS() // Warning: uses gps-fake-chip, only prints out predetermined gps NMEA data, not a real sensor
{
  Serial2.begin(9600, SERIAL_8N1, pinGPS_RX, pinGPS_TX);
  Serial.println("INFO: GPS initialized - Serial2, 9600 baud");
}

// --- Output Functions

bool outMPU(Telemetry &t)
{
  sensors_event_t accel, gyro, temp;

  mpu.getAccelerometerSensor()->getEvent(&accel);
  mpu.getGyroSensor()->getEvent(&gyro);
  mpu.getTemperatureSensor()->getEvent(&temp);

  t.mpuOut.accelx = accel.acceleration.x;
  t.mpuOut.accely = accel.acceleration.y;
  t.mpuOut.accelz = accel.acceleration.z;
  t.mpuOut.gyrox = gyro.gyro.x;
  t.mpuOut.gyroy = gyro.gyro.y;
  t.mpuOut.gyroz = gyro.gyro.z;
  t.mpuOut.temp = temp.temperature;

  return true;
}

bool outBMP(Telemetry &t)
{
    return true;
}

bool outHMC(Telemetry &t)
{
    return true;
}

bool outGPS(Telemetry &t)
{
    return true;
}
