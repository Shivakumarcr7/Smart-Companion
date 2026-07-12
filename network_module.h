#ifndef NETWORK_MODULE_H
#define NETWORK_MODULE_H

#include <Arduino.h>

void connectWiFi();
void ensureWiFiConnected();
void updateWiFiStats();

void setupOTA();
void handleOTA();

void fetchWeather();
void fetchNews();

void setupHttpServer();
void handleHttpServer();

void setupTime();
void updateClockData();

#endif
