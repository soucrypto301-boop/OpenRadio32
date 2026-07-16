#pragma once

#include <Arduino.h>

bool beginWeather();
bool updateWeather();

String getTemperature();
String getHumidity();
String getWind();
String getCondition();
String getCity();

int getWeatherCode();

const uint8_t* getWeatherIcon();