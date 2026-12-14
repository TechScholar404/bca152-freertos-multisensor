#pragma once

enum class DisplayMode {
    TEMPERATURE,
    HUMIDITY,
    LIGHT,
    MOTION
};

bool initDisplay();
void DisplayTask(void *pvParameters);