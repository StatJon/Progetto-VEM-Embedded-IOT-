#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

const char *HOST = "broker.hivemq.com";
const IPAddress HOST_IP(3, 75, 53, 208);  // IP rilevato dal tuo PC con Test-NetConnection
const uint16_t PORT = 1883;

WiFiClient testClient;
PubSubClient mqtt(testClient);

// Apre e chiude una connessione TCP semplice, senza MQTT
void testTcp(const char *label, bool ok, WiFiClient &client)
{
  Serial.print(label);
  Serial.println(ok ? "OK" : "FALLITO");
  client.stop();
}

void setup()
{
  Serial.begin(115200);

  WiFi.begin("Wokwi-GUEST", "", 6);
  Serial.print("Connessione WiFi");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  WiFiClient byName;
  testTcp("TCP con nome: ", byName.connect(HOST, PORT), byName);

  WiFiClient byIp;
  testTcp("TCP con IP:   ", byIp.connect(HOST_IP, PORT), byIp);

  mqtt.setServer(HOST, PORT);
}

void loop()
{
  if (!mqtt.connected())
  {
    String id = "wokwi-test-" + String(esp_random(), HEX);
    if (mqtt.connect(id.c_str()))
    {
      Serial.println("MQTT: CONNESSO");
    }
    else
    {
      Serial.print("MQTT: fallito, rc=");
      Serial.println(mqtt.state());
      delay(5000);
    }
  }
  mqtt.loop();
}