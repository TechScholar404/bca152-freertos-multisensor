#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sensors.h"
#include "display.h"
#include "input.h"
#include "alarm.h"
#include "motion.h"
#include "rtos_objects.h"

extern "C" void app_main(void)
{
    printf("BCA152 FreeRTOS Multisensor\n");
    printf("System starting...\n");

    initInput();
    initMotion();
    initAlarm();
    initSensors();
    if (!initDisplay()) return;
    if (!initRtosObjects()) return;

    xTaskCreate(SensorTask, "SensorTask", 4096, NULL, 2, NULL);
    xTaskCreate(DisplayTask, "DisplayTask", 4096, NULL, 1, NULL);
    xTaskCreate(AlarmTask, "AlarmTask", 4096, NULL, 2, NULL);
    xTaskCreate(InputTask, "InputTask", 4096, NULL, 3, NULL);
    xTaskCreate(MotionTask, "MotionTask", 4096, NULL, 3, NULL);
}
