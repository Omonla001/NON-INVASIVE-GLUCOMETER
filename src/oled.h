#ifndef OLED_H
#define OLED_H

void oled_init();
void oled_show_welcome();

void oled_clear_readings();
void oled_show_countdown(int secondsLeft);
void oled_show_screen(double glucose, double temperature, bool connected);
void oled_show_status(const char *msg);
// void oled_update(double glucose, double temperature);
// void oled_connection_status(bool connected);
// void oled_update_temperature(double value);
// void oled_update_glucose(double value);

#endif