#include "glucose.h"
#include <Arduino.h>
#include <Wire.h>
#include "MAX30105.h"

MAX30105 particleSensor;

// Placeholder for real sensor logic
void glucose_init() {
  Wire.begin();
  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("MAX30102 not found. Check wiring!");
    while (1); // Halt if missing
  }

  particleSensor.setup(); // Configure with default settings
  particleSensor.setPulseAmplitudeRed(0x0A);   // Red LED
  particleSensor.setPulseAmplitudeIR(0x0A); 
}

double glucose_read() {
  long irValue = particleSensor.getIR();   // Raw IR absorbance
  if (irValue < 5000) {
    Serial.println("Finger not detected!");
    return 0;   // No finger
  }

  // Map IR value into glucose-like scale (mg/dL, 30–600)
  double glucoseIndex = map(irValue, 5000, 100000, 30, 600);
  if (glucoseIndex < 30) glucoseIndex = 30;
  if (glucoseIndex > 600) glucoseIndex = 600;
  
  return glucoseIndex;
}
    