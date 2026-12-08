
#include <stdio.h>
#include "display.h"
#include "sensors.h"
#include "rtos_objects.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/i2c.h"
#include "ssd1306.h"

#define I2C_MASTER_NUM I2C_NUM_0
#define I2C_MASTER_SDA_IO GPIO_NUM_21
#define I2C_MASTER_SCL_IO GPIO_NUM_22
#define I2C_MASTER_FREQ_HZ 100000
#define OLED_ADDRESS 0x3C

static ssd1306_handle_t oled;

bool initDisplay()
{
    i2c_config_t i2c_config = {};
    i2c_config.mode = I2C_MODE_MASTER;
    i2c_config.sda_io_num = I2C_MASTER_SDA_IO;
    i2c_config.scl_io_num = I2C_MASTER_SCL_IO;
    i2c_config.sda_pullup_en = GPIO_PULLUP_ENABLE;
    i2c_config.scl_pullup_en = GPIO_PULLUP_ENABLE;
    i2c_config.master.clk_speed = I2C_MASTER_FREQ_HZ;
    i2c_config.clk_flags = 0;

    i2c_param_config(I2C_MASTER_NUM, &i2c_config);
    i2c_driver_install(I2C_MASTER_NUM, i2c_config.mode, 0, 0, 0);

    oled = ssd1306_create(I2C_MASTER_NUM, OLED_ADDRESS);

    if (oled == NULL) {
        printf("Failed to initialize OLED\n");
        return false;
    }

    ssd1306_clear_screen(oled, 0x00);
    ssd1306_refresh_gram(oled);
    return true;
}

void DisplayTask(void *pvParameters)
{
    SensorData sensorData{};

    for (;;) {
        if (xQueueReceive(displayQueue, &sensorData, portMAX_DELAY) == pdTRUE) {
            EventBits_t bits = xEventGroupGetBits(systemEvents);

            if (!(bits & EVENT_ACTIVE)) {
                ssd1306_clear_screen(oled, 0x00);
                ssd1306_refresh_gram(oled);
                continue;
            }

            char line[32];
            ssd1306_clear_screen(oled, 0x00);

            switch (currentMode.load()) {
                case DisplayMode::TEMPERATURE:
                    ssd1306_draw_string(oled, 0, 0,
                        reinterpret_cast<const uint8_t *>("TEMPERATURE"), 16, 1);
                    snprintf(line, sizeof(line), "%.1f C",
                        sensorData.temperature);
                    ssd1306_draw_string(oled, 0, 24,
                        reinterpret_cast<const uint8_t *>(line), 16, 1);
                    break;

                case DisplayMode::HUMIDITY:
                    ssd1306_draw_string(oled, 0, 0,
                        reinterpret_cast<const uint8_t *>("HUMIDITY"), 16, 1);
                    snprintf(line, sizeof(line), "%.1f%%",
                        sensorData.humidity);
                    ssd1306_draw_string(oled, 0, 24,
                        reinterpret_cast<const uint8_t *>(line), 16, 1);
                    break;

                case DisplayMode::LIGHT:
                    ssd1306_draw_string(oled, 0, 0,
                        reinterpret_cast<const uint8_t *>("LIGHT"), 16, 1);
                    snprintf(line, sizeof(line), "%d%%",
                        sensorData.lightLevel);
                    ssd1306_draw_string(oled, 0, 24,
                        reinterpret_cast<const uint8_t *>(line), 16, 1);
                    break;

                case DisplayMode::MOTION:
                    ssd1306_draw_string(oled, 0, 0,
                        reinterpret_cast<const uint8_t *>("MOTION"), 16, 1);
                    ssd1306_draw_string(oled, 0, 24,
                        reinterpret_cast<const uint8_t *>((bits & EVENT_MOTION)
                            ? "DETECTED" : "NO MOTION"), 16, 1);
                    break;
            }

            if (bits & EVENT_ALARM)
                ssd1306_draw_string(oled, 0, 48,
                    reinterpret_cast<const uint8_t *>("ALARM"), 16, 1);

            ssd1306_refresh_gram(oled);
        }
    }
}
