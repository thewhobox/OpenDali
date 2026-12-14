idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    # Thread: uncomment to link the OpenThread stack (also enable it in sdkconfig.defaults)
    # REQUIRES spi_flash openthread esp_netif nvs_flash vfs
)
