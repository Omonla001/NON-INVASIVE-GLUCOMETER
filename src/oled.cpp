#include "oled.h"
#include <U8g2lib.h>

// Example: I2C OLED 128x64
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

void oled_init() {
  u8g2.begin();
}

void oled_show_welcome() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(10, 30, "Glucose Monitor");
  u8g2.drawStr(10, 50, "Initializing...");
  u8g2.sendBuffer();
}

void oled_show_screen(double glucose, double temperature, bool connected) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);

  // Title
  u8g2.drawStr(0, 10, "Glucose Monitor");

  // Glucose
  char buf[32];
  if (connected) {
    sprintf(buf, "Glucose: %.2f mg/dL", glucose);
  } else {
    sprintf(buf, "Glucose: ----");
  }
  u8g2.drawStr(0, 25, buf);

  // Temperature
  if (connected) {
    sprintf(buf, "Temp: %.2f C", temperature);
  } else {
    sprintf(buf, "Temp: ----");
  }
  u8g2.drawStr(0, 40, buf);

  // Status
  if (connected) {
    u8g2.drawStr(0, 55, "Device Connected");
  } else {
    u8g2.drawStr(0, 55, "Connect your device");
  }

  u8g2.sendBuffer();
}

void oled_clear_readings() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(0, 20, "Glucose: ----");
  u8g2.drawStr(0, 40, "Temp: ----");
  u8g2.sendBuffer();
}


void oled_show_countdown(int secondsLeft) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);

  char buf[16];
  sprintf(buf, "Measuring: %d", secondsLeft);
  u8g2.drawStr(0, 20, buf);

  // Simple progress bar (full = 5s, empty = 0s)
  int barWidth = map(secondsLeft, 0, 5, 0, 100);
  u8g2.drawFrame(0, 40, 100, 10);
  u8g2.drawBox(0, 40, barWidth, 10);

  u8g2.sendBuffer();
}

void oled_show_status(const char *msg) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(0, 20, msg);
  u8g2.drawStr(0, 40, "Please wait...");
  u8g2.sendBuffer();
}


// void oled_update(double glucose, double temperature) {
//   u8g2.clearBuffer();
//   u8g2.setFont(u8g2_font_6x10_tr);

//   char buf[32];
//   sprintf(buf, "Glucose: %.2f mg/dL", glucose);
//   u8g2.drawStr(0, 20, buf);
  
//   sprintf(buf, "Temp: %.2f C", temperature);
//   u8g2.drawStr(0, 40, buf);

//   u8g2.sendBuffer();
// }

// void oled_connection_status(bool connected) {
//   u8g2.clearBuffer();
//   u8g2.setFont(u8g2_font_6x10_tr);
//   if (connected) {
//     u8g2.drawStr(10, 30, "Device");
//     u8g2.drawStr(10, 50, "Connected");
//   } else {
//     u8g2.drawStr(10, 30, "Please Connect");
//     u8g2.drawStr(10, 50, "Your Device");
//   }
//   u8g2.sendBuffer();
// }