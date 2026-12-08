idf_component_register(
    SRCS
        "main.cpp"

    INCLUDE_DIRS
        "."

    PRIV_REQUIRES
        freertos
        log
        esp_timer
        display
        graphics
        ui
)