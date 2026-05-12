#include "Wifi.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_err.h"
#include "esp_pm.h"
#include "esp_netif.h"

void Wifi :: wifi_enrolee_init()
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t wifi_config = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&wifi_config));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));

    wifi_config_t w_config{};

    const char * ssid = "Invitado";
    const char * pass = "11FF00DECA";
    strncpy ((char*)w_config.sta.ssid, ssid, sizeof(w_config.sta.ssid) - 1);
    w_config.sta.ssid[sizeof(w_config.sta.ssid) - 1] = '\0';
    strncpy ((char*)w_config.sta.password, pass, sizeof(w_config.sta.password) - 1);
    w_config.sta.password[sizeof(w_config.sta.password) - 1] = '\0';

    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &w_config));
    ESP_ERROR_CHECK(esp_wifi_start());
    esp_wifi_connect();
}