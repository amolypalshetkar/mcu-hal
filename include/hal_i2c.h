#pragma once
#include "hal_types.h"

typedef struct { uint32_t clock_hz; uint8_t own_addr; } hal_i2c_config_t;

typedef struct hal_i2c_handle {
    hal_status_t (*init)      (struct hal_i2c_handle *, const hal_i2c_config_t *);
    hal_status_t (*write)     (struct hal_i2c_handle *, uint8_t, const uint8_t *, size_t);
    hal_status_t (*read)      (struct hal_i2c_handle *, uint8_t, uint8_t *, size_t);
    hal_status_t (*write_read)(struct hal_i2c_handle *, uint8_t, const uint8_t *, size_t, uint8_t *, size_t);
    hal_status_t (*deinit)    (struct hal_i2c_handle *);
    void *platform;
} hal_i2c_handle_t;

static inline hal_status_t hal_i2c_init(hal_i2c_handle_t *h, const hal_i2c_config_t *c)      { return h->init(h,c); }
static inline hal_status_t hal_i2c_write(hal_i2c_handle_t *h, uint8_t a, const uint8_t *d, size_t n) { return h->write(h,a,d,n); }
static inline hal_status_t hal_i2c_read(hal_i2c_handle_t *h, uint8_t a, uint8_t *d, size_t n)        { return h->read(h,a,d,n); }
static inline hal_status_t hal_i2c_write_read(hal_i2c_handle_t *h, uint8_t a, const uint8_t *tx, size_t tl, uint8_t *rx, size_t rl) { return h->write_read(h,a,tx,tl,rx,rl); }
static inline hal_status_t hal_i2c_deinit(hal_i2c_handle_t *h)                                { return h->deinit(h); }

hal_i2c_handle_t host_i2c_create(void);
