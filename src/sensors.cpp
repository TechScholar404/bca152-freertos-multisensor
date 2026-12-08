#include <stdio.h>
#include "sensors.h"
#include "rtos_objects.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"
#include "dht.h"

#define DHT_PIN GPIO_NUM_4
#define LDR_ADC_CHANNEL ADC_CHANNEL_6

static adc_oneshot_unit_handle_t adc_handle;

void initSensors()
{
    adc_oneshot_unit_init_cfg_t adc_config = {};
    adc_config.unit_id = ADC_UNIT_1;
    adc_oneshot_new_unit(&adc_config, &adc_handle);

    adc_oneshot_chan_cfg_t adc_channel_config = {};
    adc_channel_config.atten = ADC_ATTEN_DB_12;
    adc_channel_config.bitwidth = ADC_BITWIDTH_DEFAULT;

    adc_oneshot_config_channel(
        adc_handle, LDR_ADC_CHANNEL, &adc_channel_config);
}

static void readSensors(SensorData *data)
{
    float temperature = 0.0f, humidity = 0.0f;
    esp_err_t result = dht_read_float_data(
        DHT_TYPE_AM2301, DHT_PIN, &humidity, &temperature);

    if (result == ESP_OK) {
        data->temperature = temperature;
        data->humidity = humidity;
    } else {
        xSemaphoreTake(serialMutex, portMAX_DELAY);
        printf("DHT22 read failed: %s\n", esp_err_to_name(result));
        xSemaphoreGive(serialMutex);
    }

    int rawLdr = 0;
    adc_oneshot_read(adc_handle, LDR_ADC_CHANNEL, &rawLdr);

    int lightLevel = 100 - (((rawLdr - 34) * 100) / (4063 - 34));
    if (lightLevel < 0) lightLevel = 0;
    if (lightLevel > 100) lightLevel = 100;

    data->lightLevel = lightLevel;
    data->motionDetected =
        (xEventGroupGetBits(systemEvents) & EVENT_MOTION) != 0;

    xSemaphoreTake(serialMutex, portMAX_DELAY);
    printf("\nTemperature: %.2f C\n", data->temperature);
    printf("Humidity: %.2f %%\n", data->humidity);
    printf("LDR Raw: %d\n", rawLdr);
    printf("Relative Light Level: %d %%\n", data->lightLevel);
    xSemaphoreGive(serialMutex);
}

void SensorTask(void *pvParameters)
{
    TickType_t lastWakeTime = xTaskGetTickCount();
    SensorData sensorData{};

    for (;;) {
        readSensors(&sensorData);
        xQueueSend(displayQueue, &sensorData, portMAX_DELAY);
        xQueueSend(alarmQueue, &sensorData, portMAX_DELAY);
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(2000));
    }
}
