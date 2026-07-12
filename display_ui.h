#ifndef DISPLAY_UI_H
#define DISPLAY_UI_H

#include <Adafruit_SSD1306.h>

void initDisplay(Adafruit_SSD1306 &disp);
void playBootAnimation(Adafruit_SSD1306 &disp);

void drawWeatherPage(Adafruit_SSD1306 &disp);
void drawClockPage(Adafruit_SSD1306 &disp);
void drawBatteryPage(Adafruit_SSD1306 &disp);
void drawWifiPage(Adafruit_SSD1306 &disp);
void drawNewsPage(Adafruit_SSD1306 &disp);
void drawMusicPage(Adafruit_SSD1306 &disp);
void drawNotificationPage(Adafruit_SSD1306 &disp);
void drawCallPage(Adafruit_SSD1306 &disp);
void drawAnimationPage(Adafruit_SSD1306 &disp);
void drawSmartFace(Adafruit_SSD1306 &disp);

void updateBatteryReading();

#endif
