#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_err.h"
#include "sdkconfig.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "Wifi.hpp"
#include "Gpio.hpp"

#define WIFI_MAX_RETRY_NUM 3

static const char* TAG = "wifi_log";
static int s_retry_num = 0;

struct basics
{
    Wifi & wifi;
    Gpio & gpio;
};

static void event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{

    if(event_base == WIFI_EVENT)
    {
        switch(event_id)
        {
            case WIFI_EVENT_STA_START:
                ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));
                ESP_ERROR_CHECK(esp_wifi_start());
                ESP_LOGI(TAG, "Started listening for STA");
                break;
            
            case WIFI_EVENT_STA_DISCONNECTED:
            {
                if(arg != NULL)
                {
                    basics * basics_instance = static_cast<basics *>(arg);
                    basics_instance->gpio.set_level(GPIO_NUM_1, 1);
                    basics_instance->gpio.set_level(GPIO_NUM_0, 0);
                    ESP_LOGE(TAG, "Light 0 on");
                }
                
                if(s_retry_num < WIFI_MAX_RETRY_NUM)
                {
                    esp_wifi_connect();
                    s_retry_num++;
                    ESP_LOGI(TAG, "Disconnect event, trying to connect to AP");
                }
                break;
            }
                
            case WIFI_EVENT_STA_CONNECTED:
                ESP_LOGI(TAG, "Succesfully connected to the AP ssid: %s", &event_data);
                break;
            
            default:
                break;
        }
    }
    else if(event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));

        if(arg != NULL)
        {
            basics * basics_instance = static_cast<basics *>(arg);
            basics_instance->gpio.set_level(GPIO_NUM_0, 1);
            basics_instance->gpio.set_level(GPIO_NUM_1, 0);
            ESP_LOGE(TAG, "Light 1 on");
        }


        s_retry_num = 0;
    }
}


extern "C" void app_main(void)
{   
    nvs_flash_init();

    Wifi wifi;
    Gpio gpio;
    
    basics fw_basics = {
        wifi,
        gpio
    };
    
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, &fw_basics));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, &fw_basics));
    //void (void *, esp_event_base_t, int32_t, void *) funct_pointer = &event_handler;
    //Gagot esta buenisimo.
    //Nacho no duerme esta noche.
}
