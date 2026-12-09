#include <cstdio>
#include "input.h"
#include "rtos_objects.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/pulse_cnt.h"
#include "esp_err.h"

#define ENCODER_CLK GPIO_NUM_18
#define ENCODER_DT GPIO_NUM_19
#define ENCODER_SW GPIO_NUM_23

static pcnt_unit_handle_t encoderUnit = nullptr;

void initInput()
{
    gpio_config_t encoderConfig{};

    encoderConfig.pin_bit_mask =
        (1ULL << ENCODER_CLK) |
        (1ULL << ENCODER_DT) |
        (1ULL << ENCODER_SW);

    encoderConfig.mode = GPIO_MODE_INPUT;
    encoderConfig.pull_up_en = GPIO_PULLUP_ENABLE;
    encoderConfig.pull_down_en = GPIO_PULLDOWN_DISABLE;
    encoderConfig.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&encoderConfig));

    pcnt_unit_config_t unitConfig{};
    unitConfig.high_limit = 30000;
    unitConfig.low_limit = -30000;
    unitConfig.flags.accum_count = true;

    ESP_ERROR_CHECK(
        pcnt_new_unit(&unitConfig, &encoderUnit));

    pcnt_chan_config_t channelConfig{};
    channelConfig.edge_gpio_num = ENCODER_CLK;
    channelConfig.level_gpio_num = ENCODER_DT;

    pcnt_channel_handle_t channel = nullptr;

    ESP_ERROR_CHECK(
        pcnt_new_channel(
            encoderUnit, &channelConfig, &channel));

    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(
        channel,
        PCNT_CHANNEL_EDGE_ACTION_HOLD,
        PCNT_CHANNEL_EDGE_ACTION_INCREASE));

    ESP_ERROR_CHECK(pcnt_channel_set_level_action(
        channel,
        PCNT_CHANNEL_LEVEL_ACTION_KEEP,
        PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

    ESP_ERROR_CHECK(
        pcnt_unit_add_watch_point(encoderUnit, 30000));

    ESP_ERROR_CHECK(
        pcnt_unit_add_watch_point(encoderUnit, -30000));

    ESP_ERROR_CHECK(pcnt_unit_enable(encoderUnit));
}

void InputTask(void *pvParameters)
{
    (void)pvParameters;

    const char *modeNames[] = {
        "TEMPERATURE",
        "HUMIDITY",
        "LIGHT",
        "MOTION"
    };

    ESP_ERROR_CHECK(pcnt_unit_clear_count(encoderUnit));
    ESP_ERROR_CHECK(pcnt_unit_start(encoderUnit));

    int lastCount = 0;

    for (;;) {
        int count = 0;

        ESP_ERROR_CHECK(
            pcnt_unit_get_count(encoderUnit, &count));

        int difference = count - lastCount;
        lastCount = count;

        if (xEventGroupGetBits(systemEvents) & EVENT_ACTIVE) {
            while (difference != 0) {
                bool clockwise = difference > 0;

                DisplayMode mode = currentMode.load();

                mode = clockwise
                    ? nextDisplayMode(mode)
                    : previousDisplayMode(mode);

                currentMode = mode;

                xSemaphoreTake(serialMutex, portMAX_DELAY);

                printf("Encoder: %s\n",
                       clockwise
                       ? "CLOCKWISE"
                       : "COUNTERCLOCKWISE");

                printf("Display Mode: %s\n",
                       modeNames[static_cast<int>(mode)]);

                xSemaphoreGive(serialMutex);

                difference += clockwise ? -1 : 1;
            }
        }
             // vTaskDelay(pdMS_TO_TICKS(20));
             
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}