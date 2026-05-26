#include <stdio.h>
#include <string.h>
#include "hal_spi.h"

static hal_status_t host_spi_init(hal_spi_handle_t *h, const hal_spi_config_t *cfg) {
    printf("[host_spi] init\n"); return HAL_OK;
}
static hal_status_t host_spi_transfer(hal_spi_handle_t *h, const uint8_t *tx, uint8_t *rx, size_t len) {
    printf("[host_spi] transfer len=%zu\n", len);
    if (rx) memset(rx, 0xCD, len); return HAL_OK;
}
static hal_status_t host_spi_write(hal_spi_handle_t *h, const uint8_t *tx, size_t len) {
    printf("[host_spi] write len=%zu\n", len); return HAL_OK;
}
static hal_status_t host_spi_read(hal_spi_handle_t *h, uint8_t *rx, size_t len) {
    printf("[host_spi] read  len=%zu\n", len);
    memset(rx, 0xCD, len); return HAL_OK;
}
static hal_status_t host_spi_deinit(hal_spi_handle_t *h) {
    printf("[host_spi] deinit\n"); return HAL_OK;
}

hal_spi_handle_t host_spi_create(void) {
    hal_spi_handle_t h = {
        .init     = host_spi_init,
        .transfer = host_spi_transfer,
        .write    = host_spi_write,
        .read     = host_spi_read,
        .deinit   = host_spi_deinit,
        .platform = NULL
    };
    return h;
}
