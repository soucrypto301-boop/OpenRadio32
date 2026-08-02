#pragma once

#include <Arduino.h>

// ======================================================
// Weather
// ======================================================

bool beginWeather();
bool updateWeather();

// ======================================================
// Weather Settings
// ======================================================

bool setCity(const String& cityName);
String getCity();

// ======================================================
// Current Weather
// ======================================================

String getTemperature();
String getFeelsLike();
String getHumidity();
String getWind();
String getCondition();
int getWeatherCode();

// ======================================================
// Forecast
// ======================================================

String getForecastDay(uint8_t index);
int getForecastCode(uint8_t index);
float getForecastMin(uint8_t index);
float getForecastMax(uint8_t index);

// Update Interval
bool setWeatherUpdateInterval(uint32_t minutes);
uint32_t getWeatherUpdateIntervalMinutes();
unsigned long getWeatherUpdateInterval();

// ======================================================
// Icons
// ======================================================

const uint8_t* getWeatherIcon();