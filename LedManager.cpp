#include "LedManager.h"
#include <math.h>

LedManager::LedManager(uint8_t pin, uint16_t leds)
    : _pin(pin),
      _leds(leds),
      strip(leds, pin, NEO_GRB + NEO_KHZ800)
{
    {
    brightness = 255;

userBrightness = 255;

speed = 50;

vuSensitivity = 50;

increasing = false;

lastBreathUpdate = 0;

currentState = LED_OFF;

currentMode = MODE_OFF;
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
    switch (currentMode)
    {
        case MODE_OFF:
        {
            return;
        }

        case MODE_FIXED:
        {
            strip.setBrightness(userBrightness);
            strip.show();
            return;
        }

        case MODE_BREATH:
        {
            unsigned long now = millis();

            uint16_t interval =
                map(speed, 0, 100, 40, 5);

            if (now - lastBreathUpdate < interval)
                return;

            lastBreathUpdate = now;

            if (increasing)
            {
                if (brightness < userBrightness)
                    brightness++;
                else
                    increasing = false;
            }
            else
            {
                if (brightness > 0)
                    brightness--;
                else
                    increasing = true;
            }

            strip.setBrightness(brightness);

            for (int i = 0; i < strip.numPixels(); i++)
            {
                strip.setPixelColor(
                    i,
                    strip.Color(
                        currentR,
                        currentG,
                        currentB
                    )
                );
            }

            strip.show();

            return;
        }

        case MODE_VU:
        {
            return;
        }
    }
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

    switch (currentMode)
    {
        case MODE_OFF:

            off();

            break;

        case MODE_FIXED:

            strip.setBrightness(userBrightness);

            strip.show();

            break;

        case MODE_BREATH:

            brightness = userBrightness;

            lastBreathUpdate = millis();

            break;

        case MODE_VU:

            strip.setBrightness(userBrightness);

            strip.show();

            break;
    }
}

void LedManager::setBrightness(uint8_t value)
{
    userBrightness = value;

    strip.setBrightness(userBrightness);

    strip.show();
}

void LedManager::setSpeed(uint8_t value)
{
    speed = value;
}