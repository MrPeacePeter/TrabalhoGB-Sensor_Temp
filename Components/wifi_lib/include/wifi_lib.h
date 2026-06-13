/**
 * @file wifi_lib.h
 * @brief Comunicação WiFi para ESP32 usando a biblioteca ESP-IDF.
 *
 * Essa biblioteca utiliza método de configuração WiFi softcoded, necessitando inserir no menuconfig.
 *
 * @author Pedro Henrique Elias Paz 
 */

#ifndef WIFI_LIB_H
#define WIFI_LIB_H

#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Inicializa a conexão WiFi utilizando as credenciais configuradas no menuconfig.
 *
 * @return esp_err_t ESP_OK em caso de sucesso, ou um código de erro em caso de falha.
 */
esp_err_t wifi_init(void);

#ifdef __cplusplus
}
#endif

#endif // WIFI_LIB_H