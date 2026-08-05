#include "ScrollManager.h"

extern bool displayNeedsRefresh;

ScrollManager::ScrollManager()
{
}

void ScrollManager::begin(U8G2 *display)
{
    this->display = display;
}

void ScrollManager::setFonts(const uint8_t *primaryFont,
                             const uint8_t *secondaryFont)
{
    this->primaryFont = primaryFont;
    this->secondaryFont = secondaryFont;
}

void ScrollManager::setImmediateScroll(bool enabled)
{
    immediateScroll = enabled;
}

void ScrollManager::setArea(int x, int width)
{
    this->x = x;
    this->width = width;
}

void ScrollManager::setText(const String &text)
{
    if (this->text == text)
        return;

    Serial.print(">>> NOVO TEXTO: ");
    Serial.println(text);

    this->text = text;

    scrollOffset = 0;
    lastScroll = millis();
    pauseStart = millis();

    scrollState = SCROLL_PAUSE_START;
    scrolling = false;
    cycleFinished = false;
}

bool ScrollManager::isScrolling() const
{
    return scrolling;
}

void ScrollManager::draw(int y)
{

    if (text.isEmpty() || display == nullptr || primaryFont == nullptr)
        return;

    display->setFont(primaryFont);
    textWidth = display->getUTF8Width(text.c_str());

    if (textWidth <= width)
    {
        int xpos = x + (width - textWidth) / 2;
        display->drawUTF8(xpos, y, text.c_str());
        scrolling = false;
        return;
    }

    if (secondaryFont != nullptr)
    {
        display->setFont(secondaryFont);

        int smallWidth = display->getUTF8Width(text.c_str());

        if (smallWidth <= width)
        {
            int xpos = x + (width - smallWidth) / 2;
            display->drawUTF8(xpos, y, text.c_str());
            scrolling = false;
            return;
        }

        textWidth = smallWidth;
    }

    scrolling = true;

    switch (scrollState)
    {
    case SCROLL_IDLE:
        scrollState = SCROLL_PAUSE_START;
        pauseStart = millis();
        break;

    case SCROLL_PAUSE_START:
        display->drawUTF8(x, y, text.c_str());

        if (millis() - pauseStart >= SCROLL_PAUSE)
        {
            scrollState = SCROLL_MOVING;
            lastScroll = millis();
        }
        break;

    case SCROLL_MOVING:
        display->drawUTF8(x - scrollOffset, y, text.c_str());

        if (millis() - lastScroll >= SCROLL_SPEED)
        {
            lastScroll = millis();
            scrollOffset++;

            displayNeedsRefresh = true;

            if (scrollOffset >= (textWidth + SCROLL_GAP))
            {
                scrollState = SCROLL_PAUSE_END;
                pauseStart = millis();

                displayNeedsRefresh = true;
            }
        }
        break;

    case SCROLL_PAUSE_END:
        display->drawUTF8(x - scrollOffset, y, text.c_str());

        if (millis() - pauseStart >= SCROLL_PAUSE)
        {
            scrollOffset = 0;
            scrollState = SCROLL_PAUSE_START;
            pauseStart = millis();

            displayNeedsRefresh = true;
        }
        break;
    }
}
