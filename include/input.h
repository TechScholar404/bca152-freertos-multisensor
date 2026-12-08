
#pragma once

#include "display.h"

void initInput();

inline DisplayMode nextDisplayMode(
    DisplayMode mode, bool clockwise = true)
{
    int next = static_cast<int>(mode) + (clockwise ? 1 : -1);

    if (next > static_cast<int>(DisplayMode::MOTION))
        next = static_cast<int>(DisplayMode::TEMPERATURE);

    if (next < static_cast<int>(DisplayMode::TEMPERATURE))
        next = static_cast<int>(DisplayMode::MOTION);

    return static_cast<DisplayMode>(next);
}

inline DisplayMode previousDisplayMode(DisplayMode mode)
{
    return nextDisplayMode(mode, false);
}

void InputTask(void *pvParameters);
