#include "LedManager.h"
#include <math.h>

LedManager::LedManager(uint8_t pin, uint16_t leds)
    : _pin(pin),
      _leds(leds),
      strip(leds, pin, NEO_GRB + NEO_KHZ800)
{
    {
    brightness = 255;
    increasing = false;
    lastBreathUpdate = 0;
    currentState = LED_OFF;
    currentMode = MODE_BREATH;
}
}

void LedManager::begin()
{
    strip.begin();
    strip.clear();
    strip.show();
}

void LedManager::setState(LedState state)
{
    currentState = state;

    switch(state)
    {
        case LED_OFF:
            off();
            break;

        case LED_BOOT:
            red();
            break;

        case LED_WIFI:
            yellow();
            break;

        case LED_CONNECTED:
            blue();
            break;

        case LED_TUNING:
            purple();
            break;

        case LED_PLAYING:
             brightness = 255;
             increasing = false;
             green();
             break;

        case LED_ERROR:
            red();
            break;
    }
}

void LedManager::off()
{
    strip.clear();
    strip.show();
}

void LedManager::setColor(uint8_t r, uint8_t g, uint8_t b)
{
    currentR = r;
    currentG = g;
    currentB = b;

    strip.clear();
    strip.setBrightness(brightness);
    
    for (int i = 0; i < strip.numPixels(); i++)
{
    strip.setPixelColor(i, strip.Color(r, g, b));
}
    strip.show();
}

void LedManager::red()
{
    setColor(255, 0, 0);
}

void LedManager::green()
{
    setColor(0, 255, 0);
}

void LedManager::blue()
{
    setColor(0, 0, 255);
}

void LedManager::yellow()
{
    setColor(255, 180, 0);
}

void LedManager::purple()
{
    setColor(180, 0, 255);
}

void LedManager::white()
{
    setColor(255, 255, 255);
}

void LedManager::update()
{
    if (currentState != LED_PLAYING)
        return;

    const float period = 6000.0f;     // 6 segundos
    const uint8_t minBrightness = 180;
    const uint8_t maxBrightness = 255;

    float angle = (2.0f * PI * (millis() % (uint32_t)period)) / period;

    float wave = (sin(angle) + 1.0f) * 0.5f;

    brightness = minBrightness +
                 wave * (maxBrightness - minBrightness);

    strip.setBrightness(brightness);

for (int i = 0; i < strip.numPixels(); i++)
{
    strip.setPixelColor(i, strip.Color(currentR, currentG, currentB));
}

strip.show();
}

void LedManager::setVU(uint8_t level)
{
    strip.setBrightness(level);

    for (int i = 0; i < strip.numPixels(); i++)
    {
        strip.setPixelColor(i, strip.Color(currentR, currentG, currentB));
    }

    strip.show();
}

void LedManager::setMode(LedMode mode)
{
    currentMode = mode;
}
