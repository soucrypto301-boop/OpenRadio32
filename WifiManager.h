#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

class WifiManager
{
public:

    bool begin();

    void loop();

    bool isConfigured() const;
    bool isConnected() const;
    String getAPName() const;

private:

    bool loadCredentials();
    bool connectToWiFi();

    void startAccessPoint();
    void setupConfigServer();

    String apName;
    bool configMode = false;
    bool credentialsSaved = false;
};

extern WifiManager wifiManager;

#endif