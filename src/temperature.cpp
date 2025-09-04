#include "temperature.h"
#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define DS18B20_PIN 4 

// Setup OneWire + Dallas
OneWire oneWire(DS18B20_PIN);
DallasTemperature sensors(&oneWire);

// Placeholder for real DS18B20 or thermistor logic
void temperature_init() {
  sensors.begin();
}

double temperature_read() {
  sensors.requestTemperatures();       // Trigger reading
  double tempC = sensors.getTempCByIndex(0);  // Get first sensor
  if (tempC == DEVICE_DISCONNECTED_C) {
    Serial.println("DS18B20 not found!");
    return -127.0; // Error value
  }
  return tempC;
}
