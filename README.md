# SimulAvionica

Progetto Sistemi Embedded e IoT

## Topic e messaggi protocollo mqtt

### HelloDrone

`jonhiba_drone/HelloDrone`

```json
{
    "msg": "Hello from drone!"
}
```

### HelloWeb

`jonhiba_drone/HelloWeb`

```json
{
    "msg": "Hello from website!"
}
```

### Telemetry

`jonhiba_drone/Telemetry` — drone → web, QoS 1, non retained. Pubblicato ogni 1 s da `writeJsonTelemetry()`.

```json
{
    "timestamp": 123456,
    "accelx": 0.01,
    "accely": -0.02,
    "accelz": 9.81,
    "gyrox": 0.0,
    "gyroy": 0.0,
    "gyroz": 0.0,
    "temp": 25.3,
    "pressure": 1013.25,
    "altitude": 12.4,
    "heading": 90.0,
    "lat": 44.4944,
    "lon": 11.3408,
    "speed": 1.5,
    "geofenceAlert": false
}
```

| Campo | Tipo | Unità | Sorgente |
|---|---|---|---|
| `timestamp` | uint32 | ms (millis) | `t.time` |
| `accelx/y/z` | float | m/s² | MPU6050 |
| `gyrox/y/z` | float | rad/s | MPU6050 |
| `temp` | float | °C | BMP280 |
| `pressure` | float | hPa | BMP280 |
| `altitude` | float | m | BMP280 |
| `heading` | float | gradi | HMC5883L |
| `lat`, `lon` | float | gradi decimali | GPS (NMEA GPRMC) |
| `speed` | float | m/s | GPS (NMEA GPRMC) |
| `geofenceAlert` | bool | `true` = drone **fuori** dal geofence | `geofenceCheckAndAlert()` |

### Geofence

`jonhiba_drone/Geofence` — web → drone, QoS 1, retained. Pubblicato solo quando l'utente invia il form; parsato da `readJsonGeofence()` che sovrascrive `geofenceDataDrone`.

```json
{
    "lat": 44.4944,
    "lon": 11.3408,
    "radiusM": 100.0
}
```

`radiusM <= 0` disattiva il geofence (nessun alert).

# PlatformIO

Usare PlatformIO per buildare il firmware ed avviarlo
1. Aprire PlatformIO dalla sidebar
2. Home -> Quick access -> Open Folder -> Aprire cartella SimulAvionica-ESP32
3. Attendere il caricamento
4. Aprire PlatformIo dalla sidebar, dalla barra di sinistra doppio click su Project Tasks \ General \ Build
5. Attendere la build da terminale
6. Tornare alla lista dei file e selezionare diagram.json
7. Avviare con il tasto play nella schermata di wokwi

Nota: Il build NON è sincronizzato su git, buildare ad ogni modifica

# Progressi / Da ricordare

**Fare librerie per:**
- BMP6050
- BMP280
- GPS
- Compass

**Fare logica setup-loop**

**Setup MQTT**

**Connessioni MQTT**

**Interfaccia HTML**

# Risorse

Progetto WOKWI: https://wokwi.com/projects/448038076036140033

## Link
MQTT BME 280: https://randomnerdtutorials.com/esp32-mqtt-publish-bme280-arduino/


# Progetto
Avionica per drone

Avionica composta da:
ESP32 (a cui connettere tutti i sensori e con logica per output dati finale)
Sensore Accel+Gyro per stabilità
Sensore Barometro per altitudine
Sensore Magnetometro per direzione
Sensore GPS per posizione

L'ESP32 invia l'output con tutti i dati ad un server MQTT (HiveMQ)

Il server MQTT si connette ad un webserver (su PC locale)

Il webserver mostra una pagina web su cui sono visualizzati i dati dell'avionica e permette la modifica dei valori di sicurezza e/o recinto GPS


## ESP32

### Wokwi

| **Scopo Principale**        | **Tipo Sensore**                 | **Modulo**                | **Interfaccia** | **Libreria (Nome in platformio.ini)** |
| --------------------------- | -------------------------------- | ------------------------- | --------------- | ------------------------------------- |
| **Assetto e Stabilità**     | IMU (Accelerometro + Giroscopio) | **MPU-6050**              | I2C             | `adafruit/Adafruit MPU6050`           |
| **Altitudine (Quota)**      | Barometro (Pressione)            | **BMP280**                | I2C             | `adafruit/Adafruit BMP280 Library`    |
| **Direzione (Bussola)**     | Magnetometro                     | **HMC5883L** (o QMC5883L) | I2C             | `adafruit/Adafruit HMC5883 Unified`   |
| **Posizione (Navigazione)** | GPS                              | **U-blox NEO-6M**         | UART (Seriale)  | `mikalhart/TinyGPSPlus`               |

GPS: https://wokwi.com/projects/364564489967821825
Barometro: https://wokwi.com/projects/394841903979791361
Accel+Gyro: https://docs.wokwi.com/parts/wokwi-mpu6050
Bussola: https://wokwi.com/projects/393696922329266177

