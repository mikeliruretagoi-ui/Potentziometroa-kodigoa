#include <ESP8266WiFi.h>
#include <PubSubClient.h>


// ======== THINGSBOARD KONFIGURAZIOA ========
#define TOKEN "yTEGa57vG6DVD4A3gNQI"   // <-- HEMEN zure Access Token-a
#define THINGSBOARD_SERVER "thingsboard.cloud"
#define THINGSBOARD_PORT 1883


// ======== WIFI DATUAK ========
const char* ssid = "OLP";
const char* password = "oteitzaLP";


// ======== OBJEKTUAK ========
WiFiClient espClient;
PubSubClient client(espClient);


int pinPotentziometroa = A0;
int balioGordina = 0;
int balioEskalatua = 0;


// =============================


void setup() {
  Serial.begin(115200);


  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }


  client.setServer(THINGSBOARD_SERVER, THINGSBOARD_PORT);
}


void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP8266_Client", TOKEN, NULL)) {
      Serial.println("ThingsBoard konektatuta");
    } else {
      delay(2000);
    }
  }
}


void loop() {


  if (!client.connected()) {
    reconnect();
  }


  client.loop();


  // 1️⃣ Irakurketa gordina (0–1023)
  balioGordina = analogRead(pinPotentziometroa);
balioEskalatua = map(balioGordina, 8, 752, 0, 100);   // 2️⃣ Eskala aldaketa (0–1023 → 0–100)
 balioEskalatua = constrain(balioEskalatua, 0, 100);   // 3️⃣ Segurtasun muga (0–100 barruan)


  // JSON payload-a
  String payload = "{";
  payload += "\"potentziometroa\":";
  payload += balioEskalatua;
  payload += "}";


  client.publish("v1/devices/me/telemetry", payload.c_str());


  Serial.println(payload);


  delay(500);
}
