const BROKER_URL = 'wss://broker.hivemq.com:8884/mqtt';
const PREFIX = 'jonhiba_drone';
const TOPIC_TELEMETRY = PREFIX + '/Telemetry';
const TOPIC_GEOFENCE = PREFIX + '/Geofence';
const TOPIC_HELLO_WEB = PREFIX + '/HelloWeb';

const statusOutput = document.querySelector('#status-section output');
const accelOutput = document.getElementById('accel-output');
const geofenceStatus = document.getElementById('geofence-status');

const client = mqtt.connect(BROKER_URL, {
  clientId: 'ricevavionica-web-' + Math.random().toString(16).slice(2, 8),
  keepalive: 30,
  reconnectPeriod: 2000,
});

function setStatus(t) { statusOutput.textContent = t; }

client.on('connect', () => {
  setStatus('connesso');
  client.subscribe(PREFIX + '/#', { qos: 1 }, (err) => {
    if (err) setStatus('errore subscribe');
  });
  client.publish(TOPIC_HELLO_WEB, JSON.stringify({ msg: 'Hello from web!' }), { qos: 1 });
});
client.on('reconnect', () => setStatus('riconnessione...'));
client.on('offline', () => setStatus('offline'));
client.on('close', () => setStatus('disconnesso'));
client.on('error', (err) => { setStatus('errore'); console.error(err); });

client.on('message', (topic, payload) => {
  const text = payload.toString();
  console.log(topic, text);

  if (topic === TOPIC_TELEMETRY) {
    let t;
    try { t = JSON.parse(text); } catch (e) { return; }
    accelOutput.textContent = t.accelx + ', ' + t.accely + ', ' + t.accelz;
    geofenceStatus.textContent = t.geofenceAlert ? 'FUORI DAL FENCE' : 'dentro il fence';
  }
});

document.getElementById('geofence-send-button').addEventListener('click', () => {
  const lat = parseFloat(document.getElementById('geofence-lat-input').value);
  const lon = parseFloat(document.getElementById('geofence-lon-input').value);
  const radiusM = parseFloat(document.getElementById('geofence-radius-input').value);

  if (Number.isNaN(lat) || Number.isNaN(lon) || Number.isNaN(radiusM)) {
    geofenceStatus.textContent = 'valori non validi';
    return;
  }

  client.publish(TOPIC_GEOFENCE, JSON.stringify({ lat, lon, radiusM }),
    { qos: 1, retained: true },
    (err) => { geofenceStatus.textContent = err ? 'invio fallito' : 'fence inviato'; });
  
});