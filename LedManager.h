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
    LED_VU,
    LED_ERROR
};

enum LedMode
{
    MODE_OFF,
    MODE_FIXED,
    MODE_BREATH,
    MODE_VU
};

class LedManager
{
public:
    LedManager(uint8_t pin, uint16_t leds);

    void begin();

    void setState(LedState state);

    void update();

    void setVU(uint8_t level); 

    void off();
    void red();
    void green();
    void blue();
    void yellow();
    void purple();
    void white();

    void setMode(LedMode mode);
    
    void setBrightness(uint8_t value);

    void setSpeed(uint8_t value);

private:
    uint8_t _pin;
    uint16_t _leds;

    Adafruit_NeoPixel strip;

    uint8_t brightness;
    bool increasing;
    unsigned long lastBreathUpdate;

    uint8_t userBrightness;

    uint8_t speed;

    uint8_t vuSensitivity;

    uint8_t currentR;
    uint8_t currentG;
    uint8_t currentB;

    LedMode currentMode;
    LedState currentState;

    void setColor(uint8_t r, uint8_t g, uint8_t b);    
};

#endif