#pragma once
#include "hal_types.h"

typedef struct { uint32_t baud_rate; uint8_t data_bits; uint8_t stop_bits; uint8_t parity; } hal_uart_config_t;

typedef struct hal_uart_handle {
    hal_status_t (*init)     (struct hal_uart_handle *, const hal_uart_config_t *);
    hal_status_t (*write)    (struct hal_uart_handle *, const uint8_t *, size_t);
    hal_status_t (*read)     (struct hal_uart_handle *, uint8_t *, size_t, hal_timeout_ms_t);
    size_t       (*available)(struct hal_uart_handle *);
    hal_status_t (*deinit)   (struct hal_uart_handle *);
    void *platform;
} hal_uart_handle_t;

static inline hal_status_t hal_uart_init(hal_uart_handle_t *h, const hal_uart_config_t *c)                    { return h->init(h,c); }
static inline hal_status_t hal_uart_write(hal_uart_handle_t *h, const uint8_t *d, size_t n)                   { return h->write(h,d,n); }
static inline hal_status_t hal_uart_read(hal_uart_handle_t *h, uint8_t *d, size_t n, hal_timeout_ms_t t)      { return h->read(h,d,n,t); }
static inline size_t       hal_uart_available(hal_uart_handle_t *h)                                            { return h->available(h); }
static inline hal_status_t hal_uart_deinit(hal_uart_handle_t *h)                                               { return h->deinit(h); }

hal_uart_handle_t host_uart_create(void);
