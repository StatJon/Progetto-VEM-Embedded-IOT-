# Riepilogo progetto VEM Embedded IoT

Avionica drone su ESP32 (Wokwi) + broker MQTT HiveMQ + pagina web RicevAvionica.

## Indice

- [Introduzione e visione d'insieme](#introduzione-e-visione-dinsieme)
- [Architettura e componenti](#architettura-e-componenti)
  - [SimulAvionica-ESP32](#simulavionica-esp32-repo-progettoembiot-esp32)
  - [RicevAvionica (pagina web)](#ricevavionica-pagina-web)
  - [Broker MQTT (HiveMQ online)](#broker-mqtt-hivemq-online)
  - [Connettività tramite HiveMQ](#connettività-tramite-hivemq)
  - [Protocollo topic](#protocollo-topic)
- [Piano di sviluppo](#piano-di-sviluppo)
  - [1. Completare le parti di base mancanti (chip e librerie)](#1-completare-le-parti-di-base-mancanti-chip-e-librerie)
  - [2. Decisione del pacchetto MQTT](#2-decisione-del-pacchetto-mqtt)
  - [3. Creazione di SimulAvionica (firmware)](#3-creazione-di-simulavionica-firmware)
  - [4. Creazione di RicevAvionica](#4-creazione-di-ricevavionica)
  - [5. Setup e uso di HiveMQ (passo passo)](#5-setup-e-uso-di-hivemq-passo-passo)
  - [6. Build e collegamento dei componenti via MQTT](#6-build-e-collegamento-dei-componenti-via-mqtt)
  - [7. Run finale (MVP online)](#7-run-finale-mvp-online)
- [Sezione facoltativa: flusso locale e offline (non MVP)](#sezione-facoltativa-flusso-locale-e-offline-non-mvp)
- [Decisioni prese](#decisioni-prese)

## Introduzione e visione d'insieme

- **Architettura (3 componenti + broker):** 
    - **SimulAvionica-ESP32**: firmware che legge i sensori/chip e pubblica la telemetria JSON, ricevendo i config.
    - **broker HiveMQ online**: instrada i messaggi per topic.
    - **RicevAvionica**: pagina web che mostra la telemetria e invia target/sicurezza/geofence. 
    - **Topics MQTT** (per ora 5).
    
- **Piano di sviluppo (MVP online):** 7 passaggi
    1. sistemare chip e librerie
    2. scegliere i pacchetti MQTT 
    3. scrivere il firmware 
    4. creare la pagina web 
    5. configurare HiveMQ 
    6. build e collegamento
    7. run finale su Wokwi + HiveMQ. 
    8. (Facoltativo) Parte locale/Docker (sim-locale, Mosquitto in Docker, ESP32 reale) solo se rimane tempo e non risulta complessa.

## Architettura e componenti

### SimulAvionica-ESP32

- Firmware ESP32 (PlatformIO, env esp32dev, framework Arduino): è il codice che gira in Wokwi o su ESP32 reale.
- Simulazione Wokwi: board esp32-devkit + sensori collegati:
  - MPU-6050 accel/gyro (I2C, GPIO 21/22)
  - BMP280 barometro (I2C, custom chip con slider temperatura)
  - Bussola HMC5883L (I2C, custom chip con slider azimuth/altitude)
  - GPS-fake (custom chip su UART: emette frasi NMEA 0183 pre-registrate a 9600 baud, rotta fissa)
- Responsabilità del firmware: leggere i chip, convertire in valori fisici (quota, heading, coordinate), comporre il JSON di telemetria, gestire WiFi + connessione MQTT (reconnect, Last Will), iscriversi ai topic di configurazione (target, sicurezza/geofence) e applicarli, pubblicare la telemetria.

### RicevAvionica-Web

- Pagina statica: index.html + app.js + libreria MQTT.js locale (vendored, non CDN: file scaricato nel progetto, così la pagina funziona anche offline) + CSS minimo.
- Mostra la telemetria in tempo reale, lo stato del drone e gli alert.
- Invia i comandi: coordinate target, limiti di sicurezza, geofence.

### Broker MQTT (HiveMQ online)

- Opzione semplice (MVP): broker pubblico broker.hivemq.com — TCP porta 1883 per l'ESP32, WebSocket porta 8000 con path /mqtt per il browser, anonimo.
- Opzione con account (NO): cluster HiveMQ Cloud — hostname proprio, porta 8883 MQTT/TLS con credenziali, WebSocket 8000 path /mqtt (wss su 8883).
- Nota: la simulazione Wokwi può raggiungere solo broker su internet.

### Connettività tramite HiveMQ (flusso MVP online)

- ESP32 in Wokwi → WiFi "Wokwi-GUEST" → broker.hivemq.com:1883 (TCP).
- Pagina web nel browser → ws://broker.hivemq.com:8000/mqtt (WebSocket).
- Broker pubblico senza autenticazione: usare un prefisso topic univoco (es. statjon-vem/drone/...), solo demo, niente dati sensibili. Con cluster Cloud: username/password + TLS.
- Il flusso locale/offline con Mosquitto in Docker è descritto nella sezione facoltativa in fondo.

### Protocollo: topic (contratto comune a tutti i componenti)

| Topic | Direzione | Contenuto |
|---|---|---|
| drone/avionics/telemetry | SimulAvionica → RicevAvionica | JSON: ts, accel x/y/z, gyro x/y, azimuth, altitude, gps lat/lon/speed, state (idle/enroute/arrived) |
| drone/avionics/status | SimulAvionica → RicevAvionica | online / offline (retained, Last Will) |
| drone/avionics/alert | SimulAvionica → RicevAvionica | alert geofence / quota / velocità |
| drone/config/target | RicevAvionica → SimulAvionica | lat, lon, alt (retained) |
| drone/config/safety | RicevAvionica → SimulAvionica | max_altitude, max_speed, geofence centro + raggio (retained) |

QoS 1 su tutti i topic; retained su status e config.

## Piano di sviluppo

### 1. Completare le parti di base mancanti (chip e librerie)

- platformio.ini: aggiungere client MQTT (PubSubClient) e libreria JSON (ArduinoJson); WiFi è già nel core ESP32.
- secrets.h (gitignorato): credenziali WiFi, host/porta broker, client id, username/password se Cloud.
- diagram.json: spostare il GPS-fake da UART0 a Serial2 (GPIO16/17) e correggere l'incrocio TX/RX.
- Librerie: eliminare o riempire lib "MPU6050 Accel-Gyro" (vuota), usare direttamente Adafruit MPU6050; tenere lib NMEA per il parsing GPS.
- wokwi.toml: path con slash (Linux); Serial.begin a 9600.
- Chip: il gps-fake va bene per l'MVP (rotta pre-registrata); sostituibile in seguito senza cambiare il firmware, perché l'interfaccia resta NMEA su UART a 9600.

### 2. Decisione del pacchetto MQTT

- Firmware ESP32: PubSubClient + ArduinoJson.
- Pagina web: MQTT.js in file locale vendored (funziona anche offline).
- Broker: HiveMQ online (broker pubblico broker.hivemq.com, oppure cluster HiveMQ Cloud con credenziali).
- Protocollo: i 5 topic della tabella sopra.

### 3. Creazione di SimulAvionica (firmware)

- main.cpp con setup/loop reali: init Wire + sensori, Serial2 per il GPS, WiFi, MQTT con LWT.
- Interfacce per i dati in entrata dai chip:
  - I2C: MPU6050 (accel/gyro), BMP280 (pressione → quota), bussola (azimuth).
  - UART: GPS-fake → frasi NMEA → parsing con lib NMEA → lat/lon/speed.
- Funzioni helper dedicate, in moduli separati dentro lib/ per leggibilità e manutenzione:
  - composizione del pacchetto JSON di telemetria
  - connessione e reconnect WiFi/MQTT
  - gestione dei config ricevuti (target, sicurezza, geofence)
  - controllo geofence e limiti → generazione alert
  - modello di movimento 0 → max-speed → 0 verso il target (stati idle/enroute/arrived)
- Publish della telemetria a intervallo fisso nel loop.

### 4. Creazione di RicevAvionica

- Schermata unica minimale:
  - stato: connessione broker + stato drone (online/offline)
  - griglia telemetria aggiornata a ogni messaggio
  - form invio target (lat/lon/alt)
  - form invio sicurezza (max quota, max velocità, geofence centro + raggio)
  - log degli alert
- Connessione WebSocket con host configurabile dalla pagina (broker HiveMQ online).

### 5. Setup e uso di HiveMQ (passo passo)

- **Opzione A — broker pubblico (consigliata per l'MVP, zero configurazione):**
  1. Nessuna registrazione: si usa direttamente broker.hivemq.com.
  2. Firmware: MQTT_HOST=broker.hivemq.com, MQTT_PORT=1883, nessuna credenziale e nessun TLS; prefisso topic univoco.
  3. Pagina web: connetti a ws://broker.hivemq.com:8000/mqtt con MQTT.js.
  4. Verifica: la pagina mostra lo stato drone online; oppure client MQTT di test su drone/#.
- **Opzione B — HiveMQ Cloud (account, broker privato con credenziali):**
  1. Console hivemq.com → "Start on HiveMQ Cloud" → crea un cluster Serverless (gratuito) → attendi l'avvio (~2 min).
  2. Dalla pagina del cluster, sezione Connection: leggi l'hostname (es. xxxx.s1.eu.hivemq.cloud) e le porte: 8883 MQTT/TLS, 8000 WebSocket path /mqtt.
  3. Sezione Credentials/Access: crea una access key → ottieni username e password.
  4. Test di collegamento (client MQTT, oppure pagina Clients della console per vedere i client connessi).
  5. Firmware: MQTT_HOST=hostname, MQTT_PORT=8883, TLS con WiFiClientSecure + root CA, username/password in secrets.h.
  6. Pagina web: wss://hostname:8883/mqtt (oppure ws://hostname:8000/mqtt) + username/password nelle opzioni di connessione di MQTT.js.
- Regola: Wokwi parla solo con broker su internet (pubblico o Cloud), mai con un broker locale.

### 6. Build e collegamento dei componenti via MQTT
- Build del firmware: script che esegue pio run e produce firmware.bin/elf nei path attesi da wokwi.toml; Wokwi (VS Code) carica il firmware e avvia la simulazione.
- Collegamento: ESP32/Wokwi → broker HiveMQ porta 1883 (o 8883 se Cloud); RicevAvionica → WebSocket dello stesso broker.
- Verifica intermedia: subscriber di test su drone/# sullo stesso broker per vedere i messaggi che passano.

### 7. Run finale (MVP online)
- Run: Wokwi (VS Code) + HiveMQ + pagina web.
- Verifica end-to-end: telemetria che scorre, slider dei chip bussola/BMP280 azionati a mano, invio di target e sicurezza dalla pagina, alert visibili.
- Se durante la demo la rete internet cade: vedi la sezione facoltativa per il fallback locale.

## Sezione facoltativa: flusso locale e offline (non MVP)

- **Quando serve:** demo o test senza internet, uso di ESP32 fisico, porting Docker finale.
- **Vincolo:** Wokwi gira sui server cloud e non può raggiungere broker locali (localhost/LAN) → in locale l'avionica è il sim-locale oppure l'ESP32 reale, non Wokwi.
- **Componenti locali:**
  - Mosquitto in Docker: listener 1883 TCP + 9001 WebSocket, config inline senza volume, porte pubblicate sull'host.
  - sim-locale: container Python (paho-mqtt) che emula il firmware: stesso protocollo topic e stessa logica di movimento.
  - RicevAvionica in locale: servita su localhost con MQTT.js vendored, connessa a ws://localhost:9001.
  - ESP32 reale in LAN: stesso firmware, MQTT_HOST = IP del PC, porta 1883.
- **Topologia locale:** sim-locale / ESP32 reale → mosquitto:1883; browser → ws://localhost:9001.
- **Porting Docker completo (post-MVP):** docker-compose con mosquitto + web (nginx + pagina statica) + sim-locale + build del firmware → riproducibile su altre macchine senza configurazione.

## Decisioni prese

- MVP = Wokwi + HiveMQ online (broker pubblico broker.hivemq.com come prima scelta; cluster HiveMQ Cloud come alternativa con credenziali). Flusso locale Docker facoltativo/post-MVP.
- MQTT.js vendored (non CDN), così la pagina web funziona anche offline.
- GPS-fake tenuto per ora: il firmware è scritto sull'interfaccia NMEA/UART, così il chip è sostituibile in seguito senza toccare il codice.
- Movimento del drone simulato a livello di telemetria nel firmware (profilo trapezoidale 0 → max → 0), non sui chip.