#include <stdio.h>
#include "motion.h"
#include "system_state.h"
#include "rtos_objects.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define PIR_PIN GPIO_NUM_27

void initMotion()
{
    gpio_config_t pir_config = {};
    pir_config.pin_bit_mask = (1ULL << PIR_PIN);
    pir_config.mode = GPIO_MODE_INPUT;
    pir_config.pull_up_en = GPIO_PULLUP_DISABLE;
    pir_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    pir_config.intr_type = GPIO_INTR_DISABLE;
    gpio_config(&pir_config);
}

void MotionTask(void *pvParameters)
{
    TickType_t lastMotionTime = xTaskGetTickCount();
    bool motionActive = false;

    for (;;) {
        int motion = gpio_get_level(PIR_PIN);

        if (motion == 1) {
            const SystemState nextState = evaluateSystemState(
                (xEventGroupGetBits(systemEvents) & EVENT_ACTIVE)
                    ? SystemState::ACTIVE : SystemState::INACTIVE,
                true, 0, pdMS_TO_TICKS(15000));
            if (nextState == SystemState::ACTIVE)
                xEventGroupSetBits(systemEvents, EVENT_MOTION | EVENT_ACTIVE);
            lastMotionTime = xTaskGetTickCount();

            if (!motionActive) {
                xSemaphoreTake(serialMutex, portMAX_DELAY);
                printf("Motion detected - ACTIVE\n");
                xSemaphoreGive(serialMutex);
                motionActive = true;
            }
        } else {
            xEventGroupClearBits(systemEvents, EVENT_MOTION);

            if (motionActive) {
                motionActive = false;
                lastMotionTime = xTaskGetTickCount();
            }

            const SystemState currentState =
                (xEventGroupGetBits(systemEvents) & EVENT_ACTIVE)
                    ? SystemState::ACTIVE : SystemState::INACTIVE;
            const SystemState nextState = evaluateSystemState(
                currentState, false,
                xTaskGetTickCount() - lastMotionTime,
                pdMS_TO_TICKS(15000));

            if (currentState == SystemState::ACTIVE &&
                nextState == SystemState::INACTIVE) {

                xSemaphoreTake(serialMutex, portMAX_DELAY);
                printf("No motion for 15 seconds - INACTIVE\n");
                xSemaphoreGive(serialMutex);
                xEventGroupClearBits(systemEvents, EVENT_ACTIVE);
            }
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
