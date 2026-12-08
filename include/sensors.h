#pragma once

struct SensorData {
    float temperature;
    float humidity;
    int lightLevel;
    bool motionDetected;
};

void initSensors();
void SensorTask(void *pvParameters);
