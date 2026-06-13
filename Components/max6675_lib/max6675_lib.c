/**
 * @file max6675_lib.c
 * 
 * @brief Biblioteca para comunicação com o sensor de temperatura MAX6675
 *        Os pinos utilizados para a comunicação SPI são definidos nesse arquivo.
 * 
 * @author Pedro Garcia
 */

#include "driver/spi_master.h"
#include "esp_log.h"

#include "max6675_lib.h"
#include "wifi_lib.h" // Para inicializar quando o MAX6675 for inicializado corretamente.

static const char *TAG = "MAX6675";
static spi_device_handle_t spi;

#define MAX_MISO_PIN 13
#define MAX_SCK_PIN 12
#define MAX_CS_PIN 11

#define SPI_HOST SPI2_HOST
#define SPI_CLOCK 1000000

esp_err_t max6675_init(void){
    spi_bus_config_t max_bus_cfg = {
        .miso_io_num = MAX_MISO_PIN,
        .mosi_io_num = -1,
        .sclk_io_num = MAX_SCK_PIN,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 2
    };

    esp_err_t ret = spi_bus_initialize(SPI_HOST, &max_bus_cfg, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Falha ao inicializar barramento SPI: %s", esp_err_to_name(ret));
        return ret;
    }

    spi_device_interface_config_t max_dev_cfg = {
        .clock_speed_hz = SPI_CLOCK,
        .mode = 0,
        .spics_io_num = MAX_CS_PIN,
        .queue_size = 1
    };

    ret = spi_bus_add_device(SPI_HOST, &max_dev_cfg, &spi);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Falha ao adicionar dispositivo SPI: %s", esp_err_to_name(ret));
        return ret;
    }

    ESP_LOGI(TAG, "Dispositivo SPI inicializado com sucesso nos pinos MISO: %d, SCK: %d, CS: %d", MAX_MISO_PIN, MAX_SCK_PIN, MAX_CS_PIN);
    wifi_init();
    return ESP_OK;
}

esp_err_t max6675_read_temp(float *temperature){
    uint8_t data[2] = {0};
    spi_transaction_t t = {
        .length = 16,
        .rx_buffer = data
    };

    esp_err_t ret = spi_device_transmit(spi, &t);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Falha ao transmitir dados SPI: %s", esp_err_to_name(ret));
        return ret;
    }

    uint16_t temp_raw = (data[0] << 8) | data[1];

    if (temp_raw & 0x04) {
        ESP_LOGE(TAG, "Erro de leitura, termopar aberto ou desconectado.");
        return ESP_ERR_INVALID_STATE;
    }

    temp_raw >>= 3; // Desloca três bits para direita, para validar somente os bits de temperatura, 
                 // ignorando os bits de flag.

    *temperature = temp_raw * 0.25f;

    return ESP_OK;
}
