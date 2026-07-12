/*****************************************************
 * SMART COMPANION DASHBOARD
 * NodeMCU ESP8266 + 0.96" SSD1306 OLED (128x64, I2C)
 *
 * Modules:
 *   config.h          - all credentials & tunables
 *   shared_state.*     - global data shared across modules
 *   network_module.*   - WiFi, OTA, HTTP fetch (weather/news),
 *                        HTTP server (phone push endpoints), NTP
 *   display_ui.*       - all OLED drawing: pages, animations, face
 *
 * Wiring:
 *   OLED SDA -> D2      OLED SCL -> D1
 *   Battery divider out -> A0
 *****************************************************/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "config.h"
#include "shared_state.h"
#include "network_module.h"
#include "display_ui.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

unsigned long lastWeatherFetch = 0;
unsigned long lastNewsFetch    = 0;
unsigned long lastPageChange   = 0;

void setup() {
  Serial.begin(115200);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("OLED init failed"));
    while (true) delay(1000);
  }

  initDisplay(display);
  playBootAnimation(display);

  connectWiFi();
  setupTime();
  setupOTA();
  setupHttpServer();

  fetchWeather();
  fetchNews();

  randomSeed(analogRead(BATTERY_PIN));

  lastWeatherFetch = millis();
  lastNewsFetch    = millis();
  lastPageChange   = millis();
}

// Advance to the next normal dashboard page (wraps around)
void advancePage() {
  currentPage = (DashboardPage)((currentPage + 1) % PAGE_COUNT);
}

void loop() {
  unsigned long now = millis();

  handleOTA();
  handleHttpServer();
  updateWiFiStats();
  updateClockData();
  updateBatteryReading();

  if (now - lastWeatherFetch >= WEATHER_INTERVAL_MS) {
    lastWeatherFetch = now;
    fetchWeather();
  }

  if (now - lastNewsFetch >= NEWS_INTERVAL_MS) {
    lastNewsFetch = now;
    fetchNews();
  }

  // If the phone recently pushed an event (notification/call/music/battery),
  // show that instead of the normal page cycle for EVENT_DISPLAY_MS.
  if (activeEvent != EVENT_NONE) {
    if (now - eventStartedAt > EVENT_DISPLAY_MS) {
      activeEvent = EVENT_NONE;
    } else {
      switch (activeEvent) {
        case EVENT_NOTIFICATION:   drawNotificationPage(display); break;
        case EVENT_CALL:           drawCallPage(display);         break;
        case EVENT_MUSIC:          drawMusicPage(display);        break;
        case EVENT_PHONE_BATTERY:  drawBatteryPage(display);      break;
        default: break;
      }
      delay(30);
      return;
    }
  }

  // Normal page cycle
  if (now - lastPageChange >= PAGE_INTERVAL_MS) {
    lastPageChange = now;
    advancePage();
  }

  switch (currentPage) {
    case PAGE_WEATHER:      drawWeatherPage(display);     break;
    case PAGE_CLOCK:        drawClockPage(display);       break;
    case PAGE_BATTERY:      drawBatteryPage(display);      break;
    case PAGE_WIFI:         drawWifiPage(display);         break;
    case PAGE_NEWS:         drawNewsPage(display);         break;
    case PAGE_MUSIC:        drawMusicPage(display);        break;
    case PAGE_NOTIFICATION: drawSmartFace(display);        break; // idle slot shows face
    case PAGE_ANIMATION:    drawAnimationPage(display);    break;
    default: break;
  }

  delay(30);
}
