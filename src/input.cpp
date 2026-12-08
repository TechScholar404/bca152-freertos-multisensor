#include "input.h"
#include "rtos_objects.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define ENCODER_CLK GPIO_NUM_18
#define ENCODER_DT GPIO_NUM_19
#define ENCODER_SW GPIO_NUM_23

void initInput()
{
    gpio_config_t encoder_config = {};
    encoder_config.pin_bit_mask =
        (1ULL << ENCODER_CLK) |
        (1ULL << ENCODER_DT) |
        (1ULL << ENCODER_SW);

    encoder_config.mode = GPIO_MODE_INPUT;
    encoder_config.pull_up_en = GPIO_PULLUP_ENABLE;
    encoder_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    encoder_config.intr_type = GPIO_INTR_DISABLE;
    gpio_config(&encoder_config);
}

DisplayMode nextDisplayMode(DisplayMode mode, bool clockwise)
{
    int next = static_cast<int>(mode) + (clockwise ? 1 : -1);
    if (next > static_cast<int>(DisplayMode::MOTION))
        next = static_cast<int>(DisplayMode::TEMPERATURE);
    if (next < static_cast<int>(DisplayMode::TEMPERATURE))
        next = static_cast<int>(DisplayMode::MOTION);
    return static_cast<DisplayMode>(next);
}

void InputTask(void *pvParameters)
{
    int lastCLK = gpio_get_level(ENCODER_CLK);

    for (;;) {
        if (!(xEventGroupGetBits(systemEvents) & EVENT_ACTIVE)) {
            lastCLK = gpio_get_level(ENCODER_CLK);
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }

        int currentCLK = gpio_get_level(ENCODER_CLK);
        int currentDT = gpio_get_level(ENCODER_DT);

        if (currentCLK != lastCLK && currentCLK == 1) {
            currentMode = nextDisplayMode(currentMode.load(), currentDT == 0);
        }

        lastCLK = currentCLK;
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
