#include "WebManager.h"
#include <LittleFS.h>

WebManager webManager;

void WebManager::begin()
{
if (!LittleFS.begin(false))
{
    Serial.println("[LittleFS] Erro ao montar.");
    return;
}

Serial.println("[LittleFS] OK");

if (LittleFS.exists("/index.html"))
{
    Serial.println("[LittleFS] index.html encontrado");
}
else
{
    Serial.println("[LittleFS] index.html NÃO encontrado");
}

server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
{
    request->send(LittleFS, "/index.html", "text/html");
});

server.begin();
}

void WebManager::loop()
{
}