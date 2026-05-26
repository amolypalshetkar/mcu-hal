#include <stdio.h>
#include <string.h>
#include "hal_i2c.h"

static hal_status_t host_i2c_init(hal_i2c_handle_t *h, const hal_i2c_config_t *cfg) {
    printf("[host_i2c] init\n"); return HAL_OK;
}
static hal_status_t host_i2c_write(hal_i2c_handle_t *h, uint8_t addr, const uint8_t *data, size_t len) {
    printf("[host_i2c] write addr=0x%02X len=%zu\n", addr, len); return HAL_OK;
}
static hal_status_t host_i2c_read(hal_i2c_handle_t *h, uint8_t addr, uint8_t *data, size_t len) {
    printf("[host_i2c] read  addr=0x%02X len=%zu\n", addr, len);
    memset(data, 0xAB, len); return HAL_OK;
}
static hal_status_t host_i2c_write_read(hal_i2c_handle_t *h, uint8_t addr,
    const uint8_t *tx, size_t tx_len, uint8_t *rx, size_t rx_len) {
    host_i2c_write(h, addr, tx, tx_len);
    return host_i2c_read(h, addr, rx, rx_len);
}
static hal_status_t host_i2c_deinit(hal_i2c_handle_t *h) {
    printf("[host_i2c] deinit\n"); return HAL_OK;
}

hal_i2c_handle_t host_i2c_create(void) {
    hal_i2c_handle_t h = {
        .init       = host_i2c_init,
        .write      = host_i2c_write,
        .read       = host_i2c_read,
        .write_read = host_i2c_write_read,
        .deinit     = host_i2c_deinit,
        .platform   = NULL
    };
    return h;
}
