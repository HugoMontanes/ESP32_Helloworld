idf_component_register(SRCS "helloworld.cpp"
                            "Gpio.cpp"
                            "Wifi.cpp"
                    INCLUDE_DIRS "."
                    REQUIRES esp_wifi
                    nvs_flash
                    esp_driver_ledc
                    esp_pm
                    esp_event
                    esp_netif
                    esp_driver_gpio)

