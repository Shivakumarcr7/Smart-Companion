#include "display_ui.h"
#include "shared_state.h"
#include "config.h"
#include <math.h>

// =====================================================
// INIT / BOOT
// =====================================================
void initDisplay(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();
  disp.setTextColor(WHITE);
}

void playBootAnimation(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();
  disp.setTextSize(2);
  disp.setCursor(6, 5);
  disp.println("SMART");
  disp.setCursor(6, 24);
  disp.println("COMPANION");

  disp.drawRoundRect(10, 48, 108, 10, 3, WHITE);

  // Progress bar fill = "loading" feel
  for (int i = 0; i <= 100; i += 5) {
    int w = map(i, 0, 100, 0, 102);
    disp.fillRoundRect(13, 50, w, 6, 2, WHITE);
    disp.display();
    delay(25);
  }

  delay(300);

  // Simple fade-out via inverted flashes
  for (int i = 0; i < 2; i++) {
    disp.invertDisplay(true);
    delay(80);
    disp.invertDisplay(false);
    delay(80);
  }
}

// =====================================================
// ICON HELPERS (shared across pages/animations)
// =====================================================
static void iconSun(Adafruit_SSD1306 &d, int x, int y) {
  d.drawCircle(x, y, 7, WHITE);
  for (int i = 0; i < 360; i += 45) {
    float a = i * PI / 180.0;
    d.drawLine(x + cos(a) * 9, y + sin(a) * 9, x + cos(a) * 13, y + sin(a) * 13, WHITE);
  }
}

static void iconMoon(Adafruit_SSD1306 &d, int x, int y) {
  d.drawCircle(x, y, 7, WHITE);
  d.fillCircle(x + 3, y - 2, 6, BLACK);
}

static void iconCloud(Adafruit_SSD1306 &d, int x, int y) {
  d.fillCircle(x, y, 5, WHITE);
  d.fillCircle(x + 7, y - 3, 7, WHITE);
  d.fillCircle(x + 16, y, 5, WHITE);
  d.fillRect(x, y, 16, 5, WHITE);
}

static void iconRain(Adafruit_SSD1306 &d, int x, int y) {
  iconCloud(d, x, y);
  for (int i = 0; i < 4; i++) {
    d.drawLine(x + i * 5, y + 9, x + i * 5, y + 14, WHITE);
  }
}

// =====================================================
// WEATHER PAGE
// =====================================================
void drawWeatherPage(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();
  disp.setTextSize(1);

  if (weather.condition == "Clear") {
    clockData.isDay ? iconSun(disp, 14, 12) : iconMoon(disp, 14, 12);
  } else if (weather.condition == "Clouds") {
    iconCloud(disp, 4, 8);
  } else if (weather.condition == "Rain") {
    iconRain(disp, 4, 8);
  } else {
    iconCloud(disp, 4, 8);
  }

  disp.setCursor(36, 0);
  disp.println(WEATHER_CITY);

  disp.setCursor(36, 12);
  disp.print("Temp ");
  disp.print(weather.temperature, 1);
  disp.write(247);
  disp.println("C");

  disp.setCursor(36, 23);
  disp.print("Feel ");
  disp.print(weather.feelsLike, 1);
  disp.write(247);
  disp.println("C");

  disp.setCursor(0, 36);
  disp.print("Hum ");
  disp.print(weather.humidity);
  disp.print("%   Wind ");
  disp.print(weather.windSpeed, 1);
  disp.println("m/s");

  disp.setCursor(0, 48);
  disp.print("Rise ");
  disp.print(weather.sunrise);
  disp.print("  Set ");
  disp.println(weather.sunset);

  disp.setCursor(0, 57);
  disp.print(weather.description);

  disp.display();
}

