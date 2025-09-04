#pragma once

#include <Arduino.h>

// Pin definitions
#define BTN1 32
#define BTN2 33

// Button states
extern bool start_reading;
extern unsigned long btn1PressTime;
extern bool btn1Held;

// Wrapper function declarations (defined in main.cpp)
extern void enterConfigModeWrapper();
extern void startOneShotReading();

// Functions implemented in button.cpp
void my_button_init();
void button_update();





// #ifndef BUTTON_H
// #define BUTTON_H

// void my_button_init();
// void button_update();

// extern bool start_reading;

// #endif
