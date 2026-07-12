#include "shared_state.h"

WeatherData weather;
ClockData clockData;
BatteryData battery;
WifiData wifiInfo;
NewsData news;
MusicData music;
NotificationData notification;
CallData callInfo;
PhoneBatteryData phoneBattery;

DashboardPage currentPage = PAGE_WEATHER;
EventType activeEvent = EVENT_NONE;
unsigned long eventStartedAt = 0;

// Simple mood engine - reacts to the current system state.
// Priority: low battery > weak wifi > active music > rain/bad weather > default happy
FaceMood computeFaceMood() {
  if (battery.low) return FACE_SAD;
  if (wifiInfo.rssi < -80) return FACE_THINKING;
  if (music.playing) return FACE_EXCITED;
  if (weather.condition == "Rain") return FACE_SLEEPING;
  return FACE_HAPPY;
}
