#pragma once

#include <ESPAsyncWebServer.h>

class WebManager
{
public:
    void begin();
    void loop();

    String getAPName() const;

private:
    AsyncWebServer server{80};

    void setupPages();
    void setupApi();
};

extern WebManager webManager;