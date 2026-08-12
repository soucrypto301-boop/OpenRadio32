#include "StationStorage.h"

#include <LittleFS.h>
#include <ArduinoJson.h>

#include "Stations.h"


Station stations[MAX_STATIONS];
int stationCount = 0;


// ==========================================================
// RAM para manter os textos das estações
// ==========================================================

static char stationNames[MAX_STATIONS][64];
static char stationUrls[MAX_STATIONS][256];


// ==========================================================
// Fallback
// ==========================================================

extern const Station defaultStations[];
extern const int defaultStationCount;


// ==========================================================
// Carregar lista fallback
// ==========================================================

static void loadDefaultStations()
{
    stationCount = 0;

    for (int i = 0;
         i < defaultStationCount && i < MAX_STATIONS;
         i++)
    {
        strncpy(
            stationNames[i],
            defaultStations[i].name,
            sizeof(stationNames[i]) - 1
        );

        stationNames[i][sizeof(stationNames[i]) - 1] = '\0';


        strncpy(
            stationUrls[i],
            defaultStations[i].url,
            sizeof(stationUrls[i]) - 1
        );

        stationUrls[i][sizeof(stationUrls[i]) - 1] = '\0';


        stations[i].name = stationNames[i];
        stations[i].url  = stationUrls[i];

        stationCount++;
    }

    Serial.print("[Stations] Fallback carregado: ");
    Serial.print(stationCount);
    Serial.println(" emissoras.");
}


// ==========================================================
// Carregar stations.json
// ==========================================================

bool loadStationsFromLittleFS()
{
    Serial.println("[Stations] A carregar stations.json...");


    if (!LittleFS.exists("/stations.json"))
    {
        Serial.println(
            "[Stations] ERRO: /stations.json não encontrado."
        );

        loadDefaultStations();

        return false;
    }


    File file = LittleFS.open(
        "/stations.json",
        "r"
    );


    if (!file)
    {
        Serial.println(
            "[Stations] ERRO: não foi possível abrir stations.json."
        );

        loadDefaultStations();

        return false;
    }


    JsonDocument doc;

    DeserializationError error =
        deserializeJson(doc, file);

    file.close();


    if (error)
    {
        Serial.print(
            "[Stations] ERRO JSON: "
        );

        Serial.println(
            error.c_str()
        );

        loadDefaultStations();

        return false;
    }


    JsonArray jsonStations =
        doc["stations"].as<JsonArray>();


    if (jsonStations.isNull())
    {
        Serial.println(
            "[Stations] ERRO: array 'stations' não encontrado."
        );

        loadDefaultStations();

        return false;
    }


    stationCount = 0;


    for (JsonObject station : jsonStations)
    {
        if (stationCount >= MAX_STATIONS)
        {
            Serial.println(
                "[Stations] Limite de 50 emissoras atingido."
            );

            break;
        }


        const char *name =
            station["name"];

        const char *url =
            station["url"];


        if (!name || !url)
        {
            Serial.println(
                "[Stations] ERRO: estação inválida."
            );

            continue;
        }


        strncpy(
            stationNames[stationCount],
            name,
            sizeof(stationNames[stationCount]) - 1
        );

        stationNames[stationCount]
            [sizeof(stationNames[stationCount]) - 1]
            = '\0';


        strncpy(
            stationUrls[stationCount],
            url,
            sizeof(stationUrls[stationCount]) - 1
        );

        stationUrls[stationCount]
            [sizeof(stationUrls[stationCount]) - 1]
            = '\0';


        stations[stationCount].name =
            stationNames[stationCount];

        stations[stationCount].url =
            stationUrls[stationCount];


        Serial.print("[Stations] ");
        Serial.print(stationCount);
        Serial.print(" | ");
        Serial.print(stations[stationCount].name);
        Serial.print(" | ");
        Serial.println(stations[stationCount].url);


        stationCount++;
    }


    if (stationCount == 0)
    {
        Serial.println(
            "[Stations] ERRO: nenhuma emissora válida."
        );

        loadDefaultStations();

        return false;
    }


    Serial.print(
        "[Stations] JSON válido. "
    );

    Serial.print(
        stationCount
    );

    Serial.println(
        " emissoras carregadas."
    );


    return true;
}