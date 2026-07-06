#include "EncoderManager.h"
#include <Arduino.h>

void EncoderManager::begin(int pinA, int pinB, int pinKey)
{
    this->keyPin = pinKey;

    pinMode(keyPin, INPUT_PULLUP);
    
    lastKey = HIGH;

    ESP32Encoder::useInternalWeakPullResistors = puType::up;

    encoder.attachSingleEdge(pinA, pinB);

    encoder.clearCount();

    lastCount = 0;

    lastStep = millis();
}

int EncoderManager::read()
{
    long count = encoder.getCount();

    if (count == lastCount)
        return 0;

    // Filtro anti-bounce
    if (millis() - lastStep < 25)
    {
        lastCount = count;
        return 0;
    }

    lastStep = millis();

    int dir = (count > lastCount) ? 1 : -1;

    lastCount = count;

    return dir;
}

bool EncoderManager::pressed()
{
    bool state = digitalRead(keyPin);

    if (lastKey == HIGH && state == LOW)
    {
        unsigned long now = millis();

        if (now - lastClickTime < 350)
        {
            doubleClickDetected = true;
        }

        lastClickTime = now;

        lastKey = state;

        return true;
    }

    lastKey = state;

    return false;
}

bool EncoderManager::doublePressed()
{
    if (doubleClickDetected)
    {
        doubleClickDetected = false;
        return true;
    }

    return false;
}