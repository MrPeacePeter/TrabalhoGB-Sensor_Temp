idf_component_register(SRCS "max6675_lib.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_driver_spi wifi_lib)