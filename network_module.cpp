#include "network_module.h"
#include "shared_state.h"
#include "config.h"

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <ArduinoJson.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <ArduinoOTA.h>
#include <time.h>

static ESP8266WebServer server(HTTP_SERVER_PORT);

// =====================================================
// WIFI
// =====================================================
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(300);
  }

  wifiInfo.connected = (WiFi.status() == WL_CONNECTED);
  wifiInfo.ip = wifiInfo.connected ? WiFi.localIP().toString() : "0.0.0.0";
}

void ensureWiFiConnected() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
}

void updateWiFiStats() {
  ensureWiFiConnected();
  wifiInfo.rssi = WiFi.RSSI();
  wifiInfo.connected = (WiFi.status() == WL_CONNECTED);
  wifiInfo.ip = wifiInfo.connected ? WiFi.localIP().toString() : "0.0.0.0";

  if (wifiInfo.rssi > -55) wifiInfo.quality = "Excellent";
  else if (wifiInfo.rssi > -67) wifiInfo.quality = "Good";
  else if (wifiInfo.rssi > -75) wifiInfo.quality = "Fair";
  else wifiInfo.quality = "Weak";
}

// =====================================================
// OTA
// =====================================================
void setupOTA() {
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.begin();
}

void handleOTA() {
  ArduinoOTA.handle();
}

// =====================================================
// NTP / CLOCK
// =====================================================
void setupTime() {
  configTime(NTP_GMT_OFFSET_SEC, 0, NTP_SERVER_1, NTP_SERVER_2);
}

void updateClockData() {
  time_t now = time(nullptr);
  if (now < 100000) return;   // not synced yet

  struct tm *t = localtime(&now);
  clockData.hour   = t->tm_hour;
  clockData.minute = t->tm_min;
  clockData.second = t->tm_sec;
  clockData.day    = t->tm_mday;
  clockData.month  = t->tm_mon + 1;
  clockData.year   = t->tm_year + 1900;

  const char *days[]   = {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
  const char *months[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
  clockData.dayName   = days[t->tm_wday];
  clockData.monthName = months[t->tm_mon];
  clockData.isDay = (clockData.hour >= 6 && clockData.hour < 18);
}

// =====================================================
// WEATHER
// =====================================================
static String formatEpochTime(long epoch) {
  time_t e = (time_t)epoch;
  struct tm *t = localtime(&e);
  char buf[8];
  sprintf(buf, "%02d:%02d", t->tm_hour, t->tm_min);
  return String(buf);
}

void fetchWeather() {
  ensureWiFiConnected();
  if (!wifiInfo.connected) return;

  BearSSL::WiFiClientSecure client;
  client.setInsecure();
  HTTPClient https;

  String url = "https://api.openweathermap.org/data/2.5/weather?q=" +
               String(WEATHER_CITY) + "," + String(WEATHER_COUNTRY) +
               "&appid=" + String(WEATHER_API_KEY) + "&units=metric";

  if (!https.begin(client, url)) return;
  int code = https.GET();

  if (code == HTTP_CODE_OK) {
    String payload = https.getString();
    JsonDocument doc;   // ArduinoJson v7 auto-sizing document
    DeserializationError err = deserializeJson(doc, payload);

    if (!err) {
      weather.temperature = doc["main"]["temp"].as<float>();
      weather.feelsLike    = doc["main"]["feels_like"].as<float>();
      weather.humidity     = doc["main"]["humidity"].as<int>();
      weather.pressure     = doc["main"]["pressure"].as<float>();
      weather.windSpeed    = doc["wind"]["speed"].as<float>();
      weather.condition    = doc["weather"][0]["main"].as<String>();
      weather.description  = doc["weather"][0]["description"].as<String>();
      weather.sunrise       = formatEpochTime(doc["sys"]["sunrise"].as<long>());
      weather.sunset        = formatEpochTime(doc["sys"]["sunset"].as<long>());
      weather.valid = true;
    }
  }
  https.end();
}

// =====================================================
// NEWS
// =====================================================
void fetchNews() {
  ensureWiFiConnected();
  if (!wifiInfo.connected) return;

  BearSSL::WiFiClientSecure client;
  client.setInsecure();
  HTTPClient https;

  String url = "https://newsapi.org/v2/top-headlines?country=" +
               String(NEWS_COUNTRY) + "&pageSize=1&apiKey=" + String(NEWS_API_KEY);

  if (!https.begin(client, url)) return;
  int code = https.GET();

  if (code == HTTP_CODE_OK) {
    String payload = https.getString();
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, payload);

    if (!err) {
      const char* title = doc["articles"][0]["title"];
      if (title) {
        news.headline = String(title);
        news.valid = true;
        news.lastUpdate = millis();
      }
    }
  }
  https.end();
}

// =====================================================
// HTTP SERVER  (receives JSON pushed from the phone app)
// =====================================================
static void sendOk() {
  server.send(200, "application/json", "{\"status\":\"ok\"}");
}

static void sendBadRequest() {
  server.send(400, "application/json", "{\"status\":\"error\"}");
}

static void handleNotify() {
  if (server.method() != HTTP_POST) { sendBadRequest(); return; }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) { sendBadRequest(); return; }

  notification.title  = doc["title"].as<String>();
  notification.sender = doc["sender"].as<String>();
  notification.text   = doc["text"].as<String>();
  notification.receivedAt = millis();

  activeEvent = EVENT_NOTIFICATION;
  eventStartedAt = millis();
  sendOk();
}

static void handleMusic() {
  if (server.method() != HTTP_POST) { sendBadRequest(); return; }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) { sendBadRequest(); return; }

  music.song    = doc["song"].as<String>();
  music.artist  = doc["artist"].as<String>();
  music.playing = doc["playing"].as<bool>();
  music.level   = doc["level"].as<int>();
  music.receivedAt = millis();

  activeEvent = EVENT_MUSIC;
  eventStartedAt = millis();
  sendOk();
}

static void handleBattery() {
  if (server.method() != HTTP_POST) { sendBadRequest(); return; }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) { sendBadRequest(); return; }

  phoneBattery.battery = doc["battery"].as<int>();
  phoneBattery.receivedAt = millis();

  activeEvent = EVENT_PHONE_BATTERY;
  eventStartedAt = millis();
  sendOk();
}

static void handleCall() {
  if (server.method() != HTTP_POST) { sendBadRequest(); return; }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) { sendBadRequest(); return; }

  callInfo.name = doc["name"].as<String>();
  callInfo.receivedAt = millis();

  activeEvent = EVENT_CALL;
  eventStartedAt = millis();
  sendOk();
}

static void handleMessage() {
  // Alias of /notify for plain text messages
  handleNotify();
}

static void handleNews() {
  if (server.method() != HTTP_POST) { sendBadRequest(); return; }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) { sendBadRequest(); return; }

  news.headline = doc["headline"].as<String>();
  news.valid = true;
  news.lastUpdate = millis();
  sendOk();
}

void setupHttpServer() {
  server.on("/notify",  handleNotify);
  server.on("/music",   handleMusic);
  server.on("/battery", handleBattery);
  server.on("/call",    handleCall);
  server.on("/message", handleMessage);
  server.on("/news",    handleNews);

  server.begin();

  // mDNS so the phone can reach the board at http://smart-companion.local
  if (MDNS.begin(OTA_HOSTNAME)) {
    MDNS.addService("http", "tcp", HTTP_SERVER_PORT);
  }
}

void handleHttpServer() {
  server.handleClient();
  MDNS.update();
}
