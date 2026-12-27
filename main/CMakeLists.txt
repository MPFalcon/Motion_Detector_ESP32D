set(SRC_FILES
    src/main.c
    src/net.c
)

set(INC_DIR
    inc
)

set(REGISTERS
    driver
    esp_driver_gpio
    spi_flash
    esp_driver_i2c
    esp_wifi
    nvs_flash
)

idf_component_register(SRCS "${SRC_FILES}"
                       REQUIRES "${REGISTERS}"
                       INCLUDE_DIRS "${INC_DIR}")

add_definitions(-DCONFIG_ESP_WIFI_AUTH_WPA2_PSK)
