
#include <ESP8266WiFi.h>
#include <DHT.h>
#include <KiwisIoT.h>

// WiFi credentials
const char* ssid = "wifiname";
const char* password = "wifipassword";

// KiwisIoT topic
const char* topic = "dash_ID";

// KiwisIoT object
KiwisIoT kiwisiot(ssid, password, topic);

// DHT11 configuration
#define DHTPIN D4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// Output pins
#define BUZZER D7
#define RED_LED D5
#define GREEN_LED D6

// Temperature anomaly threshold
#define HIGH_TEMP_LIMIT 35.0
#define LOW_TEMP_LIMIT 10.0

// Previous reading
float previousTemp = NAN;

// Change detection threshold
const float TEMP_CHANGE_LIMIT = 5.0;

unsigned long previousMillis = 0;
const unsigned long interval = 3000;

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  dht.begin();

  kiwisiot.begin();

  Serial.println();
  Serial.println("AI Temperature Anomaly Detection");
  Serial.println("System Starting...");
}

void loop() {

  kiwisiot.run();

  if (millis() - previousMillis >= interval) {
    previousMillis = millis();

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Check sensor reading
    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("DHT11 Sensor Error!");
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(RED_LED, HIGH);
      digitalWrite(BUZZER, LOW);
      return;
    }

    // Detect temperature anomaly
    bool anomaly = false;
    String status = "NORMAL";

    if (temperature > HIGH_TEMP_LIMIT ||
        temperature < LOW_TEMP_LIMIT) {
      anomaly = true;
      status = "TEMPERATURE LIMIT EXCEEDED";
    }

    // Detect sudden temperature changes
    if (!isnan(previousTemp)) {
      if (abs(temperature - previousTemp) >=
          TEMP_CHANGE_LIMIT) {
        anomaly = true;
        status = "SUDDEN TEMPERATURE CHANGE";
      }
    }

    previousTemp = temperature;

    // Control alert outputs
    if (anomaly) {
      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(BUZZER, HIGH);
    } else {
      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(BUZZER, LOW);
    }

    // Serial Monitor output
    Serial.println("---------------------------");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.print("Status: ");
    Serial.println(status);

    // Send readings to KiwisIoT
    kiwisiot.send("0", temperature);
    kiwisiot.send("1", humidity);
    kiwisiot.send("2", anomaly ? 1 : 0);
  }
}
