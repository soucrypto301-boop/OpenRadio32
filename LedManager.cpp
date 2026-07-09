#include "LedManager.h"

LedManager::LedManager(uint8_t pin, uint16_t leds)
    : _pin(pin),
      _leds(leds),
      strip(leds, pin, NEO_GRB + NEO_KHZ800)
{
}

void LedManager::begin()
{
    strip.begin();
    strip.clear();
    strip.show();
}

void LedManager::setState(LedState state)
{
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
void LedManager::red()
{
    strip.clear();
    strip.setPixelColor(0, strip.Color(255, 0, 0));
    strip.show();
}
void LedManager::green()
{
    strip.clear();
    strip.setPixelColor(0, strip.Color(0, 255, 0));
    strip.show();
}

void LedManager::blue()
{
    strip.clear();
    strip.setPixelColor(0, strip.Color(0, 0, 255));
    strip.show();
}

void LedManager::yellow()
{
    strip.clear();
    strip.setPixelColor(0, strip.Color(255, 180, 0));
    strip.show();
}

void LedManager::purple()
{
    strip.clear();
    strip.setPixelColor(0, strip.Color(180, 0, 255));
    strip.show();
}

void LedManager::white()
{
    strip.clear();
    strip.setPixelColor(0, strip.Color(255, 255, 255));
    strip.show();
}