// =====================================================
// CLOCK PAGE (analog + digital)
// =====================================================
void drawClockPage(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();

  int cx = 40, cy = 30, r = 26;
  disp.drawCircle(cx, cy, r, WHITE);

  for (int i = 0; i < 12; i++) {
    float a = (i * 30 - 90) * PI / 180.0;
    disp.drawLine(cx + cos(a) * (r - 1), cy + sin(a) * (r - 1),
                  cx + cos(a) * (r - 5), cy + sin(a) * (r - 5), WHITE);
  }

  float secA  = (clockData.second * 6 - 90) * PI / 180.0;
  float minA  = ((clockData.minute + clockData.second / 60.0) * 6 - 90) * PI / 180.0;
  float hourA = (((clockData.hour % 12) + clockData.minute / 60.0) * 30 - 90) * PI / 180.0;

  disp.drawLine(cx, cy, cx + cos(hourA) * 13, cy + sin(hourA) * 13, WHITE);
  disp.drawLine(cx, cy, cx + cos(minA) * 20, cy + sin(minA) * 20, WHITE);
  disp.drawLine(cx, cy, cx + cos(secA) * 24, cy + sin(secA) * 24, WHITE);
  disp.fillCircle(cx, cy, 2, WHITE);

  disp.setTextSize(1);
  disp.setCursor(78, 10);
  disp.println(clockData.dayName);

  disp.setCursor(78, 22);
  char dateBuf[12];
  sprintf(dateBuf, "%02d %s", clockData.day, clockData.monthName.c_str());
  disp.println(dateBuf);

  disp.setCursor(78, 34);
  disp.println(clockData.year);

  char timeBuf[10];
  sprintf(timeBuf, "%02d:%02d:%02d", clockData.hour, clockData.minute, clockData.second);
  disp.setCursor(70, 50);
  disp.println(timeBuf);

  disp.display();
}

// =====================================================
// BATTERY PAGE
// =====================================================
void updateBatteryReading() {
  int raw = analogRead(BATTERY_PIN);
  battery.voltage = (raw / 1023.0f) * BATTERY_DIVIDER_RATIO;

  int mv = (int)(battery.voltage * 100);
  battery.percent = map(mv, (int)(BATTERY_VMIN * 100), (int)(BATTERY_VMAX * 100), 0, 100);
  battery.percent = constrain(battery.percent, 0, 100);
  battery.low = battery.percent < 20;
}

void drawBatteryPage(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();
  disp.setTextSize(2);
  disp.setCursor(14, 0);
  disp.println("Battery");

  disp.drawRoundRect(20, 22, 80, 25, 4, WHITE);
  disp.fillRect(100, 30, 4, 10, WHITE);

  int fill = map(battery.percent, 0, 100, 0, 76);
  disp.fillRoundRect(22, 24, fill, 21, 2, WHITE);

  disp.setTextSize(1);
  disp.setCursor(40, 52);
  disp.print(battery.percent);
  disp.println("%");

  disp.setCursor(0, 52);
  disp.print(battery.voltage, 2);
  disp.print("V");

  if (battery.low) {
    disp.setCursor(80, 52);
    disp.print("LOW!");
  }

  disp.display();
}

// =====================================================
// WIFI PAGE
// =====================================================
void drawWifiPage(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();
  disp.setTextSize(2);
  disp.setCursor(18, 0);
  disp.println("WiFi");

  disp.setTextSize(1);
  disp.setCursor(0, 26);
  disp.print("IP: ");
  disp.println(wifiInfo.ip);

  disp.setCursor(0, 38);
  disp.print("RSSI: ");
  disp.print(wifiInfo.rssi);
  disp.println(" dBm");

  disp.setCursor(0, 50);
  disp.print("Signal: ");
  disp.println(wifiInfo.quality);

  int bars = 1;
  if (wifiInfo.rssi > -55) bars = 4;
  else if (wifiInfo.rssi > -67) bars = 3;
  else if (wifiInfo.rssi > -75) bars = 2;

  for (int i = 0; i < bars; i++) {
    disp.fillRect(96 + i * 7, 22 - i * 5, 4, 6 + i * 5, WHITE);
  }

  disp.display();
}

