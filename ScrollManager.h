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

private:
    String text;
    U8G2 *display;
    int textWidth;
};