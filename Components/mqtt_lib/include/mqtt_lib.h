/**
 * @file mqtt_lib.h
 * @brief Biblioteca para comunicação MQTT
 * 
 * Este projeto utiliza a biblioteca MQTT do ESP32 e um Broker Publico.
 * 
 * @author Pedro Henrique Elias Paz
 */

 #ifndef MQTT_LIB_H
 #define MQTT_LIB_H

 #include "esp_err.h"

 #ifdef __cplusplus
 extern "C" {
 #endif
 
 /**
  * @brief Inicializa a biblioteca MQTT
  * 
  * @return esp_err_t ESP_OK se a inicialização for bem-sucedida, ou um código de erro caso contrário
  */

  esp_err_t mqtt_init(void);

  /**
   * @brief Publica uma mensagem MQTT
   * 
   * @param temperature A temperatura a ser enviada
   */
  void mqtt_publish(float temperature);
  #ifdef __cplusplus
  }
  #endif

  #endif // MQTT_LIB_H