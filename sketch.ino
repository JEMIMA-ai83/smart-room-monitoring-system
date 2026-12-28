
#include "DHT.h"

// Pin configuration
#define DHTPIN 2
#define DHTTYPE DHT22

#define LED_PIN 8
#define BUZZER_PIN 9

// Create DHT sensor object
DHT dht(DHTPIN, DHTTYPE);

// Temperature alert threshold
float temperatureLimit = 30.0;

void setup() {

  Serial.begin(9600);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();

  Serial.println("Smart Room Monitoring System");
  Serial.println("-----------------------------");
}

void loop() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Check sensor readings
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Sensor reading failed!");
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
    delay(2000);
    return;
  }

  // Display sensor values
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // Temperature alert
  if (temperature > temperatureLimit) {

    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000);

    Serial.println("WARNING: High Temperature!");

  } else {

    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);

    Serial.println("Room Temperature Normal");

  }

  Serial.println("-----------------------------");

  delay(2000);
}
