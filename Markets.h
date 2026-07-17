#pragma once

#include <Arduino.h>

bool initMarkets();
bool updateMarkets();
bool isPositive();

String getSymbol();
String getMarketSymbol();

float getPrice();
float getChangePercent();
float getMarketPrice();
float getMarketChangePercent();