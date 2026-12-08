#pragma once

#include <atomic>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/event_groups.h"
#include "freertos/semphr.h"
#include "display.h"

#define EVENT_ACTIVE BIT0
#define EVENT_MOTION BIT1
#define EVENT_ALARM BIT2

extern std::atomic<DisplayMode> currentMode;
extern EventGroupHandle_t systemEvents;
extern SemaphoreHandle_t serialMutex;
extern QueueHandle_t displayQueue, alarmQueue;

bool initRtosObjects();
