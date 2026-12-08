#include <stdio.h>
#include "rtos_objects.h"
#include "sensors.h"

std::atomic<DisplayMode> currentMode{DisplayMode::TEMPERATURE};
EventGroupHandle_t systemEvents;
SemaphoreHandle_t serialMutex;
QueueHandle_t displayQueue, alarmQueue;

bool initRtosObjects()
{
    displayQueue = xQueueCreate(5, sizeof(SensorData));
    alarmQueue = xQueueCreate(5, sizeof(SensorData));

    if (displayQueue == NULL || alarmQueue == NULL) {
        printf("Failed to create sensor queues\n");
        return false;
    }

    systemEvents = xEventGroupCreate();
    if (systemEvents == NULL) {
        printf("Failed to create event group\n");
        return false;
    }
    xEventGroupSetBits(systemEvents, EVENT_ACTIVE);

    serialMutex = xSemaphoreCreateMutex();
    if (serialMutex == NULL) {
        printf("Failed to create serial mutex\n");
        return false;
    }
    return true;
}
