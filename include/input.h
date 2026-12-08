#pragma once

#include "display.h"

void initInput();
DisplayMode nextDisplayMode(DisplayMode mode, bool clockwise);
void InputTask(void *pvParameters);
