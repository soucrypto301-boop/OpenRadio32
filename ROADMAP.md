# 📻 OpenRadio32

> Internet Radio Receiver based on ESP32-S3

---

# 🚦 Project Status

OpenRadio32 is an ESP32-S3 based Internet Radio Receiver with an integrated
Web Control Center.

The ESP32 firmware is the **Single Source of Truth (SSOT)**.

The WebUI is a client only.

---

# 🏗️ Architecture Principles

## Rule #1 — ESP32 is the Single Source of Truth

The ESP32 owns:

- System state
- Configuration
- Persistence
- Business logic
- Validation
- Radio control
- Audio control
- Services
- API responses

The WebUI never becomes the owner of system state.

---

## Rule #2 — WebUI is a Client

The WebUI:

- Presents information
- Sends user requests
- Displays firmware state
- Provides configuration controls

The WebUI must not implement firmware business logic.

---

## Rule #3 — Firmware is API-First

Every function exposed to the WebUI must be implemented and owned by
the ESP32 firmware.

The WebUI communicates with the firmware through its APIs.

---

## Rule #4 — Single Responsibility

Each module must have one clear responsibility and one owner.

Networking, storage, configuration, presentation and business logic
must remain separated.

---

# ✅ Implemented

## Core Firmware

- [x] ESP32-S3
- [x] Internet Radio
- [x] Audio Streaming
- [x] MP3 Decoder
- [x] WiFi
- [x] NTP
- [x] Preferences
- [x] PSRAM
- [x] LittleFS
- [x] Web Server
- [x] Encoder Manager

---

## 📻 Radio

- [x] Internet Radio Playback
- [x] Station Storage
- [x] Station List
- [x] Station Selection
- [x] Previous / Next Station
- [x] Station Persistence
- [x] LittleFS `stations.json`
- [x] Default Station Fallback
- [x] Web Station Manager
- [x] Add Station
- [x] Edit Station
- [x] Delete Station
- [x] Reorder Stations
- [x] Station API

---

## 🔊 Audio / Volume

- [x] Encoder Volume Control
- [x] Volume Persistence
- [x] Web Volume Control
- [x] Volume Slider
- [x] Volume Overlay

---

## 📝 Metadata

- [x] Station Metadata Parser
- [x] Station Name
- [x] Artist
- [x] Song
- [x] Now Playing
- [x] Metadata Timeout
- [x] Metadata Clear
- [x] Smart Scroll
- [x] Scroll Manager

---

## 🌤️ Weather

- [x] Current Weather
- [x] Weather Forecast
- [x] City Configuration
- [x] City Search
- [x] Temperature
- [x] Feels Like
- [x] Humidity
- [x] Wind
- [x] Weather Condition
- [x] Weather Icons
- [x] Configurable Update Interval
- [x] Manual Weather Refresh
- [x] Weather API
- [x] Weather Settings API
- [x] Weather WebUI Module

---

## 📈 Markets

- [x] Cryptocurrency Market Data
- [x] Three Configurable Assets
- [x] CoinGecko Integration
- [x] Current Price
- [x] 24h Change
- [x] Market Cache
- [x] Market Preferences
- [x] Market Settings API
- [x] Market Data API
- [x] Markets WebUI Module

---

## 💡 Lighting

- [x] Lighting Manager
- [x] OFF Mode
- [x] Breath Mode
- [x] VU Mode
- [x] Brightness Control
- [x] Speed Control
- [x] LED Bar Control
- [x] Lighting REST API
- [x] Lighting WebUI Module

---

# 🌐 Web Control Center

## Dashboard

- [x] Dashboard
- [x] Radio Information
- [x] Weather Card
- [x] Markets Card
- [x] Lighting Card
- [x] System Information
- [x] Service Status

## Navigation

- [x] SPA Router
- [x] Radio View
- [x] Weather View
- [x] Markets View
- [x] Lighting View
- [x] System View

## Web Architecture

