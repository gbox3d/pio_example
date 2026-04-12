#include <Arduino.h>
#include <DHT.h>

namespace {
#if defined(TENSTARC3)
constexpr uint8_t DHT_PIN = 3;
#else
constexpr uint8_t DHT_PIN = 18;
#endif

#if defined(SENSOR_DHT22)
constexpr uint8_t DHT_TYPE = DHT22;
constexpr const char* DHT_NAME = "DHT22";
#else
constexpr uint8_t DHT_TYPE = DHT11;
constexpr const char* DHT_NAME = "DHT11";
#endif

constexpr unsigned long READ_INTERVAL_MS = 2000;

DHT dht(DHT_PIN, DHT_TYPE);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  dht.begin();

  Serial.println();
  Serial.print(DHT_NAME);
  Serial.println(" serial monitor start");
  Serial.print("pin: ");
  Serial.println(DHT_PIN);
}

void loop() {
  const float humidity = dht.readHumidity();
  const float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.print(DHT_NAME);
    Serial.println(" read failed");
  } else {
    Serial.print("temp: ");
    Serial.print(temperature, 1);
    Serial.print(" C, hum: ");
    Serial.print(humidity, 1);
    Serial.println(" %");
  }

  delay(READ_INTERVAL_MS);
}
