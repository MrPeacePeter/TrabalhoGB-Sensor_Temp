/**
 * @file mqtt_lib.c
 * @brief Implementação da biblioteca para comunicação MQTT
 * 
 * Este projeto utiliza a biblioteca MQTT do ESP32 e um Broker Publico.
 * 
 * @author Pedro Henrique Elias Paz
 */

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "esp_system.h"
#include "esp_event.h"
#include "esp_log.h"
#include "mqtt_client.h"

#include "mqtt_lib.h"

static const char *TAG = "MQTT";
static esp_mqtt_client_handle_t client = NULL;
static bool mqtt_connected = false;

#define MQTT_TOPIC "Unisinos/Micro/Envia"

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data){
    esp_mqtt_event_handle_t event = event_data;
    esp_mqtt_client_handle_t client = event->client;
    int msg_id;

    switch((esp_mqtt_event_id_t)event_id){
        case MQTT_EVENT_BEFORE_CONNECT:
            ESP_LOGI(TAG, "Tentando estabelecer conexão de rede com o Broker...");
            break;

        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "Conectado ao Broker MQTT com sucesso!");
            mqtt_connected = true;

            // Se você NÃO quiser receber suas próprias mensagens, mude esse tópico para 
            // um de comandos, ex: "Unisinos/Micro/Recebe"
            msg_id = esp_mqtt_client_subscribe(client, MQTT_TOPIC, 0);
            ESP_LOGI(TAG, "Solicitação de inscrição enviada para o tópico %s", MQTT_TOPIC);
            break;

        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGW(TAG, "Desconectado do Broker MQTT!");
            mqtt_connected = false;
            break;

        case MQTT_EVENT_SUBSCRIBED:
            break;

        case MQTT_EVENT_PUBLISHED:
            break;

        case MQTT_EVENT_DATA:
            break;

        case MQTT_EVENT_ERROR:
            ESP_LOGE(TAG, "Erro na conexão MQTT");
            if(event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT){
                ESP_LOGE(TAG, "Erro de transporte TCP: %d", event->error_handle->esp_transport_sock_errno);
            }
            break;

        default:
            ESP_LOGI(TAG, "Outro evento MQTT ID: %d", event->event_id);
            break;
    }
}

esp_err_t mqtt_init(void){
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = "mqtt://broker.hivemq.com:1883",
        .session.protocol_ver = MQTT_PROTOCOL_V_5,
    };

    client = esp_mqtt_client_init(&mqtt_cfg);
    if(client == NULL){
        ESP_LOGE(TAG, "Falha ao inicializar o cliente MQTT");
        return ESP_FAIL;
    }
    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    
    if(esp_mqtt_client_start(client) != ESP_OK){
        ESP_LOGE(TAG, "Falha ao iniciar o cliente MQTT");
        return ESP_FAIL;
    }
    return ESP_OK;
}

void mqtt_publish(float temperature){
    if(mqtt_connected && client != NULL){
        char buffer[64];

        snprintf(buffer, sizeof(buffer), "%.2f", temperature);
        
        int msg_id = esp_mqtt_client_publish(client, MQTT_TOPIC, buffer, 0, 1, 0);
        ESP_LOGI(TAG, "Mensagem publicada: %s, msg_id=%d", buffer, msg_id);
    }else{
        ESP_LOGE(TAG, "Não conectado ao Broker MQTT. Impossível enviar mensagem.");
    }
}