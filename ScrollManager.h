#pragma once

#include <Arduino.h>
#include <U8g2lib.h>

enum ScrollState
{
    SCROLL_IDLE,
    SCROLL_PAUSE_START,
    SCROLL_MOVING,
    SCROLL_PAUSE_END
};

class ScrollManager
{
public:
    ScrollManager();

    void begin(U8G2 *display);
    void setText(const String &text);
    void draw(int y);
    void setArea(int x, int width);
    void setImmediateScroll(bool enabled);
    void setFonts(const uint8_t *primaryFont,
                  const uint8_t *secondaryFont = nullptr);

    bool isScrolling() const;
    bool cycleCompleted();

    

private:
    String text;
    U8G2 *display = nullptr;

    int textWidth = 0;
    int x = 0;
    int width = 128;

    const uint8_t *primaryFont = nullptr;
    const uint8_t *secondaryFont = nullptr;

    int scrollOffset = 0;
    unsigned long lastScroll = 0;
    unsigned long pauseStart = 0;
    ScrollState scrollState = SCROLL_IDLE;
    bool scrolling = false;
    bool cycleFinished = false;
    bool immediateScroll = false;

    static constexpr int SCROLL_GAP = 20;
    static constexpr unsigned long SCROLL_SPEED = 18;
    static constexpr unsigned long SCROLL_PAUSE = 2000;
};
