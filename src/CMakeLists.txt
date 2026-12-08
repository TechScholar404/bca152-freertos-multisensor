file(GLOB_RECURSE app_sources "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

idf_component_register(
    SRCS ${app_sources}
    INCLUDE_DIRS "../include"
    REQUIRES driver esp_driver_i2c esp_driver_gpio esp_driver_ledc esp_adc esp_lcd freertos esp_timer
)