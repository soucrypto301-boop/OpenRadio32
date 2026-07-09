#include "ScrollManager.h"

ScrollManager::ScrollManager()
{
  textWidth = 0;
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
  if (text.isEmpty())
        return;
}