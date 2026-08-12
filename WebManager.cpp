#include "WebManager.h"
#include <LittleFS.h>
#include <WiFi.h>
#include "Stations.h"
#include <Audio.h>
#include <Preferences.h>
#include "Weather.h"
#include "Markets.h"
#include "LedManager.h"
#include <ArduinoJson.h>



extern String stationName;
extern String artist;
extern String song;
extern int volume;

extern int selectedStation;
extern int currentStation;
extern volatile bool stationChangeRequested;

extern Audio audio;
extern Preferences prefs;

extern LedManager ledManager;

// ---------- OLED Display ----------

extern bool rotateDisplayCards;

extern uint16_t radioDisplayTime;

extern uint16_t informationDisplayTime;

extern bool weatherCardEnabled;

extern bool marketsCardEnabled;

extern bool showWeather;

extern bool showMarkets;

extern unsigned long radioTimer;

extern bool weatherServiceOK;
extern bool marketsServiceOK;
extern bool radioServiceOK;
extern bool ntpServiceOK;

void drawScreen();

void connectStation();

bool loadStationsFromLittleFS();

WebManager webManager;

void WebManager::begin()
{
    if (!LittleFS.begin(true))
    {
        Serial.println("[LittleFS] Erro ao montar.");
        return;
    }

    Serial.println("[LittleFS] OK");

    if (LittleFS.exists("/index.html"))
        Serial.println("[LittleFS] index.html encontrado");
    else
        Serial.println("[LittleFS] index.html NÃO encontrado");

    setupPages();
    setupApi();

    server.begin();

    Serial.println("[WebManager] Servidor HTTP iniciado");
}

void WebManager::setupPages()
{
    // Servir todos os ficheiros da pasta data/
    server.serveStatic("/", LittleFS, "/")
          .setDefaultFile("index.html");
}

