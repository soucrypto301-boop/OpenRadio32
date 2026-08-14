#include "LedManager.h"
#include <math.h>

LedManager::LedManager(uint8_t pin, uint16_t leds)
    : _pin(pin),
      _leds(leds),
      strip(leds, pin, NEO_GRB + NEO_KHZ800),
      ledBar(LED_BAR_COUNT, LED_BAR_PIN, NEO_GRB + NEO_KHZ800)
{
    brightness = 255;

    userBrightness = 255;

    speed = 50;

    vuSensitivity = 50;

    ledBarEnabled = false;

    increasing = false;

    lastBreathUpdate = 0;

    currentState = LED_OFF;

    currentMode = MODE_OFF;
}

void LedManager::begin()
{
    // RGB da placa - GPIO 48
    strip.begin();
    strip.clear();
    strip.show();

    // LED Bar - GPIO 4
    ledBar.begin();
    ledBar.clear();
    ledBar.show();
}

void LedManager::setState(LedState state)
{
    currentState = state;

    // ------------------------------------------------------
    // OFF
    // ------------------------------------------------------

    if (currentMode == MODE_OFF)
    {
        off();
        return;
    }


    // ------------------------------------------------------
    // BREATHING
    // ------------------------------------------------------

    if (currentMode == MODE_BREATH)
    {
        // O modo Breathing controla o RGB.
        // O estado do rádio não altera a cor.
        return;
    }


    // ------------------------------------------------------
    // VU METER
    // ------------------------------------------------------

    if (currentMode == MODE_VU)
    {
        // O modo VU controla o RGB.
        // O estado do rádio não altera a cor.
        return;
    }


    // ------------------------------------------------------
    // RADIO STATUS
    // ------------------------------------------------------

    switch (state)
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
    // RGB da placa - GPIO 48
    strip.clear();
    strip.show();

    // LED Bar - GPIO 4
    ledBar.clear();
    ledBar.show();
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
    // O modo Breathing mantém sempre a sua própria cor.
    // Chamadas externas a green() não podem sobrescrevê-la.
    if (currentMode == MODE_BREATH)
    {
        currentR = 32;
        currentG = 224;
        currentB = 192;
        return;
    }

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

        case MODE_RADIO_STATUS:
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
    // Só aceita VU quando o modo VU está ativo
    if (currentMode != MODE_VU)
        return;

    // --------------------------------------------------
    // Aplicar sensibilidade VU
    // --------------------------------------------------

    uint16_t sensitiveLevel =
        ((uint16_t)level * vuSensitivity) / 50;

    if (sensitiveLevel > 255)
        sensitiveLevel = 255;

        // Serial.printf("[VU] level=%d sensitive=%d\n", level, sensitiveLevel);

    // --------------------------------------------------
    // Aplicar brilho definido pelo utilizador
    // --------------------------------------------------

    uint16_t vuBrightness =
        (sensitiveLevel * userBrightness) / 255;

    // --------------------------------------------------
    // Definir cor conforme o nível VU
    // --------------------------------------------------

    uint8_t r;
    uint8_t g;
    uint8_t b;

    if (sensitiveLevel < 179)
{
    r = 0;
    g = 255;
    b = 0;
}
else if (sensitiveLevel < 230)
{
    r = 255;
    g = 180;
    b = 0;
}
else
{
    r = 255;
    g = 0;
    b = 0;
}

    // ==================================================
    // RGB DA PLACA - GPIO 48
    // ==================================================

    strip.setBrightness(
        (uint8_t)vuBrightness
    );

    for (int i = 0; i < strip.numPixels(); i++)
    {
        strip.setPixelColor(
            i,
            strip.Color(r, g, b)
        );
    }

    strip.show();

    // ==================================================
    // LED BAR - GPIO 4
    // ==================================================

    if (ledBarEnabled)
    {
        ledBar.setBrightness(
            (uint8_t)vuBrightness
        );

        for (int i = 0; i < ledBar.numPixels(); i++)
        {
            ledBar.setPixelColor(
                i,
                ledBar.Color(r, g, b)
            );
        }

        ledBar.show();
    }
}

void LedManager::setMode(LedMode mode)
{
    currentMode = mode;

    switch (currentMode)
    {
        // --------------------------------------------------
        // RADIO STATUS
        // --------------------------------------------------

        case MODE_RADIO_STATUS:
        {
            // Reaplica imediatamente o estado atual do rádio.
            setState(currentState);

            return;
        }


        // --------------------------------------------------
        // BREATHING
        // --------------------------------------------------

        case MODE_BREATH:
        {
            // Cor do efeito Breathing: verde-água
            currentR = 32;
            currentG = 224;
            currentB = 192;

            brightness = userBrightness;

            increasing = false;

            lastBreathUpdate = millis();

            return;
        }


        // --------------------------------------------------
        // VU METER
        // --------------------------------------------------

        case MODE_VU:
        {
            strip.setBrightness(userBrightness);

            strip.show();

            return;
        }


        // --------------------------------------------------
        // OFF
        // --------------------------------------------------

        case MODE_OFF:
        {
            off();

            return;
        }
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
    vuSensitivity = value;
}

// ==========================================================
// LED Bar
// ==========================================================

void LedManager::setLedBarEnabled(bool enabled)
{
    ledBarEnabled = enabled;

    Serial.printf(
        "[LED BAR] %s\n",
        ledBarEnabled ? "ON" : "OFF"
    );
}