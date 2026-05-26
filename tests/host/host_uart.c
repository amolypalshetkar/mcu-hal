#include <stdio.h>
#include <string.h>
#include "hal_uart.h"

static hal_status_t host_uart_init(hal_uart_handle_t *h, const hal_uart_config_t *cfg) {
    printf("[host_uart] init baud=%lu\n", cfg ? cfg->baud_rate : 0); return HAL_OK;
}
static hal_status_t host_uart_write(hal_uart_handle_t *h, const uint8_t *data, size_t len) {
    printf("[host_uart] tx: %.*s\n", (int)len, data); return HAL_OK;
}
static hal_status_t host_uart_read(hal_uart_handle_t *h, uint8_t *data, size_t len, uint32_t timeout_ms) {
    printf("[host_uart] read len=%zu timeout=%lu ms\n", len, timeout_ms);
    memset(data, 0, len); return HAL_OK;
}
static size_t host_uart_available(hal_uart_handle_t *h) { return 0; }
static hal_status_t host_uart_deinit(hal_uart_handle_t *h) {
    printf("[host_uart] deinit\n"); return HAL_OK;
}

hal_uart_handle_t host_uart_create(void) {
    hal_uart_handle_t h = {
        .init      = host_uart_init,
        .write     = host_uart_write,
        .read      = host_uart_read,
        .available = host_uart_available,
        .deinit    = host_uart_deinit,
        .platform  = NULL
    };
    return h;
}
