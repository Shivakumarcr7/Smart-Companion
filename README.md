# Smart-Companion
# 🤖 Smart Companion

A portable **ESP32-powered Smart Companion** built using a **0.96" SSD1306 OLED Display**. It provides real-time information such as weather, internet-synchronized clock, battery status, Wi-Fi signal strength, and live news in a compact, rechargeable handheld device.



## ✨ Features

- 🌤 Live Weather Updates
- 🕒 Internet-Synchronized Clock (NTP)
- 📅 Date & Day Display
- 🔋 Battery Percentage Monitoring
- 📶 Wi-Fi Signal Strength Indicator
- ☁ Dynamic Weather Conditions
- 📰 Live News Headlines
- 🎨 Smooth OLED Animations
- 🌙 Automatic Day/Night Display
- ⚡ USB Type-C Rechargeable
- 🔄 Automatic Data Refresh

---

## 🛠 Hardware Used

| Component | Description |
|-----------|-------------|
| ESP32 Dev Board | Main Controller |
| SSD1306 OLED Display | 0.96" 128×64 I2C Display |
| Li-ion Battery | 600mAh 3.7V |
| Type-C Charging Module | Battery Charging & Protection |
| Power Switch | ON/OFF Control |
| Jumper Wires | Connections |
| Enclosure | Custom Portable Case |

---

## 💻 Software & Libraries

- Arduino IDE
- C++
- ESP32 Board Package
- ESP32WiFi
- HTTPClient
- ArduinoJson
- Wire
- Adafruit GFX
- Adafruit SSD1306
- NTP

---

## 🔌 Wiring

| OLED | ESP32 |
|------|-------|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

> *(Update the pins if you're using different GPIOs.)*

---

## 🌐 APIs Used

- OpenWeather API
- NTP Time Server
- News API *(optional)*

---

## 📂 Project Structure

```
SmartCompanion/
│
├── SmartCompanion.ino
├── config.h
├── display_ui.cpp
├── display_ui.h
├── network_module.cpp
├── network_module.h
├── shared_state.cpp
├── shared_state.h
└── README.md
```

---

## 🚀 Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/SmartCompanion.git
```

### 2. Open in Arduino IDE

Open:

```
SmartCompanion.ino
```

### 3. Install Required Libraries

- Adafruit SSD1306
- Adafruit GFX
- ArduinoJson
- ESP32 Board Package

### 4. Configure Wi-Fi

Edit your Wi-Fi credentials:

```cpp
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";
```

### 5. Add Your API Keys

```cpp
const char* weatherApiKey = "YOUR_OPENWEATHER_API_KEY";
const char* newsApiKey = "YOUR_NEWS_API_KEY";
```

### 6. Upload

Select:

- Board: **ESP32 Dev Module**
- Upload Speed: **115200**
- Port: **COMx**

Upload the sketch.

---

## 📱 Current Dashboard Pages

- 🌤 Weather
- 🕒 Clock
- 🔋 Battery
- 📶 Wi-Fi Status
- 📰 News
- 🎨 Animations

---

## 🔮 Future Improvements

- 📲 Phone Notifications
- 🎵 Music Visualizer
- 📞 Incoming Call Alerts
- 🎙 Voice Assistant
- 🤖 AI Face Assistant
- 📊 Stock & Crypto Prices
- 🏏 Live Sports Scores
- 📅 Calendar Integration
- OTA Firmware Updates
- Companion Android App

---

## 🎯 Learning Outcomes

This project helped me learn:

- Embedded Systems
- IoT Communication
- REST APIs
- OLED Graphics
- ESP32 Networking
- JSON Parsing
- Battery Management
- UI Design for Embedded Devices

---

## 🤝 Contributing

Contributions, suggestions, and improvements are always welcome!

1. Fork the repository
2. Create a new branch
3. Commit your changes
4. Open a Pull Request

---

## 📜 License

This project is licensed under the MIT License.

---

## 👨‍💻 Author

**Shivakumar Gouda S Patil**

🎓 Artificial Intelligence & Machine Learning Student  
🔬 Passionate about AI, IoT, Robotics, and Embedded Systems

If you found this project useful, consider giving it a ⭐ on GitHub!