- [x] Modular JavaScript
- [x] Modular CSS
- [x] REST API Communication
- [x] ESP32 State Driven UI
- [x] Responsive Layout
- [x] Mobile Support

---

# 📱 PWA

- [x] Web App Manifest
- [x] Service Worker
- [x] PWA Foundation
- [x] Offline Asset Cache

---

# 🔌 Firmware API

- [x] Radio API
- [x] Station API
- [x] Volume API
- [x] Weather API
- [x] Markets API
- [x] Lighting API
- [x] System Status API

---

# 🚧 Current Stabilization

The current development phase is focused on stabilization and integration.

## Firmware

- [ ] API consistency audit
- [ ] State synchronization audit
- [ ] Persistence audit
- [ ] Error handling audit
- [ ] Service status validation
- [ ] Memory / stability review
- [ ] Long-running playback test

## WebUI

- [ ] API contract audit
- [ ] Loading state audit
- [ ] Error state audit
- [ ] Mobile UI validation
- [ ] Responsive layout validation
- [ ] Browser compatibility validation
- [ ] Cache / Service Worker validation

## Integration

- [ ] Radio ↔ WebUI synchronization
- [ ] Volume ↔ WebUI synchronization
- [ ] Station ↔ WebUI synchronization
- [ ] Weather ↔ WebUI synchronization
- [ ] Markets ↔ WebUI synchronization
- [ ] Lighting ↔ WebUI synchronization

---

# 🔜 Future Development

## ⚡ Real-Time Communication

- [ ] WebSockets
- [ ] Live Song Update
- [ ] Live Station Update
- [ ] Live Volume Update
- [ ] Live Service Status

---

## ⚙️ Configuration

- [ ] WiFi Configuration
- [ ] OTA Update
- [ ] Sleep Timer
- [ ] Alarm
- [ ] General Settings

---

## ⭐ Extras

- [ ] Album Art
- [ ] Favourites
- [ ] Station Logos
- [ ] mDNS
- [ ] Advanced PWA Features

---

# 📱 Android

- [ ] Android App
- [ ] Flutter Client
- [ ] ESP32 API Integration

The Android application must follow the same architectural principle:

**ESP32 = Single Source of Truth**

---

# 📚 Documentation

- [ ] Technical Documentation
- [ ] API Documentation
- [ ] Hardware Documentation
- [ ] Installation Guide
- [ ] Configuration Guide
- [ ] User Manual

---

# 📦 Hardware / Product

- [ ] Final Enclosure
- [ ] Final Wiring Documentation
- [ ] Hardware Assembly Guide
- [ ] Final Release Build

---

# ⚠️ Known Issues

## Weather / Markets Display Transition

Disabling Weather or Markets while the corresponding card is currently
being displayed may require the next display cycle before the transition
is reflected.

**Priority:** Low

**Status:** Deferred

---

# 🧭 Development Rules

1. The ESP32 remains the Single Source of Truth.
2. The WebUI never owns system state.
3. Business logic belongs to the firmware.
4. WebUI changes must use the firmware API.
5. Configuration persistence belongs to the ESP32.
6. Modules must maintain single responsibility.
7. Avoid unnecessary duplication between firmware and WebUI.
8. New features must respect the existing architecture.
9. Existing working functionality must not be regressed.
10. Stabilize before adding major new features.

---

# 🎯 Development Philosophy

OpenRadio32 is developed incrementally.

Each development phase must:

1. Preserve existing functionality.
2. Keep the firmware authoritative.
3. Maintain API compatibility where possible.
4. Avoid unnecessary architectural changes.
5. Be tested before moving to the next phase.

---

# 🚀 Release Goal

OpenRadio32 aims to become a complete ESP32-S3 Internet Radio platform
with:

- High-quality Internet Radio playback
- Display information
- Metadata
- Weather
- Cryptocurrency Markets
- Configurable LED Lighting
- Web Control Center
- PWA support
- REST API
- Future real-time communication
- Future Android application

---

**OpenRadio32 — ESP32 is the system. WebUI is the control surface.**
