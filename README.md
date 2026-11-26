# 📻 OpenRadio32



> Internet Radio Receiver based on ESP32-S3



OpenRadio32 is a modern Internet Radio receiver built around an **ESP32-S3**, integrated into a vintage radio cabinet.



The project combines Internet Radio playback, station metadata, weather information, cryptocurrency markets, configurable LED lighting and a web-based control interface.



![OpenRadio32](docs/hardware/photos/openradio32-main.jpg)



---



## ✨ Features



- 📻 Internet Radio

- 🌐 WiFi connectivity

- 🎵 Station metadata / Now Playing

- ↔️ Smart scrolling

- 🌤️ Weather information

- ₿ Cryptocurrency Markets

- 💡 Configurable RGB / LED lighting

- 🖥️ OLED display

- 🎛️ Rotary encoder control

- 🌐 Web Control Center

- 📱 PWA foundation

- 💾 LittleFS storage

- ⚙️ Preferences

- 🕒 NTP time synchronization



---



## 🧠 Architecture



OpenRadio32 follows a simple architectural principle:



> **The ESP32 is the Single Source of Truth (SSOT).**



The firmware owns:



- system state

- business logic

- validation

- persistence

- hardware control

- API functionality



The WebUI acts as a **client**, providing presentation and user interaction.



This allows the firmware to operate independently of the WebUI.



---



## 🔌 Hardware



The current hardware platform is based on:



| Component | Function |

|---|---|

| ESP32-S3 | Main controller |

| SSD1306 OLED | Information display |

| EC11 rotary encoder | User control |

| PCM5102A | I2S audio DAC |

| RGB LED | Status / lighting |

| WS2812 LED bar | Configurable lighting |

| Vintage radio cabinet | Physical enclosure |



### GPIO Pinout



| GPIO | Function | Peripheral |

|---:|---|---|

| GPIO 4 | LED Bar DATA | WS2812 — 8 LEDs |

| GPIO 5 | I2S BCLK | PCM5102A |

| GPIO 6 | I2S L/R Clock | PCM5102A |

| GPIO 7 | I2S DATA | PCM5102A |

| GPIO 8 | I2C SDA | SSD1306 OLED |

| GPIO 9 | I2C SCL | SSD1306 OLED |

| GPIO 10 | Encoder A | EC11 |

| GPIO 11 | Encoder B | EC11 |

| GPIO 12 | Encoder SW | EC11 push button |

| GPIO 48 | RGB LED DATA | RGB LED |



---



## 🖼️ Hardware



### Front view



![OpenRadio32 front](docs/hardware/photos/openradio32-front.jpg)



### Internal assembly



![OpenRadio32 internal](docs/hardware/photos/openradio32-internal.jpg)



### Wiring



![OpenRadio32 wiring diagram](docs/hardware/wiring-diagram.png)



More detailed hardware documentation is available here:



👉 [Hardware Documentation](docs/hardware/README.md)



👉 [GPIO Pinout](docs/hardware/pinout.md)



---



## 🗺️ Development



The project roadmap is maintained in:



👉 [ROADMAP.md](ROADMAP.md)



OpenRadio32 is under active development, with the firmware and WebUI evolving together while maintaining the ESP32 SSOT architecture.



---



## 📁 Project Structure



```text

OpenRadio32/

├── OpenRadio32.ino

├── EncoderManager.*

├── LedManager.*

├── Markets.*

├── ScrollManager.*

├── Stations.*

├── StationStorage.*

├── Weather.*

├── WeatherIcons.*

├── WebManager.*

├── WifiManager.*

├── PreferenceKeys.h

├── Defaults.h

├── data/

│   ├── css/

│   ├── js/

│   ├── views/

│   └── stations.json

├── docs/

│   └── hardware/

│       ├── photos/

│       ├── README.md

│       ├── pinout.md

│       └── wiring-diagram.png

└── ROADMAP.md


