#include <cstdio>
#include <cstdint>
#include <cstring>
#include "display.h"
#include "sensors.h"
#include "rtos_objects.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_ssd1306.h"

static constexpr int WIDTH = 128, HEIGHT = 64;
static esp_lcd_panel_handle_t oled = nullptr;
static uint8_t frame[WIDTH * HEIGHT / 8]{};

// Five-column monochrome glyphs, doubled to 10 x 14 pixels.
static constexpr char glyphChars[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ .-%";
static constexpr uint8_t glyphs[][5] = {
    {0x3E,0x51,0x49,0x45,0x3E}, {0x00,0x42,0x7F,0x40,0x00},
    {0x42,0x61,0x51,0x49,0x46}, {0x21,0x41,0x45,0x4B,0x31},
    {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39},
    {0x3C,0x4A,0x49,0x49,0x30}, {0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36}, {0x06,0x49,0x49,0x29,0x1E},
    {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36},
    {0x3E,0x41,0x41,0x41,0x22}, {0x7F,0x41,0x41,0x22,0x1C},
    {0x7F,0x49,0x49,0x49,0x41}, {0x7F,0x09,0x09,0x09,0x01},
    {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,0x08,0x08,0x08,0x7F},
    {0x00,0x41,0x7F,0x41,0x00}, {0x20,0x40,0x41,0x3F,0x01},
    {0x7F,0x08,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
    {0x7F,0x02,0x0C,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F},
    {0x3E,0x41,0x41,0x41,0x3E}, {0x7F,0x09,0x09,0x09,0x06},
    {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01},
    {0x3F,0x40,0x40,0x40,0x3F}, {0x1F,0x20,0x40,0x20,0x1F},
    {0x3F,0x40,0x38,0x40,0x3F}, {0x63,0x14,0x08,0x14,0x63},
    {0x07,0x08,0x70,0x08,0x07}, {0x61,0x51,0x49,0x45,0x43},
    {0,0,0,0,0}, {0,0x60,0x60,0,0}, {8,8,8,8,8},
    {0x23,0x13,0x08,0x64,0x62}
};
static_assert(sizeof(glyphs) / sizeof(glyphs[0]) == sizeof(glyphChars) - 1);

static void drawText(int y, const char *text)
{
    int x = 0;
    for (; *text && x + 10 <= WIDTH; ++text, x += 11) {
        char ch = *text;
        if (ch >= 'a' && ch <= 'z') ch -= 'a' - 'A';
        const char *match = std::strchr(glyphChars, ch);
        if (!match) continue;
        const uint8_t *glyph = glyphs[match - glyphChars];

        for (int col = 0; col < 5; ++col) {
            for (int row = 0; row < 7; ++row) {
                if (!(glyph[col] & (1U << row))) continue;
                for (int dy = 0; dy < 2; ++dy) {
                    int py = y + row * 2 + dy;
                    for (int dx = 0; dx < 2; ++dx) {
                        int px = x + col * 2 + dx;
                        if (py >= 0 && py < HEIGHT)
                            frame[(py / 8) * WIDTH + px] |= 1U << (py % 8);
                    }
                }
            }
        }
    }
}

static bool displayOk(esp_err_t result)
{
    if (result == ESP_OK) return true;
    printf("OLED error: %s\n", esp_err_to_name(result));
    return false;
}

bool initDisplay()
{
    i2c_master_bus_config_t busConfig{};
    busConfig.i2c_port = I2C_NUM_0;
    busConfig.sda_io_num = GPIO_NUM_21;
    busConfig.scl_io_num = GPIO_NUM_22;
    busConfig.clk_source = I2C_CLK_SRC_DEFAULT;
    busConfig.glitch_ignore_cnt = 7;
    busConfig.flags.enable_internal_pullup = true;

    i2c_master_bus_handle_t bus = nullptr;
    if (!displayOk(i2c_new_master_bus(&busConfig, &bus))) return false;
    if (!displayOk(i2c_master_probe(bus, 0x3C, 100))) return false;

    esp_lcd_panel_io_i2c_config_t ioConfig{};
    ioConfig.dev_addr = 0x3C;
    ioConfig.scl_speed_hz = 100000;
    ioConfig.transaction_timeout_ms = 1000;
    ioConfig.control_phase_bytes = 1;
    ioConfig.dc_bit_offset = 6;
    ioConfig.lcd_cmd_bits = 8;
    ioConfig.lcd_param_bits = 8;

    esp_lcd_panel_io_handle_t io = nullptr;
    if (!displayOk(esp_lcd_new_panel_io_i2c(bus, &ioConfig, &io))) return false;

    esp_lcd_panel_dev_config_t panelConfig{};
    panelConfig.reset_gpio_num = GPIO_NUM_NC;
    panelConfig.bits_per_pixel = 1;

    if (!displayOk(esp_lcd_new_panel_ssd1306(io, &panelConfig, &oled))) return false;
    if (!displayOk(esp_lcd_panel_reset(oled))) return false;
    if (!displayOk(esp_lcd_panel_init(oled))) return false;
    if (!displayOk(esp_lcd_panel_mirror(oled, true, true))) return false;
    if (!displayOk(esp_lcd_panel_draw_bitmap(oled, 0, 0, WIDTH, HEIGHT, frame))) return false;
    return displayOk(esp_lcd_panel_disp_on_off(oled, true));
}

void DisplayTask(void *pvParameters)
{
    (void)pvParameters;

    SensorData sensorData{};
    DisplayMode lastMode = DisplayMode::TEMPERATURE;
    EventBits_t lastBits = 0;

    bool hasData = false;
    bool refreshed = false;

    for (;;) {
        bool newData = xQueueReceive(
            displayQueue,
            &sensorData,
            pdMS_TO_TICKS(100)
        ) == pdTRUE;

        if (newData)
            hasData = true;

        if (!hasData)
            continue;

        EventBits_t bits = xEventGroupGetBits(systemEvents);
        DisplayMode mode = currentMode.load();

        if (refreshed &&
            !(bits & EVENT_ACTIVE) &&
            !(lastBits & EVENT_ACTIVE))
            continue;

        if (refreshed && !newData &&
            mode == lastMode && bits == lastBits)
            continue;

        std::memset(frame, 0, sizeof(frame));

        if (bits & EVENT_ACTIVE) {
            char line[32]{};

            switch (mode) {
                case DisplayMode::TEMPERATURE:
                    drawText(0, "TEMPERATURE");
                    snprintf(line, sizeof(line), "%.1f C",
                             sensorData.temperature);
                    break;

                case DisplayMode::HUMIDITY:
                    drawText(0, "HUMIDITY");
                    snprintf(line, sizeof(line), "%.1f%%",
                             sensorData.humidity);
                    break;

                case DisplayMode::LIGHT:
                    drawText(0, "LIGHT");
                    snprintf(line, sizeof(line), "%d%%",
                             sensorData.lightLevel);
                    break;

                case DisplayMode::MOTION:
                    drawText(0, "MOTION");
                    snprintf(line, sizeof(line), "%s",
                             (bits & EVENT_MOTION)
                             ? "DETECTED" : "NO MOTION");
                    break;
            }

            drawText(24, line);

            if (bits & EVENT_ALARM)
                drawText(48, "ALARM");
        }

        esp_err_t result = esp_lcd_panel_draw_bitmap(
            oled, 0, 0, WIDTH, HEIGHT, frame);

        if (result == ESP_OK) {
            lastMode = mode;
            lastBits = bits;
            refreshed = true;
        } else {
            refreshed = false;

            xSemaphoreTake(serialMutex, portMAX_DELAY);
            displayOk(result);
            xSemaphoreGive(serialMutex);
        }
    }
}