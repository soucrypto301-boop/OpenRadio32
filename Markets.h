#pragma once

#include <Arduino.h>

constexpr uint8_t MAX_MARKETS = 3;

struct MarketAsset
{
    String id;
    String name;
    String symbol;

    float price = 0.0f;
    float change24h = 0.0f;

    String icon;

    uint32_t lastUpdate = 0;
};

// ===== API NOVA =====

bool beginMarkets();

bool loadMarketSettings();

bool saveMarketSettings();

bool refreshMarkets();

void handleMarketsUpdate();

const MarketAsset& getMarket(uint8_t index);

// ===== API ANTIGA (compatibilidade temporária) =====

bool updateMarket(uint8_t index, const String& coinId);

String getMarketSymbol();

float getMarketPrice();

float getMarketChangePercent();