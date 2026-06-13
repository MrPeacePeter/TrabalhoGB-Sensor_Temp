/**
 * @file wifi_lib.c
 * @brief Comunicação WiFi para ESP32 usando a biblioteca ESP-IDF.
 *
 * @author Pedro Henrique Elias Paz 
 */


#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"

#include "wifi_lib.h"
#include "mqtt_lib.h"

static const char *TAG = "WIFI";
static EventGroupHandle_t S_Wifi_Events; //Grupo de eventos para sinalizar o status do Wi-Fi
#define WIFI_CONNECTED_BIT BIT0 //Bit para indicar que o Wi-Fi está conectado
static int Retry = 0;
#define MAX_RETRY 5

static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data) {
    if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START){
        ESP_LOGI(TAG, "Procurando pela rede Wi-Fi...");
        esp_wifi_connect();
    }
    else if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED){ 

        if(Retry < MAX_RETRY){
            esp_wifi_connect();
            Retry++;
            ESP_LOGW(TAG, "Tentando reconectar ao Wi-Fi... Tentativa %d/%d", Retry, MAX_RETRY);
        }
        else{
            ESP_LOGE(TAG, "Falha ao conectar ao Wi-Fi após %d tentativas", MAX_RETRY);
        }
    }
    else if(event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP){
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "Conectado ao Wi-Fi, IP obtido: " IPSTR, IP2STR(&event->ip_info.ip));

        Retry = 0;

        xEventGroupSetBits(S_Wifi_Events, WIFI_CONNECTED_BIT); //Sinaliza que o Wi-Fi está conectado

        ESP_LOGI(TAG, "Wi-Fi conectado, inicializando MQTT...");
        mqtt_init();
    }
}

esp_err_t wifi_init(void){
    S_Wifi_Events = xEventGroupCreate();
    ESP_ERROR_CHECK(esp_netif_init());

    esp_err_t err = esp_event_loop_create_default();
    if(err != ESP_OK && err != ESP_ERR_INVALID_STATE){
        return err;
    }

    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    esp_event_handler_instance_t instance_any_id;
    esp_event_handler_instance_t instance_got_ip;

    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL, &instance_any_id));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL, &instance_got_ip));

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = CONFIG_WIFI_SSID,
            .password = CONFIG_WIFI_PASSWORD,
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));

    ESP_ERROR_CHECK(esp_wifi_start());

    return ESP_OK;
}