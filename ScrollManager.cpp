#include "ScrollManager.h"

ScrollManager::ScrollManager()
{
    textWidth = 0;

    x = 0;
    width = 128;

    primaryFont = nullptr;
    secondaryFont = nullptr;
}

void ScrollManager::setFonts(const uint8_t *primaryFont,
                             const uint8_t *secondaryFont)
{
    this->primaryFont = primaryFont;
    this->secondaryFont = secondaryFont;
}

void ScrollManager::setArea(int x, int width)
{
    this->x = x;
    this->width = width;
}

void ScrollManager::setText(const String &text)
{
    this->text = text;
}

void ScrollManager::begin(U8G2 *display)
{
    this->display = display;
}



void ScrollManager::draw(int y)
{
    if (text.isEmpty() || display == nullptr || primaryFont == nullptr)
        return;

    display->setFont(primaryFont);

    textWidth = display->getUTF8Width(text.c_str());
    Serial.printf("Primary: '%s' = %d px (limit=%d)\n",
              text.c_str(),
              textWidth,
              width);

    if (textWidth <= width)
    {
        int xpos = x + (width - textWidth) / 2;
        display->drawUTF8(xpos, y, text.c_str());
    }

    else
{
    if (secondaryFont != nullptr)
    {
        display->setFont(secondaryFont);

        int smallWidth = display->getUTF8Width(text.c_str());
        Serial.printf("Secondary: '%s' = %d px\n",
              text.c_str(),
              smallWidth);

        if (smallWidth <= width)
        {
            int xpos = x + (width - smallWidth) / 2;
            display->drawUTF8(xpos, y, text.c_str());
        }
        else
        {
            display->drawUTF8(x, y, text.c_str());
        }
    }
    else
    {
        display->drawUTF8(x, y, text.c_str());
    }
}
}