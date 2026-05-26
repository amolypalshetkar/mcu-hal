#pragma once
#include "hal_types.h"

typedef struct { uint32_t clock_hz; uint8_t mode; uint8_t bits; } hal_spi_config_t;

typedef struct hal_spi_handle {
    hal_status_t (*init)    (struct hal_spi_handle *, const hal_spi_config_t *);
    hal_status_t (*transfer)(struct hal_spi_handle *, const uint8_t *, uint8_t *, size_t);
    hal_status_t (*write)   (struct hal_spi_handle *, const uint8_t *, size_t);
    hal_status_t (*read)    (struct hal_spi_handle *, uint8_t *, size_t);
    hal_status_t (*deinit)  (struct hal_spi_handle *);
    void *platform;
} hal_spi_handle_t;

static inline hal_status_t hal_spi_init(hal_spi_handle_t *h, const hal_spi_config_t *c)             { return h->init(h,c); }
static inline hal_status_t hal_spi_transfer(hal_spi_handle_t *h, const uint8_t *tx, uint8_t *rx, size_t n) { return h->transfer(h,tx,rx,n); }
static inline hal_status_t hal_spi_write(hal_spi_handle_t *h, const uint8_t *tx, size_t n)           { return h->write(h,tx,n); }
static inline hal_status_t hal_spi_read(hal_spi_handle_t *h, uint8_t *rx, size_t n)                  { return h->read(h,rx,n); }
static inline hal_status_t hal_spi_deinit(hal_spi_handle_t *h)                                       { return h->deinit(h); }

hal_spi_handle_t host_spi_create(void);
