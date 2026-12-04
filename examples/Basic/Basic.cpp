#include <Arduino.h>
#include "HDC2080.h"

#define ADDR 0x40
#define SCL_PIN 7
#define SDA_PIN 6


HDC2080 sensor(ADDR);
float temperature = 0;
float humidity = 0;

void setup() {
  Serial.begin(115200);
  delay(100);
  sensor.begin(SDA_PIN, SCL_PIN);
  if (sensor.setRate(ONE_HZ)) {
    Serial.println("setRate ok");
  }
  delay(20);
  if (sensor.setMeasurementMode(TEMP_AND_HUMIDITY)) {
    Serial.println("setMeasurementMode ok");
  }
  delay(20);
  if (sensor.triggerMeasurement(ON)) {
    Serial.println("triggerMeasurement ok");
  }
}

void loop() {
  temperature = sensor.readTemp();
  Serial.print("Temperature : ");
  Serial.print(temperature,8);
  Serial.println(" °C");
  
  delay(20);

  humidity = sensor.readHumidity();
  Serial.print("Humidity : ");
  Serial.print(temperature,2);
  Serial.println(" %");


  delay(2000);
}