void WebManager::setupApi()
{
    server.on("/status", HTTP_GET, [](AsyncWebServerRequest *request)
    {
        String json = "{";

        json += "\"wifi\":true,";
        json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
        

        json += "\"station\":\"" + stationName + "\",";
        json += "\"artist\":\"" + artist + "\",";
        json += "\"song\":\"" + song + "\"";

        json += "}";

        request->send(200, "application/json", json);
    });

// ==========================================================
// Radio Status API
// ==========================================================

server.on("/api/radio", HTTP_GET, [](AsyncWebServerRequest *request)
{
    String json = "{";

    json += "\"status\":\"PLAYING\",";

    json += "\"station\":\"" + String(stations[currentStation].name) + "\",";
    json += "\"stationId\":" + String(currentStation) + ",";

    json += "\"artist\":\"" + artist + "\",";
    json += "\"title\":\"" + song + "\",";
    json += "\"codec\":\"MP3\",";
    json += "\"bitrate\":\"128 kbps\",";
    json += "\"sampleRate\":\"44.1 kHz\",";
    json += "\"volume\":" + String(volume);

    json += "}";

    request->send(200, "application/json", json);
});

// ==========================================================
// Radio Settings API (GET)
// ==========================================================

Serial.println(">>> A registar GET /api/radio/settings");

server.on("/api/settings/radio", HTTP_GET,
[](AsyncWebServerRequest *request)
{
    Serial.println("");
Serial.println("########################################");
Serial.println("#####  RADIO SETTINGS GET CHAMADO  #####");
Serial.println("########################################");
Serial.println("");

    String json = "{";

    json += "\"rotateCards\":";
    json += (rotateDisplayCards ? "true" : "false");
    json += ",";

    json += "\"radioDisplayTime\":";
    json += String(radioDisplayTime);
    json += ",";

    json += "\"informationDisplayTime\":";
    json += String(informationDisplayTime);
    json += ",";

    json += "\"weatherCard\":";
    json += (weatherCardEnabled ? "true" : "false");
    json += ",";

    json += "\"marketsCard\":";
    json += (marketsCardEnabled ? "true" : "false");

    json += "}";

    request->send(200, "application/json", json);
});

// ==========================================================
// Radio Settings API (POST)
// ==========================================================

Serial.println(">>> A registar POST /api/radio/settings");

server.on("/api/settings/radio", HTTP_POST,
[](AsyncWebServerRequest *request)
{
    Serial.println("[WEB] Radio Display Settings");

    Serial.print("Tem radioDisplayTime? ");
Serial.println(request->hasParam("radioDisplayTime", true));

if (request->hasParam("radioDisplayTime", true))
{
    Serial.print("Valor recebido: ");
    Serial.println(
        request->getParam("radioDisplayTime", true)->value()
    );
}

    if (request->hasParam("rotateCards", true))
        rotateDisplayCards =
            request->getParam("rotateCards", true)->value() == "true";

    if (request->hasParam("radioDisplayTime", true))
        radioDisplayTime =
            request->getParam("radioDisplayTime", true)->value().toInt();

    if (request->hasParam("informationDisplayTime", true))
        informationDisplayTime =
            request->getParam("informationDisplayTime", true)->value().toInt();

    if (request->hasParam("weatherCard", true))
        weatherCardEnabled =
            request->getParam("weatherCard", true)->value() == "true";

    if (request->hasParam("marketsCard", true))
        marketsCardEnabled =
            request->getParam("marketsCard", true)->value() == "true";

// Fechar imediatamente Weather
if (!weatherCardEnabled && showWeather)
{
    Serial.println("[WEB] Fechar Weather");

    showWeather = false;

    radioTimer = millis();

    drawScreen();
}

// Fechar imediatamente Markets
if (!marketsCardEnabled && showMarkets)
{
    Serial.println("[WEB] Fechar Markets");

    showMarkets = false;

    radioTimer = millis();

    drawScreen();
}

    Serial.println("------ OLED Settings ------");
    Serial.print("Rotation: ");
    Serial.println(rotateDisplayCards);

    Serial.print("Radio Time: ");
    Serial.println(radioDisplayTime);

    Serial.print("Info Time: ");
    Serial.println(informationDisplayTime);

    Serial.print("Weather: ");
    Serial.println(weatherCardEnabled);

    Serial.print("Markets: ");
    Serial.println(marketsCardEnabled);

    prefs.putBool("rotateCards", rotateDisplayCards);

    prefs.putUInt("radioTime", radioDisplayTime);

    prefs.putUInt("infoTime", informationDisplayTime);

    prefs.putBool("weatherCard", weatherCardEnabled);

    prefs.putBool("marketsCard", marketsCardEnabled);

    Serial.println("[Prefs] Radio Settings gravadas");

    request->send(200, "text/plain", "OK");
});

// ==========================================================
// Markets Settings API (GET)
// ==========================================================

Serial.println(">>> A registar GET /api/settings/markets");

server.on("/api/settings/markets", HTTP_GET,
[](AsyncWebServerRequest *request)
{
    String json = "{";

    json += "\"asset1\":\"" +
            prefs.getString("market1", "bitcoin") +
            "\",";

    json += "\"asset1Symbol\":\"" +
            prefs.getString("market1Symbol", "") +
            "\",";

    json += "\"asset2\":\"" +
            prefs.getString("market2", "ethereum") +
            "\",";

    json += "\"asset2Symbol\":\"" +
            prefs.getString("market2Symbol", "") +
            "\",";

    json += "\"asset3\":\"" +
            prefs.getString("market3", "solana") +
            "\",";

    json += "\"asset3Symbol\":\"" +
            prefs.getString("market3Symbol", "") +
            "\",";

    json += "\"refreshInterval\":" +
            String(prefs.getUInt("marketRefresh", 60));

    json += "}";

    request->send(200, "application/json", json);
});



// ==========================================================
// Markets Settings API (POST)
// ==========================================================

server.on("/api/settings/markets", HTTP_POST,
[](AsyncWebServerRequest *request)
{
        if (request->hasParam("asset1", true))
    {
        prefs.putString(
            "market1",
            request->getParam("asset1", true)->value()
        );

        if (request->hasParam("asset1Name", true))
            prefs.putString(
                "market1Name",
                request->getParam("asset1Name", true)->value()
            );

        if (request->hasParam("asset1Symbol", true))
            prefs.putString(
                "market1Symbol",
                request->getParam("asset1Symbol", true)->value()
            );

        Serial.print("asset1 = ");
        Serial.println(request->getParam("asset1", true)->value());
    }

    if (request->hasParam("asset2", true))
    {
        prefs.putString(
            "market2",
            request->getParam("asset2", true)->value()
        );

        if (request->hasParam("asset2Name", true))
            prefs.putString(
                "market2Name",
                request->getParam("asset2Name", true)->value()
            );

        if (request->hasParam("asset2Symbol", true))
            prefs.putString(
                "market2Symbol",
                request->getParam("asset2Symbol", true)->value()
            );

        Serial.print("asset2 = ");
        Serial.println(request->getParam("asset2", true)->value());
    }

    if (request->hasParam("asset3", true))
    {
        prefs.putString(
            "market3",
            request->getParam("asset3", true)->value()
        );

        if (request->hasParam("asset3Name", true))
            prefs.putString(
                "market3Name",
                request->getParam("asset3Name", true)->value()
            );

        if (request->hasParam("asset3Symbol", true))
            prefs.putString(
                "market3Symbol",
                request->getParam("asset3Symbol", true)->value()
            );

        Serial.print("asset3 = ");
        Serial.println(request->getParam("asset3", true)->value());
    }

    if (request->hasParam("refreshInterval", true))
    {
        prefs.putUInt(
            "marketRefresh",
            request->getParam("refreshInterval", true)->value().toInt()
        );
    }

    Serial.println("[Prefs] Markets Settings gravadas");

    // Atualizar imediatamente os Markets
    loadMarketSettings();

    updateMarket(0, getMarket(0).id);
    updateMarket(1, getMarket(1).id);
    updateMarket(2, getMarket(2).id);

    request->send(200, "text/plain", "OK");
});

// ==========================================================
// Markets API
// ==========================================================

server.on("/api/markets", HTTP_GET,
[](AsyncWebServerRequest *request)
{
    String json = "[";

    for (uint8_t i = 0; i < 3; i++)
    {
        const MarketAsset& market = getMarket(i);

        if (i > 0)
            json += ",";

        json += "{";

        json += "\"id\":\"" + market.id + "\",";
        json += "\"name\":\"" + market.name + "\",";
        json += "\"symbol\":\"" + market.symbol + "\",";
        json += "\"icon\":\"" + market.icon + "\",";
        json += "\"price\":" + String(market.price, 8) + ",";
        json += "\"change\":" + String(market.change24h, 2);

        json += "}";

    }

    json += "]";

    request->send(
        200,
        "application/json",
        json
    );
});

// ==========================================================
// Weather API
// ==========================================================

server.on("/api/weather", HTTP_GET, [](AsyncWebServerRequest *request)
{
    String json = "{";

    json += "\"city\":\"" + getCity() + "\",";
    json += "\"temperature\":\"" + getTemperature() + "\",";
    json += "\"feelsLike\":\"" + getFeelsLike() + "\",";
    json += "\"humidity\":\"" + getHumidity() + "\",";
    json += "\"wind\":\"" + getWind() + "\",";
    json += "\"weatherCode\":" + String(getWeatherCode()) + ",";
    json += "\"updateInterval\":" + String(getWeatherUpdateIntervalMinutes()) + ",";
    json += "\"forecast\":[";

    for (int i = 0; i < 3; i++)
{
    if (i > 0)
        json += ",";

    json += "{";

    json += "\"day\":\"" + getForecastDay(i) + "\",";

    json += "\"code\":" + String(getForecastCode(i)) + ",";

    json += "\"min\":" + String(getForecastMin(i), 1) + ",";

    json += "\"max\":" + String(getForecastMax(i), 1);

    json += "}";
}

json += "]";

    json += "}";

    request->send(200, "application/json", json);
});

// ==========================================================
// Weather Settings API
// ==========================================================

server.on("/api/weather/settings", HTTP_POST, [](AsyncWebServerRequest *request)
{
    if (!request->hasParam("city", true))
    {
        request->send(400, "text/plain", "Missing city");
        return;
    }

    String city = request->getParam("city", true)->value();

    Serial.print("[WEB] Cidade recebida = ");
    Serial.println(city);
    

if (request->hasParam("interval", true))
{
    uint32_t interval =
        request->getParam("interval", true)->value().toInt();

    Serial.print("[WEB] Intervalo = ");
    Serial.println(interval);

    setWeatherUpdateInterval(interval);
}

Serial.print("[WEB] Cidade = ");
Serial.println(city);

bool ok = setCity(city);

Serial.print("[WEB] setCity = ");
Serial.println(ok);

if (ok)
{
    request->send(200, "text/plain", "OK");
}
else
{
    request->send(500, "text/plain", "Unable to update city");
}
});

// ==========================================================
// Weather Update API
// ==========================================================

server.on("/api/weather/update", HTTP_POST,
[](AsyncWebServerRequest *request)
{
    bool ok = updateWeather();

    if (ok)
        request->send(200, "text/plain", "OK");
    else
        request->send(500, "text/plain", "ERROR");
});

// ==========================================================
// Weather Settings API
// ==========================================================

server.on("/api/weather/settings", HTTP_GET,
[](AsyncWebServerRequest *request)
{
    String json = "{";

    json += "\"city\":\"" + getCity() + "\",";
    json += "\"updateInterval\":" +
            String(getWeatherUpdateIntervalMinutes());

    json += "}";

    request->send(200, "application/json", json);
});


    // ==========================================================
    // Stations API
    // ==========================================================

    server.on("/api/stations", HTTP_GET, [](AsyncWebServerRequest *request)
    {
        String json = "[";

        for (int i = 0; i < stationCount; i++)
        {
            if (i > 0)
                json += ",";

            json += "{";
json += "\"id\":" + String(i) + ",";
json += "\"name\":\"" + String(stations[i].name) + "\",";
json += "\"url\":\"" + String(stations[i].url) + "\"";
json += "}";
        }

            json += "]";

        request->send(200, "application/json", json);
    });

     server.on("/api/volume", HTTP_GET, [](AsyncWebServerRequest *request)
{
    if (request->hasParam("value"))
    {
        int vol = request->getParam("value")->value().toInt();

        if (vol < 0) vol = 0;
        if (vol > 21) vol = 21;

        audio.setVolume(vol);

        volume = vol;

        prefs.putInt("volume", vol);

        Serial.printf("[WEB] Volume = %d\n", vol);
    }

    request->send(200, "text/plain", "OK");
}); 
    
    server.on("/station", HTTP_GET, [](AsyncWebServerRequest *request)
    {
        if (request->hasParam("name"))
{
    String station = request->getParam("name")->value();

    Serial.print("[WEB] Nova estação: ");
    Serial.println(station);

    for (int i = 0; i < stationCount; i++)
    {
        if (station == stations[i].name)
        {
            selectedStation = i;
            stationChangeRequested = true;
            break;
        }
    }
}

        request->send(200, "text/plain", "OK");
    });

    // ==========================================================
// Stations API (POST)
// Gravar nova lista no LittleFS
// ==========================================================

server.on(
    "/api/stations",
    HTTP_POST,
    [](AsyncWebServerRequest *request)
    {
        // O corpo JSON é recebido no callback abaixo.
    },
    nullptr,
    [](AsyncWebServerRequest *request,
       uint8_t *data,
       size_t len,
       size_t index,
       size_t total)
    {
        static String body;

        if (index == 0)
        {
            body = "";
            body.reserve(total);
        }

        body += String(
            reinterpret_cast<char *>(data),
            len
        );

        if (index + len != total)
            return;

        Serial.println("[Stations] POST recebido.");
        Serial.print("[Stations] Tamanho JSON: ");
        Serial.println(body.length());

        // --------------------------------------------------
        // Validar JSON
        // --------------------------------------------------

        JsonDocument doc;

        DeserializationError error =
            deserializeJson(doc, body);

        if (error)
        {
            Serial.print(
                "[Stations] ERRO JSON: "
            );

            Serial.println(
                error.c_str()
            );

            request->send(
                400,
                "text/plain",
                "JSON inválido"
            );

            return;
        }

        JsonArray stationsJson =
            doc["stations"].as<JsonArray>();

        if (stationsJson.isNull())
        {
            Serial.println(
                "[Stations] ERRO: array 'stations' não encontrado."
            );

            request->send(
                400,
                "text/plain",
                "Array stations não encontrado"
            );

            return;
        }

        // --------------------------------------------------
        // Validar quantidade
        // --------------------------------------------------

        if (stationsJson.size() == 0)
        {
            request->send(
                400,
                "text/plain",
                "Lista de estações vazia"
            );

            return;
        }

        if (stationsJson.size() > MAX_STATIONS)
        {
            request->send(
                400,
                "text/plain",
                "Demasiadas estações"
            );

            return;
        }

        // --------------------------------------------------
        // Validar cada estação
        // --------------------------------------------------

        for (JsonObject station : stationsJson)
        {
            const char *name =
                station["name"];

            const char *url =
                station["url"];

            if (!name || !url ||
                strlen(name) == 0 ||
                strlen(url) == 0)
            {
                request->send(
                    400,
                    "text/plain",
                    "Estação inválida"
                );

                return;
            }
        }

        // --------------------------------------------------
        // Gravar novo stations.json
        // --------------------------------------------------

        File file =
            LittleFS.open(
                "/stations.json",
                "w"
            );

        if (!file)
        {
            Serial.println(
                "[Stations] ERRO: não foi possível abrir stations.json para escrita."
            );

            request->send(
                500,
                "text/plain",
                "Erro ao abrir stations.json"
            );

            return;
        }

        size_t written =
            serializeJson(
                doc,
                file
            );

        file.close();

        if (written == 0)
        {
            Serial.println(
                "[Stations] ERRO: gravação falhou."
            );

            request->send(
                500,
                "text/plain",
                "Erro ao gravar stations.json"
            );

            return;
        }

        Serial.print(
            "[Stations] stations.json gravado: "
        );

        Serial.print(
            written
        );

        Serial.println(
            " bytes."
        );

        // --------------------------------------------------
        // Recarregar imediatamente a lista em RAM
        // --------------------------------------------------

        if (!loadStationsFromLittleFS())
        {
            Serial.println(
                "[Stations] ERRO ao recarregar lista."
            );

            request->send(
                500,
                "text/plain",
                "Lista gravada mas não foi possível carregar"
            );

            return;
        }

        Serial.println(
            "[Stations] Nova lista ativa."
        );

        request->send(
            200,
            "text/plain",
            "OK"
        );
    }
);

// ==========================================================
// Lighting Settings API (GET)
// ==========================================================

server.on("/api/settings/lighting", HTTP_GET,
[](AsyncWebServerRequest *request)
{
    String json = "{";

    json += "\"mode\":" +
            String(prefs.getUInt("ledMode", 0)) + ",";

    json += "\"brightness\":" +
            String(prefs.getUInt("ledBrightness", 75)) + ",";

    json += "\"speed\":" +
            String(prefs.getUInt("ledSpeed", 50)) + ",";

    json += "\"ledBar\":" +
            String(prefs.getUInt("ledBar", 0));

    json += "}";

    request->send(
        200,
        "application/json",
        json
    );
});

// ==========================================================
// Lighting Settings API (POST)
// ==========================================================

server.on("/api/settings/lighting", HTTP_POST,
[](AsyncWebServerRequest *request)
{
    uint8_t mode =
        prefs.getUInt("ledMode", 0);

    uint8_t brightness =
        prefs.getUInt("ledBrightness", 75);

    uint8_t speed =
        prefs.getUInt("ledSpeed", 50);

    uint8_t ledBar =
        prefs.getUInt("ledBar", 0);


    // ------------------------------------------------------
    // Mode
    // ------------------------------------------------------

    if (request->hasParam("mode", true))
    {
        mode =
            request->getParam("mode", true)->value().toInt();

        prefs.putUInt(
            "ledMode",
            mode
        );
    }


    // ------------------------------------------------------
    // Brightness
    // ------------------------------------------------------

    if (request->hasParam("brightness", true))
    {
        brightness =
            request->getParam("brightness", true)->value().toInt();

        prefs.putUInt(
            "ledBrightness",
            brightness
        );
    }


    // ------------------------------------------------------
    // Speed / VU Sensitivity
    // ------------------------------------------------------

    if (request->hasParam("speed", true))
    {
        speed =
            request->getParam("speed", true)->value().toInt();

        prefs.putUInt(
            "ledSpeed",
            speed
        );
    }


    // ------------------------------------------------------
    // LED Bar
    // ------------------------------------------------------

    if (request->hasParam("ledBar", true))
    {
        ledBar =
            request->getParam("ledBar", true)->value().toInt();

        prefs.putUInt(
            "ledBar",
            ledBar
        );
    }


    // ------------------------------------------------------
    // Apply to LedManager
    // ------------------------------------------------------

    ledManager.setMode(
        static_cast<LedMode>(mode)
    );

    uint8_t brightness255 =
    map(brightness, 0, 100, 0, 255);

    ledManager.setBrightness(
    brightness255
    );
    
    ledManager.setSpeed(
        speed
    );

    ledManager.setLedBarEnabled(
    ledBar == 1
    );


    // ------------------------------------------------------
    // Debug
    // ------------------------------------------------------

    Serial.println(
        "[Lighting] Settings Applied"
    );

    Serial.printf(
        "[Lighting] Mode: %u | Brightness: %u | Speed: %u | LED Bar: %u\n",
        mode,
        brightness,
        speed,
        ledBar
    );


    request->send(
        200,
        "text/plain",
        "OK"
    );
});

// ==========================================================
// System API (GET)
// ==========================================================

server.on("/api/system", HTTP_GET,
[](AsyncWebServerRequest *request)
{
    String json = "{";

    // ------------------------------------------------------
    // Device
    // ------------------------------------------------------

    json += "\"board\":\"ESP32-S3 N16R8\",";
    json += "\"firmware\":\"v0.3.0\",";
    json += "\"build\":\"Developer Preview\",";

    json += "\"uptime\":" +
            String(millis()) + ",";

    json += "\"cpu\":" +
            String(getCpuFrequencyMhz()) + ",";

    json += "\"ramFree\":" +
            String(ESP.getFreeHeap()) + ",";

    // ------------------------------------------------------
    // Network
    // ------------------------------------------------------

    json += "\"wifi\":\"" +
            String(WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected") +
            "\",";

    json += "\"ssid\":\"" +
            WiFi.SSID() +
            "\",";

    json += "\"ip\":\"" +
            WiFi.localIP().toString() +
            "\",";

    json += "\"signal\":" +
            String(WiFi.RSSI()) + ",";

    json += "\"mac\":\"" +
            WiFi.macAddress() +
            "\",";

    // ------------------------------------------------------
    // Storage
    // ------------------------------------------------------

    json += "\"flashSize\":" +
            String(ESP.getFlashChipSize()) + ",";

    json += "\"littlefsUsed\":" +
            String(LittleFS.usedBytes()) + ",";

    json += "\"littlefsFree\":" +
            String(
                LittleFS.totalBytes() -
                LittleFS.usedBytes()
            ) + ",";

    // ------------------------------------------------------
    // Preferences
    // ------------------------------------------------------

    json += "\"preferences\":\"OK\",";

    // ------------------------------------------------------
    // Services
    // ------------------------------------------------------

    json += "\"webServer\":\"Running\",";
    json += "\"radio\":\"" +
        String(
            radioServiceOK
                ? "Running"
                : "Error"
        ) +
        "\",";
    json += "\"weather\":\"" +
        String(
            weatherServiceOK
                ? "Running"
                : "Error"
        ) +
        "\",";
    json += "\"markets\":\"" +
        String(
            marketsServiceOK
                ? "Running"
                : "Error"
        ) +
        "\",";
    json += "\"ntp\":\"" +
        String(
            ntpServiceOK
                ? "Synchronized"
                : "Error"
        ) +
        "\"";

    json += "}";

    request->send(
        200,
        "application/json",
        json
    );
});

}

void WebManager::loop()
{
}
