/**
 * @file max6675_lib.h
 * @brief Esse cabeçalho define a biblioteca Max6675, que é responsável por ler a temperatura de um sensor termopar 
 *        usando o módulo MAX6675.
 * 
 * @author Pedro Garcia
 */

#ifndef MAX6675_LIB_H
#define MAX6675_LIB_H

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief Função de inicialização do sensor MAX6675.
 * 
 * @return ESP_OK se a inicialização for bem-sucedida, ou um código de erro caso contrário.
 */
esp_err_t max6675_init(void);

/**
 * @brief Função para ler a temperatura do sensor MAX6675.
 * 
 * @param temperature Ponteiro para uma variável onde a temperatura lida será armazenada.
 * @return ESP_OK se a leitura for bem-sucedida, ou um código de erro caso contrário.
 */
esp_err_t max6675_read_temp(float *temperature);

#ifdef __cplusplus
}
#endif

#endif // MAX6675_LIB_H