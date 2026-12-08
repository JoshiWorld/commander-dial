idf_component_register(
    SRCS
        "main.cpp"

    INCLUDE_DIRS
        "."

    PRIV_REQUIRES
        freertos
        log
        esp_system
        esp_hw_support
        esp_timer
        esp_app_format
        esp_driver_gpio
        display
)