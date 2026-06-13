#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "nvs_flash.h"
#include "esp_log.h"

#include "wifi_lib.h"
#include "mqtt_lib.h"
#include "max6675_lib.h"

static const char *TAG = "MAIN";
float temp_atual = 0.0f;
SemaphoreHandle_t Mutex_temp = NULL;

void task_read_sensor(void *pvParameters) {
    float valor_sensor = 0.0f; 
    max6675_init();

    while (1) {
        esp_err_t resultado = max6675_read_temp(&valor_sensor);
        
        if (resultado == ESP_OK) {
            if (xSemaphoreTake(Mutex_temp, portMAX_DELAY) == pdTRUE) {
                temp_atual = valor_sensor;
                xSemaphoreGive(Mutex_temp);
            }
            //ESP_LOGI(TAG, "Leitura realizada com sucesso: %.2f°C", valor_sensor);
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void task_send_mqtt(void *pvParameters){
    float temp_to_send = 0.0f;
    
    // Guarda o último valor enviado. Começa com um valor impossível 
    // para garantir que a primeira leitura seja enviada logo de cara.
    float temp_anterior = -999.0f; 

    while(1){
        if(xSemaphoreTake(Mutex_temp, portMAX_DELAY) == pdTRUE){
            temp_to_send = temp_atual;
            xSemaphoreGive(Mutex_temp);

            // Só publica se a temperatura atual for diferente da última enviada
            if (temp_to_send != temp_anterior) {
                mqtt_publish(temp_to_send);
                temp_anterior = temp_to_send; 
            }
        }
        vTaskDelay(pdMS_TO_TICKS(200)); 
    }
}

void app_main(void)
{
    Mutex_temp = xSemaphoreCreateMutex();
    
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_LOGI(TAG, "NVS inicializado com sucesso");

    if(Mutex_temp != NULL){
        ESP_LOGI(TAG, "Mutex Criado!");

        xTaskCreate(task_read_sensor, "Task de leitura do Sensor", 4096, NULL, 5, NULL);
        xTaskCreate(task_send_mqtt, "Task para enviar ao MQTT", 4096, NULL, 5, NULL);
    }else{
        ESP_LOGE(TAG, "Falha ao criar Mutex.");
    }
    
}