idf_component_register(
    SRCS
        "graphics.cpp"

    INCLUDE_DIRS
        "include"

    REQUIRES
        display
        lvgl

    PRIV_REQUIRES
        esp_timer
        heap
        log
        freertos
)