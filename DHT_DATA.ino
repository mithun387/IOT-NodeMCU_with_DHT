#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include "DHT.h"

const char* ssid = "mithan";    
const char* password = "87654321"; 
const char* writeAPIKey = "D2SCZ7FUWKD15P37";

#define DHTPIN D4        // D4 = GPIO2
#define DHTTYPE DHT11   // use DHT11 if needed
DHT dht(DHTPIN, DHTTYPE);

WiFiClient client;

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nWi-Fi Connected");
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("DHT read error");
    delay(2000);
    return;
  }
  Serial.printf("Temp: %.2f °C | Hum: %.1f %%\n", t, h);

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String("http://api.thingspeak.com/update?api_key=") + writeAPIKey +
                 "&field1=" + String(t) + "&field2=" + String(h);
    http.begin(client, url);
    int code = http.GET();
    Serial.printf("ThingSpeak Response: %d\n", code);
    http.end();
  }
  delay(20000); // ≥15s between uploads
}
