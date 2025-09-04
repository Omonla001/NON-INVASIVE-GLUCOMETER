// #include "blynk_config.h"
#include "button.h"
#include "oled.h"
#include <Arduino.h>
// #include <BlynkEdgent.h>
// #include <BlynkState.h>

// #define BTN1 32
// #define BTN2 33

bool start_reading = false;
unsigned long btn1PressTime = 0;
bool btn1Held = false;

void my_button_init() {
  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
}

void button_update() {
  
  // ----- BTN1 (Reset WiFi / Config mode) -----
    if (digitalRead(BTN1) == LOW) {
        if (btn1PressTime == 0) {
            btn1PressTime = millis();   // record press start
            btn1Held = false;
        } else if (!btn1Held && (millis() - btn1PressTime >= 5000)) {
            // Held ≥ 5s → trigger wrapper to reset WiFi / enter config
            enterConfigModeWrapper();
            btn1Held = true;
        }
    } else {
        if (btn1PressTime > 0 && !btn1Held) {
            // Released before 5s → clear readings
            oled_clear_readings();
            oled_show_screen(0.0, 0.0, false);
        }
        btn1PressTime = 0;
        btn1Held = false;
    }

    // ----- BTN2 (Trigger one-shot reading) -----
    if (digitalRead(BTN2) == LOW) {
        delay(50); // simple debounce
        if (digitalRead(BTN2) == LOW) {
            // Trigger reading in main loop via flag
            startOneShotReading();
        }
    }
  }
  
  
  
  
  
  
  
  
  
  
  
  
  
  
//   // ----- BTN1 -----
//   if (digitalRead(BTN1) == LOW) {
//     if (btn1PressTime == 0) {
//       btn1PressTime = millis();   // record press start
//       btn1Held = false;
//     } else {
//       if (!btn1Held && (millis() - btn1PressTime >= 5000)) {
//         // Held ≥ 5s → reset WiFi
//         BlynkState::set(State::MODE_WAIT_CONFIG);
//         btn1Held = true;
//       }
//     }
//   } else {
//     if (btn1PressTime > 0 && !btn1Held) {
//       // Released before 5s → clear readings
//       oled_clear_readings();
//     }
//     btn1PressTime = 0;
//     btn1Held = false;
//   }

//   // ----- BTN2 -----
//   if (digitalRead(BTN2) == LOW) {
//     delay(50); // debounce
//     if (digitalRead(BTN2) == LOW) {
//       start_reading = true;   // trigger one-shot reading
//     }
//   }
// }