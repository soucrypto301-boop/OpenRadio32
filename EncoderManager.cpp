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

    // Deteta o momento em que o botão é premido
    if (state == LOW && !buttonPressed)
    {
        buttonPressed = true;

        if (clickPending)
        {
            // Segundo clique dentro do tempo
            if (millis() - clickStart < 300)
            {
                doubleClickDetected = true;
                clickPending = false;
            }
        }
        else
        {
            // Primeiro clique
            clickPending = true;
            clickStart = millis();
        }
    }

    // Botão libertado
    if (state == HIGH)
    {
        buttonPressed = false;
    }

    // Passaram 300 ms e não houve segundo clique
    if (clickPending && (millis() - clickStart >= 300))
    {
        clickPending = false;
        return true;
    }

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