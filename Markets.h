#pragma once

#include <Arduino.h>

bool updateMarkets(const String& coinId, const String& coinSymbol);

String getMarketSymbol();

float getMarketPrice();
float getMarketChangePercent();