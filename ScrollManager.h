#pragma once

#include <Arduino.h>
#include <U8g2lib.h>



class ScrollManager
{
public:
    ScrollManager();

    void setText(const String &text);
    void begin(U8G2 *display);
    void draw(int y);
    void setArea(int x, int width);
    void setFonts(const uint8_t *primaryFont,
              const uint8_t *secondaryFont = nullptr);

private:
    String text;
    U8G2 *display;
    
    int textWidth;
    
    
    int x;
    int width;

    const uint8_t *primaryFont;
    const uint8_t *secondaryFont;
};