idf_component_register(
    SRCS
        "display.cpp"

    INCLUDE_DIRS
        "include"

    REQUIRES
        esp_lcd

    PRIV_REQUIRES
        esp_driver_spi
        esp_driver_gpio
        esp_lcd_gc9a01
        freertos
        heap
        log
)