// =====================================================
// NEWS PAGE (scrolls if headline is longer than screen)
// =====================================================
void drawNewsPage(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();
  disp.setTextSize(1);
  disp.setCursor(0, 0);
  disp.println("TOP HEADLINE");
  disp.drawLine(0, 10, 128, 10, WHITE);

  if (!news.valid) {
    disp.setCursor(0, 26);
    disp.println("Fetching news...");
    disp.display();
    return;
  }

  // Simple horizontal scroll based on elapsed time
  static int scrollX = 128;
  static unsigned long lastFrame = 0;
  unsigned long now = millis();
  if (now - lastFrame > 40) {
    lastFrame = now;
    scrollX -= 2;
    int textWidth = news.headline.length() * 6;
    if (scrollX < -textWidth) scrollX = 128;
  }

  disp.setCursor(scrollX, 30);
  disp.println(news.headline);

  disp.display();
}

// =====================================================
// MUSIC PAGE (animated equalizer)
// =====================================================
void drawMusicPage(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();
  disp.setTextSize(1);

  disp.setCursor(0, 0);
  disp.println(music.song.length() ? music.song : "No song playing");

  disp.setCursor(0, 12);
  disp.print("by ");
  disp.println(music.artist);

  // Play / pause glyph
  if (music.playing) {
    disp.fillTriangle(4, 24, 4, 34, 12, 29, WHITE);
  } else {
    disp.fillRect(4, 24, 3, 10, WHITE);
    disp.fillRect(9, 24, 3, 10, WHITE);
  }

  // Animated equalizer bars - height driven by music.level + a time-based wiggle
  int barsX = 24;
  for (int i = 0; i < 8; i++) {
    int wiggle = (music.playing) ? (sin((millis() / 120.0) + i) * 10) : 0;
    int h = constrain(map(music.level, 0, 100, 4, 28) + wiggle, 2, 30);
    disp.fillRect(barsX + i * 12, 34 - h / 2 + 14, 8, h, WHITE);
  }

  disp.setCursor(0, 56);
  disp.print("Vol ");
  disp.print(music.level);
  disp.print("%");

  disp.display();
}

// =====================================================
// NOTIFICATION PAGE
// =====================================================
void drawNotificationPage(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();

  disp.drawRoundRect(0, 0, 128, 64, 4, WHITE);

  disp.setTextSize(1);
  disp.setCursor(6, 4);
  disp.print(notification.title);

  disp.drawLine(4, 14, 124, 14, WHITE);

  disp.setCursor(6, 20);
  disp.print("From: ");
  disp.println(notification.sender);

  disp.setCursor(6, 34);
  disp.println(notification.text);

  disp.display();
}

// =====================================================
// INCOMING CALL PAGE (full screen)
// =====================================================
void drawCallPage(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();

  disp.setTextSize(1);
  disp.setCursor(30, 4);
  disp.println("INCOMING CALL");

  // Pulsing ring animation around a phone icon
  static unsigned long lastPulse = 0;
  static int pulseR = 14;
  if (millis() - lastPulse > 150) {
    lastPulse = millis();
    pulseR = (pulseR + 2 > 26) ? 14 : pulseR + 2;
  }
  disp.drawCircle(64, 34, pulseR, WHITE);
  disp.fillCircle(64, 34, 10, WHITE);

  disp.setTextSize(2);
  int textW = callInfo.name.length() * 12;
  disp.setCursor((128 - textW) / 2, 50);
  disp.println(callInfo.name);

  disp.display();
}

// =====================================================
// RANDOM ANIMATIONS (15 short animations, ~5s each, random pick)
// =====================================================
static void animBird(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int x = fmod(t * 60, 148) - 20;
  int y = 28 + sin(t * 4) * 8;
  d.drawLine(x - 6, y, x, y - 4, WHITE);
  d.drawLine(x, y - 4, x + 6, y, WHITE);
  d.drawCircle(x, y, 2, WHITE);
}

