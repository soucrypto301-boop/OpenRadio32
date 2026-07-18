#pragma once

#include <ESPAsyncWebServer.h>

class WebManager
{
public:
    void begin();
    void loop();

private:
    AsyncWebServer server{80};
};

extern WebManager webManager;