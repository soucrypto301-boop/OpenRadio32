#ifndef LEDMANAGER_H
#define LEDMANAGER_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

enum LedState
{
    LED_OFF,
    LED_BOOT,
    LED_WIFI,
    LED_CONNECTED,
    LED_TUNING,
    LED_PLAYING,
    LED_ERROR
};

class LedManager
{
public:
    LedManager(uint8_t pin, uint16_t leds);

    void begin();

    void setState(LedState state);

    void off();
    void red();
    void green();
    void blue();
    void yellow();
    void purple();
    void white();

private:
    uint8_t _pin;
    uint16_t _leds;

    Adafruit_NeoPixel strip;
};

#endif