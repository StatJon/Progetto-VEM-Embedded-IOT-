#include "sensors.h"

// -- Definitions

Adafruit_MPU6050 mpu;                                       // MotionProcessingUnit (AccelGyro)
Adafruit_BMP280 bmp(pinBMP_CS);                             // BarometricPressure (Barometer)
Adafruit_HMC5883_Unified hmc = Adafruit_HMC5883_Unified(1); // HoneywellMagneticCompass (Compass)
NMEA gps(GPRMC);                                            // NationalMarineElectronicsAssociation (GPS), GPS+RecommendedMinumumSpecificGNSSData

Telemetry telemetry;                                        // Telemetry Global

// -- Variables

unsigned long lastTelemetryMs;
const unsigned long TELEMETRY_INTERVAL_MS = 1000;

// -- Protocol Init Functions

void initI2C(int sda, int scl)
{
  Wire.begin(sda, scl);
  Serial.print("INFO: I2C initialized on pins: ");
  Serial.print(sda);
  Serial.print(", ");
  Serial.println(scl);
}

void initSPI(int sck, int sdo, int sdi)
{
  SPI.begin(sck, sdo, sdi);
  Serial.print("INFO: SPI initialized on pins: ");
  Serial.print(sck);
  Serial.print(", ");
  Serial.print(sdo);
  Serial.print(", ");
  Serial.println(sdi);
}

// -- Sensors Init Functions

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

// -- Output Functions

void outMPU(Telemetry &t)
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
}

void outBMP(Telemetry &t)
{
  sensors_event_t temp, pres;

  bmp.getPressureSensor()->getEvent(&pres);
  bmp.getTemperatureSensor()->getEvent(&temp);

  t.bmpOut.temp = temp.temperature;
  t.bmpOut.pressure = pres.pressure;
  t.bmpOut.altitude = bmp.readAltitude(seaLevelPressure_hPa);
}

void outHMC(Telemetry &t)
{
  sensors_event_t event;
  hmc.getEvent(&event);

  float heading = atan2(event.magnetic.y, event.magnetic.x);
  heading += declinationAngle_Rad;

  if (heading < 0)
    heading += 2 * PI;

  if (heading > 2 * PI)
    heading -= 2 * PI;

  float heading_Deg = heading * 180 / M_PI;

  t.hmcOut.heading = heading_Deg;
}

void outGPS(Telemetry &t)
{
  while (Serial2.available())
  {
    if (gps.decode(Serial2.read()))
    {
      t.gpsOut.lat = gps.gprmc_latitude();
      t.gpsOut.lon = gps.gprmc_longitude();
      t.gpsOut.speed = gps.gprmc_speed(MPS); // MPS == Meters per second
    }
  }
}

void outTime(Telemetry &t)
{
  t.time = millis();
}

// -- Telemetry Functions

void printTelemetry(const Telemetry &t)
{
  Serial.print("Timestamp ");
  Serial.println(t.time);

  Serial.print("MPU accel X:");
  Serial.print(t.mpuOut.accelx);
  Serial.print(" Y:");
  Serial.print(t.mpuOut.accely);
  Serial.print(" Z:");
  Serial.print(t.mpuOut.accelz);
  Serial.println(" m/s^2");

  Serial.print("MPU gyro  X:");
  Serial.print(t.mpuOut.gyrox);
  Serial.print(" Y:");
  Serial.print(t.mpuOut.gyroy);
  Serial.print(" Z:");
  Serial.print(t.mpuOut.gyroz);
  Serial.println(" rad/s");

  Serial.print("MPU temp  ");
  Serial.print(t.mpuOut.temp);
  Serial.println(" C");

  Serial.print("BMP temp  ");
  Serial.print(t.bmpOut.temp);
  Serial.println(" C");
  Serial.print("BMP press ");
  Serial.print(t.bmpOut.pressure);
  Serial.println(" hPa");
  Serial.print("BMP alt   ");
  Serial.print(t.bmpOut.altitude);
  Serial.println(" m");

  Serial.print("HMC heading ");
  Serial.print(t.hmcOut.heading);
  Serial.println(" deg");

  Serial.print("GPS lat ");
  Serial.print(t.gpsOut.lat);
  Serial.print(" deg, lon ");
  Serial.print(t.gpsOut.lon);
  Serial.print(" deg, speed ");
  Serial.print(t.gpsOut.speed);
  Serial.println(" m/s");

  Serial.print("Geofence Alert: ");
  Serial.println(t.geofenceAlert);
}

void telemetryAndSensorsLoop(Telemetry &t){
unsigned long nowMs = millis();
  if (nowMs - lastTelemetryMs >= TELEMETRY_INTERVAL_MS)
  {
    lastTelemetryMs = nowMs;
    Serial.println("INFO: New Telemetry Loop");
    outTime(t);
    outMPU(t);
    outBMP(t);
    outHMC(t);
    outGPS(t);
    printTelemetry(t);
  }
}