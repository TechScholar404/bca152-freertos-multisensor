
#include <stdio.h>
#include "alarm.h"
#include "sensors.h"
#include "rtos_objects.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

#define BUZZER_PIN GPIO_NUM_26

void initAlarm()
{
    ledc_timer_config_t timer = {};
    timer.speed_mode = LEDC_LOW_SPEED_MODE;
    timer.duty_resolution = LEDC_TIMER_10_BIT;
    timer.timer_num = LEDC_TIMER_0;
    timer.freq_hz = 2000;
    timer.clk_cfg = LEDC_AUTO_CLK;
    ledc_timer_config(&timer);

    ledc_channel_config_t ch = {};
    ch.gpio_num = BUZZER_PIN;
    ch.speed_mode = LEDC_LOW_SPEED_MODE;
    ch.channel = LEDC_CHANNEL_0;
    ch.timer_sel = LEDC_TIMER_0;
    ch.duty = 0;
    ledc_channel_config(&ch);
}

static void buzzer_tone(uint32_t freq)
{
    if (freq == 0) {
        ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
    } else {
        ledc_set_freq(LEDC_LOW_SPEED_MODE, LEDC_TIMER_0, freq);
        ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 512);
    }

    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}

void AlarmTask(void *pvParameters)
{
    SensorData sensorData{};

    for (;;) {
        if (xQueueReceive(alarmQueue, &sensorData, portMAX_DELAY) == pdTRUE) {
            AlarmState state = evaluateTemperature(sensorData.temperature);

            if (state == AlarmState::NORMAL)
                xEventGroupClearBits(systemEvents, EVENT_ALARM);
            else
                xEventGroupSetBits(systemEvents, EVENT_ALARM);

            if (!(xEventGroupGetBits(systemEvents) & EVENT_ACTIVE)) {
                buzzer_tone(0);
                continue;
            }

            const char *alarmLabel = "NORMAL";
            uint32_t frequency = 0;

            switch (state) {
                case AlarmState::NORMAL:
                    break;
                case AlarmState::LOW_TEMPERATURE:
                    alarmLabel = "LOW TEMPERATURE";
                    frequency = 1000;
                    break;
                case AlarmState::HIGH_TEMPERATURE:
                    alarmLabel = "HIGH TEMPERATURE";
                    frequency = 3000;
                    break;
            }

            xSemaphoreTake(serialMutex, portMAX_DELAY);
            printf("Alarm Data: Temperature %.2f C\n",
                sensorData.temperature);
            printf("Alarm State: %s\n", alarmLabel);
            xSemaphoreGive(serialMutex);
            buzzer_tone(frequency);
        }
    }
}
