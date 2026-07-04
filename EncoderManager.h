#ifndef ENCODERMANAGER_H
#define ENCODERMANAGER_H

#include <ESP32Encoder.h>
#include <Arduino.h>

class EncoderManager
{
public:
    void begin(int pinA, int pinB, int pinKey);

    int read();          // +1, -1 ou 0

    bool pressed();      // true apenas uma vez por clique

private:

    ESP32Encoder encoder;

    long lastCount = 0;

    int keyPin;

    bool lastKey;

    unsigned long lastStep = 0;
};

#endif