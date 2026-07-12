#ifndef CONFIG_H
#define CONFIG_H

// ===================== WIFI =====================
#define WIFI_SSID     "iPhone"
#define WIFI_PASSWORD "90199357233"
#define OTA_HOSTNAME  "smart-companion"
#define OTA_PASSWORD  "changeme123"     // set your own OTA password

// ===================== OLED =====================
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_SDA      D2
#define OLED_SCL      D1
#define OLED_ADDR     0x3C

// ===================== BATTERY =====================
#define BATTERY_PIN A0
// Adjust to your resistor divider ratio
#define BATTERY_VMIN 3.30f
#define BATTERY_VMAX 4.20f
#define BATTERY_DIVIDER_RATIO 4.20f  // Vout = (raw/1023)*RATIO

// ===================== WEATHER (OpenWeatherMap) =====================
#define WEATHER_API_KEY "940b4de08a01e106d7abe3f254f53720"
#define WEATHER_CITY    "Mysore"
#define WEATHER_COUNTRY "IN"
#define WEATHER_INTERVAL_MS 600000UL   // 10 minutes

// ===================== NEWS (NewsAPI.org) =====================
#define NEWS_API_KEY "YOUR_NEWSAPI_KEY"
#define NEWS_COUNTRY "in"
#define NEWS_INTERVAL_MS 900000UL      // 15 minutes

// ===================== SERVER =====================
#define HTTP_SERVER_PORT 80
// How long a phone-pushed event (notification/call/music) stays on screen
// before the dashboard resumes its normal page cycle
#define EVENT_DISPLAY_MS 8000UL

// ===================== PAGE CYCLE =====================
#define PAGE_INTERVAL_MS 5000UL

// ===================== NTP =====================
#define NTP_GMT_OFFSET_SEC 19800   // IST +5:30
#define NTP_SERVER_1 "pool.ntp.org"
#define NTP_SERVER_2 "time.nist.gov"

#endif
