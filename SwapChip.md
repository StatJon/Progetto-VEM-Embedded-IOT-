# Sostituzione custom chip (da fare dopo, non bloccante)

## Perché
I chip attuali in `chips/` hanno limitazioni:
- `chip-bmp280.wasm` legge solo lo slider `temp` (raw ADC 0..1048576): la pressione
  è derivata male → altitudine sballata (~19-21 km). Nessuno slider muove la pressione.
- `chip-compass.wasm` non legge gli attributi `azimuth`/`altitude` (stringhe assenti
  nel wasm) → campo magnetico sempre 0 → heading = solo declinazione.

Il resto del progetto (MPU, GPS, WiFi, MQTT, web) **non dipende** da questi swap.

## Swap 1 — BMP280 → BME280 (bonnyr)
Fonte: https://github.com/bonnyr/wokwi-bme280-custom-chip
- file già compilati: `chip/dist/chip.wasm` + `chip/dist/chip.json` (niente .c da compilare)

Passi:
1. Copia i due file in `SimulAvionica-ESP32/chips/` rinominandoli
   `bme280.chip.wasm` e `bme280.chip.json`.
2. `wokwi.toml`: aggiungi/sostituisci
   ```toml
   [[chip]]
   name = 'bme280'
   binary = 'chips/bme280.chip.wasm'
   ```
3. `diagram.json`: part `chip2` → `"type": "bme280"`; aggiorna i pin secondo
   `bme280.chip.json` (tipicamente `CSB→esp:5`, `VDD/VDDIO→esp:5V`, `SCK→18`, `SDI→23`,
   `SDO→19`, `GND→GND.2`).
4. Firmware `initBMP()`: `bmp.begin(BMP280_ADDRESS, 0x60);` (chip ID BME280;
   in SPI l'indirizzo è ignorato).
5. Verifica: slider `temperature` e `pressure` del chip → `bmpOut.pressure` e
   `bmpOut.altitude` si muovono.

## Swap 2 — Compass → HMC5883L con slider azimuth
Fonte: https://wokwi.com/projects/474472514120460289 (chip con controlli Az/Alt funzionanti)
1. Scarica `hmc5883l.chip.json` + `hmc5883l.chip.wasm` → in `chips/`.
2. `wokwi.toml`: `name = 'compass'` resta, `binary = 'chips/hmc5883l.chip.wasm'`.
3. `diagram.json`: `type` resta `chip-compass`; verifica nomi pin I2C (`SCL/SDA/VCC/GND`).
4. Firmware invariato (Adafruit_HMC5883_Unified, indirizzo 0x1E).
5. Verifica: slider `azimuth` → `hmcOut.heading` varia.

## Note
- Dopo lo swap basta riavviare la simulazione, nessun rebuild firmware.
- Setup deve stampare `INFO: BMP sensor is connected and ready` e
  `INFO: HMC sensor is connected and ready`.
- Rollback: ripristina i file originali in `chips/` e i vecchi `wokwi.toml`/`diagram.json`.