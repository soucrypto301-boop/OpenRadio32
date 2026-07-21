#include "Markets.h"

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>


// Último preço
static float price = 0.0f;

// Variação nas últimas 24 horas
static float changePercent = 0.0f;

// Símbolo apresentado no ecrã (BTC, ETH, SOL...)
static String symbol = "";

bool updateMarkets(const String& coinId, const String& coinSymbol)
{
    symbol = coinSymbol;

    HTTPClient http;

    String url =
        "https://api.coingecko.com/api/v3/simple/price?ids=" +
        coinId +
        "&vs_currencies=usd"
        "&include_24hr_change=true";

    Serial.println("Connecting to CoinGecko...");

    http.begin(url.c_str());

    int httpCode = http.GET();

    Serial.printf("HTTP Code: %d\n", httpCode);

    if (httpCode == HTTP_CODE_OK)
    {
        String payload = http.getString();

        Serial.println("--------------------------------");
        Serial.println(payload);
        Serial.println("--------------------------------");

        DynamicJsonDocument doc(1024);

DeserializationError error = deserializeJson(doc, payload);

if (error)
{
    Serial.println("JSON Error");
    http.end();
    return false;
}

price = doc[coinId]["usd"];
changePercent = doc[coinId]["usd_24h_change"];
        
        Serial.print("BTC: ");
        Serial.println(price, 2);

        Serial.print("24h: ");
        Serial.print(changePercent, 2);
        Serial.println("%");;
    }

    http.end();

    return (httpCode == HTTP_CODE_OK);
}
String getMarketSymbol()
{
    return symbol;
}

float getMarketPrice()
{
    return price;
}

float getMarketChangePercent()
{
    return changePercent;
}