static void animFish(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int x = 128 - fmod(t * 50, 148);
  int y = 32 + sin(t * 3) * 6;
  d.fillTriangle(x, y, x + 14, y - 6, x + 14, y + 6, WHITE);
  d.drawLine(x, y, x - 6, y - 4, WHITE);
  d.drawLine(x, y, x - 6, y + 4, WHITE);
}

static void animButterfly(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int x = 20 + fmod(t * 40, 90);
  int y = 30 + sin(t * 5) * 10;
  int wing = 4 + sin(t * 10) * 4;
  d.fillCircle(x - wing, y, wing, WHITE);
  d.fillCircle(x + wing, y, wing, WHITE);
  d.drawLine(x, y - 4, x, y + 4, WHITE);
}

static void animBee(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int x = 64 + sin(t * 3) * 40;
  int y = 32 + cos(t * 4) * 15;
  d.fillRoundRect(x - 4, y - 3, 8, 6, 2, WHITE);
  d.drawLine(x - 6, y - 4, x - 10, y - 8, WHITE);
  d.drawLine(x + 6, y - 4, x + 10, y - 8, WHITE);
}

static void animCloudDrift(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int x = fmod(t * 20, 160) - 40;
  iconCloud(d, x, 24);
  iconCloud(d, x + 60, 40);
}

static void animRainAnim(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  iconCloud(d, 50, 10);
  for (int i = 0; i < 10; i++) {
    int x = (i * 13 + (int)(t * 80)) % 128;
    int y = (int)(t * 100 + i * 15) % 64;
    d.drawLine(x, y, x - 2, y + 6, WHITE);
  }
}

static void animStars(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  randomSeed((int)(t * 10));
  for (int i = 0; i < 20; i++) {
    d.drawPixel(random(0, 128), random(0, 64), WHITE);
  }
  iconMoon(d, 110, 12);
}

static void animMoonPhase(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int offset = (int)(sin(t) * 6);
  d.drawCircle(64, 30, 14, WHITE);
  d.fillCircle(64 + offset, 26, 13, BLACK);
}

static void animSunRise(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int y = 50 - fmod(t * 15, 40);
  iconSun(d, 64, y);
  d.drawLine(0, 52, 128, 52, WHITE);
}

static void animOcean(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  for (int x = 0; x < 128; x += 4) {
    int y = 40 + sin((x + t * 60) * 0.15) * 4;
    d.drawPixel(x, y, WHITE);
    d.drawPixel(x, y + 1, WHITE);
  }
  d.fillRect(0, 44, 128, 20, WHITE);
}

static void animHeart(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int pulse = (int)(sin(t * 6) * 3);
  int r = 8 + pulse;
  d.fillCircle(58, 26, r, WHITE);
  d.fillCircle(70, 26, r, WHITE);
  d.fillTriangle(50 - pulse, 30, 78 + pulse, 30, 64, 50 + pulse, WHITE);
}

static void animRobotFace(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  d.drawRoundRect(34, 10, 60, 44, 6, WHITE);
  int blink = (fmod(t, 3.0) > 2.8) ? 1 : 6;
  d.fillRect(46, 26, 8, blink, WHITE);
  d.fillRect(74, 26, 8, blink, WHITE);
  d.drawLine(52, 42, 76, 42, WHITE);
}

static void animFireworks(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int cx = 64, cy = 28;
  float radius = fmod(t * 40, 30);
  for (int i = 0; i < 360; i += 30) {
    float a = i * PI / 180.0;
    d.drawPixel(cx + cos(a) * radius, cy + sin(a) * radius, WHITE);
  }
}

