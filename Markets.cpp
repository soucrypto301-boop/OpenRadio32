#include "Markets.h"

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

extern bool marketsServiceOK;


// ==========================================================
// Markets Cache
// ==========================================================

static MarketAsset markets[MAX_MARKETS];

static uint32_t lastRefresh = 0;

#include <Preferences.h>

static Preferences prefs;



bool updateMarket(uint8_t index, const String& coinId)
{
   markets[index].id = coinId;

Serial.print("Index ");
Serial.print(index);

Serial.print("  coinId = ");
Serial.print(coinId);

Serial.print("  symbol = ");
Serial.println(markets[index].symbol);

// Nome apresentado
markets[index].name = coinId;

// Ícone (URL CoinGecko)
markets[index].icon =
    "https://coin-images.coingecko.com/coins/images/1/large/" +
    coinId + ".png";
    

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

markets[index].price = doc[coinId]["usd"];
markets[index].change24h = doc[coinId]["usd_24h_change"];
markets[index].lastUpdate = millis();

// DEBUG
Serial.print("Index ");
Serial.print(index);

Serial.print("  coinId = ");
Serial.print(coinId);

Serial.print("  symbol = ");
Serial.print(markets[index].symbol);

Serial.print("  price = ");
Serial.println(markets[index].price, 8);

Serial.print("24h = ");
Serial.print(markets[index].change24h, 2);
Serial.println("%");

Serial.print("24h = ");
Serial.print(markets[index].change24h, 2);
Serial.println("%");

    }

    http.end();

    return (httpCode == HTTP_CODE_OK);
}


bool refreshMarkets()
{
    String ids =
        markets[0].id + "," +
        markets[1].id + "," +
        markets[2].id;

    String url =
        "https://api.coingecko.com/api/v3/simple/price?ids=" +
        ids +
        "&vs_currencies=usd"
        "&include_24hr_change=true";

    Serial.println("[Markets] One Request");
    Serial.println(url);

    HTTPClient http;

    http.begin(url.c_str());

    int httpCode = http.GET();

    Serial.printf("HTTP Code: %d\n", httpCode);

    if (httpCode != HTTP_CODE_OK)
    {
        http.end();
        return false;
    }

    String payload = http.getString();

    Serial.println("--------------------------------");
    Serial.println(payload);
    Serial.println("--------------------------------");

    DynamicJsonDocument doc(2048);

    DeserializationError error =
        deserializeJson(doc, payload);

    if (error)
    {
        Serial.println("JSON Error");

        http.end();

        return false;
    }

        for (uint8_t i = 0; i < MAX_MARKETS; i++)
    {
        String coinId = markets[i].id;

        if (!doc.containsKey(coinId))
            continue;

        markets[i].price =
            doc[coinId]["usd"] | 0.0f;

        markets[i].change24h =
            doc[coinId]["usd_24h_change"] | 0.0f;

        markets[i].lastUpdate = millis();

        Serial.print("symbol = ");
        Serial.println(markets[i].symbol);
       
        Serial.print("Index ");
        Serial.print(i);

        Serial.print("  coinId = ");
        Serial.print(coinId);

        Serial.print("  price = ");
        Serial.println(markets[i].price, 8);

        Serial.print("24h = ");
        Serial.print(markets[i].change24h, 2);
        Serial.println("%");
    }

    http.end();

    return true;
}

const MarketAsset& getMarket(uint8_t index)
{
    if (index >= MAX_MARKETS)
    {
        index = 0;
    }

    return markets[index];
}


String getMarketSymbol()
{
    return markets[0].symbol;
}

float getMarketPrice()
{
    return markets[0].price;
}

float getMarketChangePercent()
{
    return markets[0].change24h;
}

bool loadMarketSettings()
{
    prefs.begin("radio", true);

    markets[0].id = prefs.getString("market1", "bitcoin");
    markets[1].id = prefs.getString("market2", "ethereum");
    markets[2].id = prefs.getString("market3", "solana");

    //markets[0].name = prefs.getString("market1Name", markets[0].id);
    //markets[1].name = prefs.getString("market2Name", markets[1].id);
    //markets[2].name = prefs.getString("market3Name", markets[2].id);

    markets[0].symbol = prefs.getString("market1Symbol", markets[0].id);
    markets[1].symbol = prefs.getString("market2Symbol", markets[1].id);
    markets[2].symbol = prefs.getString("market3Symbol", markets[2].id);

    prefs.end();

    Serial.println("----- Preferences carregadas -----");

for (uint8_t i = 0; i < MAX_MARKETS; i++)
{
    Serial.printf(
        "%d | id=%s | name=%s | symbol='%s'\n",
        i,
        markets[i].id.c_str(),
        markets[i].name.c_str(),
        markets[i].symbol.c_str()
    );
}

Serial.println("----------------------------------");

    Serial.println("[Markets] Settings loaded");

    for (uint8_t i = 0; i < MAX_MARKETS; i++)
    {
        Serial.print(i + 1);

        Serial.print(" = ");

        Serial.print(markets[i].id);

        Serial.print(" / ");

        Serial.println(markets[i].symbol);
    }

    return true;
}



void handleMarketsUpdate()
{
    // Temporário: 10 minutos
    constexpr uint32_t REFRESH_MS =
        10UL * 60UL * 1000UL;


    // ------------------------------------------------------
    // Primeira atualização imediatamente após o arranque
    // ------------------------------------------------------

    if (lastRefresh == 0)
    {
        lastRefresh = millis();

        loadMarketSettings();

        Serial.println(
            "[Markets] Initial Refresh"
        );

        marketsServiceOK = true;

        for (uint8_t i = 0; i < MAX_MARKETS; i++)
        {
            bool result =
                updateMarket(
                    i,
                    markets[i].id
                );

            if (!result)
            {
                marketsServiceOK = false;
                break;
            }
        }

        return;
    }


    // ------------------------------------------------------
    // Atualizações periódicas
    // ------------------------------------------------------

    if (millis() - lastRefresh >= REFRESH_MS)
    {
        lastRefresh = millis();

        Serial.println(
            "[Markets] Refresh"
        );

        marketsServiceOK = true;

        for (uint8_t i = 0; i < MAX_MARKETS; i++)
        {
            bool result =
                updateMarket(
                    i,
                    markets[i].id
                );

            if (!result)
            {
                marketsServiceOK = false;
                break;
            }
        }
    }
}

