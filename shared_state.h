#ifndef SHARED_STATE_H
#define SHARED_STATE_H

#include <Arduino.h>

// ---------------- Dashboard pages ----------------
enum DashboardPage {
  PAGE_WEATHER,
  PAGE_CLOCK,
  PAGE_BATTERY,
  PAGE_WIFI,
  PAGE_NEWS,
  PAGE_MUSIC,
  PAGE_NOTIFICATION,
  PAGE_ANIMATION,
  PAGE_COUNT            // keep last - used for wraparound
};

// ---------------- Event overlay (phone-pushed) ----------------
// When true, the loop shows the event page instead of the normal cycle
enum EventType {
  EVENT_NONE,
  EVENT_NOTIFICATION,
  EVENT_CALL,
  EVENT_MUSIC,
  EVENT_PHONE_BATTERY
};

struct WeatherData {
  float temperature   = 0;
  float feelsLike     = 0;
  int   humidity      = 0;
  float pressure      = 0;
  float windSpeed     = 0;
  String condition    = "";
  String description   = "";
  String sunrise       = "";
  String sunset        = "";
  bool  valid          = false;
};

struct ClockData {
  int hour = 0, minute = 0, second = 0;
  int day = 0, month = 0, year = 0;
  String dayName = "";
  String monthName = "";
  bool isDay = true;
};

struct BatteryData {
  float voltage = 0;
  int   percent = 0;
  bool  low     = false;
};

struct WifiData {
  int rssi = 0;
  String quality = "";
  String ip = "";
  bool connected = false;
};

struct NewsData {
  String headline = "";
  unsigned long lastUpdate = 0;
  bool valid = false;
};

struct MusicData {
  String song = "";
  String artist = "";
  bool playing = false;
  int level = 0;               // volume / vu level 0-100
  unsigned long receivedAt = 0;
};

struct NotificationData {
  String title = "";
  String sender = "";
  String text = "";
  unsigned long receivedAt = 0;
};

struct CallData {
  String name = "";
  unsigned long receivedAt = 0;
};

struct PhoneBatteryData {
  int battery = -1;
  unsigned long receivedAt = 0;
};

// ---------------- Smart face mood ----------------
enum FaceMood {
  FACE_HAPPY,
  FACE_SAD,
  FACE_SLEEPING,
  FACE_THINKING,
  FACE_EXCITED
};

// ---------------- Global instances (defined in shared_state.cpp) ----------------
extern WeatherData weather;
extern ClockData clockData;
extern BatteryData battery;
extern WifiData wifiInfo;
extern NewsData news;
extern MusicData music;
extern NotificationData notification;
extern CallData callInfo;
extern PhoneBatteryData phoneBattery;

extern DashboardPage currentPage;
extern EventType activeEvent;
extern unsigned long eventStartedAt;

FaceMood computeFaceMood();

#endif