static void animLeaves(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  for (int i = 0; i < 5; i++) {
    int x = (int)(fmod(t * 20 + i * 25, 148)) - 10;
    int y = (int)(fmod(t * 30 + i * 13, 64));
    d.drawLine(x, y, x + 4, y + 4, WHITE);
    d.drawLine(x + 4, y, x, y + 4, WHITE);
  }
}

static void animRocket(Adafruit_SSD1306 &d, float t) {
  d.clearDisplay();
  int y = 60 - fmod(t * 30, 70);
  d.fillTriangle(64, y, 58, y + 14, 70, y + 14, WHITE);
  d.fillRect(58, y + 14, 12, 10, WHITE);
  d.fillTriangle(58, y + 24, 64, y + 34, 70, y + 24, WHITE);
}

typedef void (*AnimFn)(Adafruit_SSD1306 &, float);
static AnimFn animations[] = {
  animBird, animFish, animButterfly, animBee, animCloudDrift,
  animRainAnim, animStars, animMoonPhase, animSunRise, animOcean,
  animHeart, animRobotFace, animFireworks, animLeaves, animRocket
};
static const int ANIM_COUNT = sizeof(animations) / sizeof(animations[0]);

void drawAnimationPage(Adafruit_SSD1306 &disp) {
  static int currentAnim = 0;
  static unsigned long animStartedAt = 0;

  if (millis() - animStartedAt > 5000) {
    animStartedAt = millis();
    currentAnim = random(0, ANIM_COUNT);
  }

  float t = (millis() - animStartedAt) / 1000.0f;
  animations[currentAnim](disp, t);
  disp.display();
}

// =====================================================
// SMART FACE (reacts to weather / battery / wifi / music / notifications)
// =====================================================
void drawSmartFace(Adafruit_SSD1306 &disp) {
  disp.clearDisplay();

  FaceMood mood = computeFaceMood();
  int cx = 64, cy = 30;

  disp.setTextSize(1);
  disp.drawCircle(cx, cy, 22, WHITE);

  switch (mood) {
    case FACE_HAPPY:
      disp.fillCircle(cx - 8, cy - 4, 2, WHITE);
      disp.fillCircle(cx + 8, cy - 4, 2, WHITE);
      disp.drawLine(cx - 8, cy + 8, cx, cy + 12, WHITE);
      disp.drawLine(cx, cy + 12, cx + 8, cy + 8, WHITE);
      disp.setCursor(30, 56); disp.print("Feeling good!");
      break;

    case FACE_SAD:
      disp.fillCircle(cx - 8, cy - 4, 2, WHITE);
      disp.fillCircle(cx + 8, cy - 4, 2, WHITE);
      disp.drawLine(cx - 8, cy + 12, cx, cy + 8, WHITE);
      disp.drawLine(cx, cy + 8, cx + 8, cy + 12, WHITE);
      disp.setCursor(20, 56); disp.print("Battery is low");
      break;

    case FACE_SLEEPING:
      disp.drawLine(cx - 10, cy - 4, cx - 4, cy - 4, WHITE);
      disp.drawLine(cx + 4, cy - 4, cx + 10, cy - 4, WHITE);
      disp.drawLine(cx - 6, cy + 8, cx + 6, cy + 8, WHITE);
      disp.setCursor(34, 56); disp.print("Zzz...");
      break;

    case FACE_THINKING:
      disp.fillCircle(cx - 8, cy - 4, 2, WHITE);
      disp.drawLine(cx + 4, cy - 4, cx + 12, cy - 4, WHITE);
      disp.drawLine(cx - 4, cy + 8, cx + 4, cy + 8, WHITE);
      disp.setCursor(18, 56); disp.print("Checking WiFi...");
      break;

    case FACE_EXCITED:
      disp.drawCircle(cx - 8, cy - 4, 3, WHITE);
      disp.drawCircle(cx + 8, cy - 4, 3, WHITE);
      disp.fillCircle(cx, cy + 8, 4, WHITE);
      disp.setCursor(30, 56); disp.print("Jamming out!");
      break;
  }

  disp.display();
}
