#include "WebManager.h"
#include <LittleFS.h>
#include <WiFi.h>
#include "Stations.h"

extern String stationName;
extern String artist;
extern String song;

extern int selectedStation;
void connectStation();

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
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
    {
        request->send(LittleFS, "/index.html", "text/html");
    });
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
            connectStation();
            break;
        }
    }
}

        request->send(200, "text/plain", "OK");
    });
}

void WebManager::loop()
{
}