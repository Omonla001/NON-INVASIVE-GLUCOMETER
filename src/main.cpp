#define BLYNK_TEMPLATE_ID   "TMPL2UioUky5d"
#define BLYNK_TEMPLATE_NAME "NON INVASIVE GLUCOMETER"
#define BLYNK_FIRMWARE_VERSION "0.1.0"

#define USE_ESP32_DEV_MODULE
#define BLYNK_PRINT Serial
// #define BLYNK_DEBUG

#include "blynk_config.h"
#include <Arduino.h>
#include "BlynkEdgent.h"
#include "oled.h"
#include "glucose.h"
#include "temperature.h"
#include "button.h"


// Blynk virtual pins mapping
#define VPIN_GLUCOSE   V0
#define VPIN_TEMP      V1
#define VPIN_STATUS    V3

extern bool start_reading; // from button.h

unsigned long readingStart = 0;
bool readingInProgress = false;
// const unsigned long updateInterval = 2000;  // send data every 2 sec


// Buffers
const int MAX_SAMPLES = 50;
double glucoseBuffer[MAX_SAMPLES];
double tempBuffer[MAX_SAMPLES];
int sampleCount = 0;

// --- Wrapper functions for button.cpp ---
void enterConfigModeWrapper() {
    BlynkState::set(State::MODE_WAIT_CONFIG);
}

void startOneShotReading() {
    start_reading = true;  // optional, if needed
}
// ----------------------------------------


void setup() {
  Serial.begin(115200);
  delay(100);

  // Start Blynk
  BlynkEdgent.begin();

  // Init modules
  glucose_init();
  temperature_init();
  oled_init();
  my_button_init();
  
  oled_show_welcome();
  delay(2000); // show spl
  oled_clear_readings();
}

void loop() {
  BlynkEdgent.run();
  
  // Update connection status on OLED
  if (WiFi.isConnected() || Blynk.connected()) {
    oled_connection_status(true);
  } else {
    oled_connection_status(false);
  }
  button_update();
  
  if (start_reading && !readingInProgress) {
    oled_show_status("Reading...");   // show message first
    readingStart = millis();
    readingInProgress = true;
    start_reading = false;  
    sampleCount = 0; // reset sample count
  }   

   if (readingInProgress) { 
    unsigned long elapsed = millis() - readingStart;
    
    if (elapsed < 5000){
      int secondsLeft = 5 - (elapsed / 1000);
      oled_show_countdown(secondsLeft);
      
      double glucose = glucose_read();
      if (glucose == 0) {
        oled_show_status("Finger not detected!");
        readingInProgress = false;
        delay(2000);
        oled_clear_readings();
        return; // still waiting
      }


      double temp = temperature_read();

      if (sampleCount < MAX_SAMPLES) {
        glucoseBuffer[sampleCount] = glucose;
        tempBuffer[sampleCount] = temp;
        sampleCount++;
      }
    } else {
      // Cycle ended → process results
      if (sampleCount == 0) {
        oled_show_status("Finger not detected!");
      }else {
        // Compute Average
        double glucoseSum = 0, tempSum = 0;
        for (int i = 0; i < sampleCount; i++) {
          glucoseSum += glucoseBuffer[i];
          tempSum += tempBuffer[i];
        }


        double glucoseAvg = glucoseSum / sampleCount;
        double tempAvg = tempSum / sampleCount;
        oled_show_status("Reading done!");
        delay(500);
        oled_update(glucoseAvg, tempAvg);
        delay(2000);
        
        // Send to Blynk    
        Blynk.virtualWrite(VPIN_GLUCOSE, glucoseAvg);
        Blynk.virtualWrite(VPIN_TEMP,  tempAvg);
        Blynk.virtualWrite(VPIN_STATUS, 1); // connected status
        Serial.printf("Glucose: %.2f mg/dL, Temp: %.2f C\n", glucoseAvg, tempAvg, sampleCount);
      }

      readingInProgress = false;
      start_reading = false;
    }
    delay(100);
 }
}
