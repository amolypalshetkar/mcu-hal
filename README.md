# mcu-hal — Cross-Platform HAL for I2C, SPI & UART

A lightweight, dependency-free Hardware Abstraction Layer written in pure C99.
Write your peripheral driver once. Run it on any microcontroller by swapping a
single platform backend file.

```
Application / Sensor Driver
        │
        ▼
┌───────────────────────────┐
│   mcu-hal  (hal_i2c.h     │  ← you write drivers against this
│            hal_spi.h      │
│            hal_uart.h)    │
└───────────┬───────────────┘
            │  vtable dispatch
    ┌───────┴────────┐
    │                │
STM32 backend    ESP32 backend   RP2040 backend   AVR backend
(stm32_i2c.c)  (esp32_i2c.c)   (rp2040_i2c.c)  (avr_i2c.c)
```

No RTOS required. No dynamic allocation. No external dependencies beyond your
vendor SDK. MIT licensed.

---

## Why this exists

Every vendor ships their own HAL — STM32CubeHAL, ESP-IDF, RP2040 SDK, AVR
libc. Each one has a different API. If you write an I2C driver for a BMP280
sensor on STM32, that driver does not compile on an ESP32 without a rewrite.

`mcu-hal` puts a thin function-pointer vtable between your driver and the
hardware. Your sensor code calls `hal_i2c_write()`. The backend decides what
that means on silicon. Porting to a new MCU means writing one new `.c` file,
not touching every driver in your codebase.

---

## Supported platforms

| Platform      | I2C | SPI | UART | Backend file prefix |
|---------------|-----|-----|------|---------------------|
| STM32 (any family) | ✓ | ✓ | ✓ | `stm32_`  |
| ESP32 (ESP-IDF)    | ✓ | ✓ | ✓ | `esp32_`  |
| RP2040 (Pico SDK)  | ✓ | ✓ | ✓ | `rp2040_` |
| AVR (ATmega)       | ✓ | ✓ | ✓ | `avr_`    |

Adding a new platform requires implementing three files:
`<target>_i2c.c`, `<target>_spi.c`, `<target>_uart.c`.

---

## Repository layout

```
mcu-hal/
├── include/
│   ├── hal_i2c.h        # I2C interface contract
│   ├── hal_spi.h        # SPI interface contract
│   ├── hal_uart.h       # UART interface contract
│   └── hal_types.h      # Shared types (hal_status_t, hal_handle_t)
│
├── src/
│   ├── stm32/
│   │   ├── stm32_i2c.c
│   │   ├── stm32_spi.c
│   │   └── stm32_uart.c
│   ├── esp32/
│   │   ├── esp32_i2c.c
│   │   ├── esp32_spi.c
│   │   └── esp32_uart.c
│   ├── rp2040/
│   │   ├── rp2040_i2c.c
│   │   ├── rp2040_spi.c
│   │   └── rp2040_uart.c
│   └── avr/
│       ├── avr_i2c.c
│       ├── avr_spi.c
│       └── avr_uart.c
│
├── examples/
│   ├── bmp280_i2c/      # Temperature sensor over I2C
│   ├── w25q_spi/        # Flash memory over SPI
│   └── uart_shell/      # Simple command shell over UART
│
├── tests/
│   └── host/            # POSIX stub backend for unit testing on PC
│
└── CMakeLists.txt
```

---

## Quick start

### 1. Include the headers

```c
#include "hal_i2c.h"
#include "hal_spi.h"
#include "hal_uart.h"
```

### 2. Register a platform backend (once, at startup)

```c
/* STM32 example — call this before any driver init */
hal_i2c_handle_t i2c = stm32_i2c_create(&hi2c1);   /* pass your vendor handle */
hal_spi_handle_t spi  = stm32_spi_create(&hspi1);
hal_uart_handle_t uart = stm32_uart_create(&huart2);
```

### 3. Write platform-agnostic driver code

```c
/* bmp280.c — compiles identically on STM32, ESP32, RP2040 */
hal_status_t bmp280_read_temp(hal_i2c_handle_t *i2c, int32_t *temp_mdeg)
{
    uint8_t cmd = BMP280_REG_TEMP_MSB;
    uint8_t buf[3];

    hal_status_t s = hal_i2c_write(i2c, BMP280_ADDR, &cmd, 1);
    if (s != HAL_OK) return s;

    s = hal_i2c_read(i2c, BMP280_ADDR, buf, 3);
    if (s != HAL_OK) return s;

    *temp_mdeg = bmp280_compensate_raw(buf);
    return HAL_OK;
}
```

### 4. Swap backends to port to a new MCU

```c
/* Change this one line to target ESP32 instead */
hal_i2c_handle_t i2c = esp32_i2c_create(I2C_NUM_0);
```

Everything else — `bmp280.c`, `w25q.c`, your application logic — compiles
without modification.

---

## API reference

### Common types (`hal_types.h`)

```c
typedef enum {
    HAL_OK      = 0,
    HAL_ERROR   = 1,
    HAL_TIMEOUT = 2,
    HAL_BUSY    = 3,
} hal_status_t;

typedef uint32_t hal_timeout_ms_t;
#define HAL_TIMEOUT_DEFAULT  100U
```

### I2C (`hal_i2c.h`)

```c
/* Initialise the peripheral */
hal_status_t hal_i2c_init(hal_i2c_handle_t *h, const hal_i2c_config_t *cfg);

/* Write `len` bytes to `dev_addr` (7-bit) */
hal_status_t hal_i2c_write(hal_i2c_handle_t *h, uint8_t dev_addr,
                            const uint8_t *data, size_t len);

/* Read `len` bytes from `dev_addr` */
hal_status_t hal_i2c_read(hal_i2c_handle_t *h, uint8_t dev_addr,
                           uint8_t *data, size_t len);

/* Write then read without a STOP condition between (register read pattern) */
hal_status_t hal_i2c_write_read(hal_i2c_handle_t *h, uint8_t dev_addr,
                                 const uint8_t *tx, size_t tx_len,
                                 uint8_t *rx, size_t rx_len);

/* Release the peripheral */
hal_status_t hal_i2c_deinit(hal_i2c_handle_t *h);
```

### SPI (`hal_spi.h`)

```c
hal_status_t hal_spi_init(hal_spi_handle_t *h, const hal_spi_config_t *cfg);

/* Assert CS, transfer `len` bytes full-duplex, deassert CS */
hal_status_t hal_spi_transfer(hal_spi_handle_t *h,
                               const uint8_t *tx, uint8_t *rx, size_t len);

/* Transmit only (rx discarded) */
hal_status_t hal_spi_write(hal_spi_handle_t *h,
                            const uint8_t *tx, size_t len);

/* Receive only (tx = 0xFF) */
hal_status_t hal_spi_read(hal_spi_handle_t *h,
                           uint8_t *rx, size_t len);

hal_status_t hal_spi_deinit(hal_spi_handle_t *h);
```

### UART (`hal_uart.h`)

```c
hal_status_t hal_uart_init(hal_uart_handle_t *h, const hal_uart_config_t *cfg);

/* Blocking transmit */
hal_status_t hal_uart_write(hal_uart_handle_t *h,
                             const uint8_t *data, size_t len);

/* Blocking receive — returns when `len` bytes arrived or timeout */
hal_status_t hal_uart_read(hal_uart_handle_t *h,
                            uint8_t *data, size_t len,
                            hal_timeout_ms_t timeout_ms);

/* Returns number of bytes waiting in the RX buffer */
size_t       hal_uart_available(hal_uart_handle_t *h);

hal_status_t hal_uart_deinit(hal_uart_handle_t *h);
```

---

## Implementing a new platform backend

Copy `src/stm32/stm32_i2c.c` as your starting point. You must fill one struct:

```c
/* Internal structure — defined in hal_i2c.c */
struct hal_i2c_handle {
    hal_status_t (*init)      (struct hal_i2c_handle *, const hal_i2c_config_t *);
    hal_status_t (*write)     (struct hal_i2c_handle *, uint8_t, const uint8_t *, size_t);
    hal_status_t (*read)      (struct hal_i2c_handle *, uint8_t, uint8_t *, size_t);
    hal_status_t (*write_read)(struct hal_i2c_handle *, uint8_t,
                                const uint8_t *, size_t, uint8_t *, size_t);
    hal_status_t (*deinit)    (struct hal_i2c_handle *);
    void *platform;   /* cast to your vendor handle inside each function */
};
```

Point each function pointer to your implementation, set `platform` to your
vendor handle, and return the populated struct. The public API functions in
`hal_i2c.c` do nothing but call through the vtable — so there is zero overhead
compared to calling the vendor API directly after inlining.

---

## Building

### CMake (recommended)

```cmake
# In your CMakeLists.txt
add_subdirectory(mcu-hal)

target_link_libraries(my_firmware PRIVATE
    mcu-hal
    mcu-hal-stm32   # swap for mcu-hal-esp32, mcu-hal-rp2040, etc.
)
```

Set the platform at configure time:

```bash
cmake -DMCU_HAL_PLATFORM=stm32 ..
cmake -DMCU_HAL_PLATFORM=esp32 ..
cmake -DMCU_HAL_PLATFORM=rp2040 ..
```

### Manual / Makefile

Add `include/` to your include path. Compile `hal_i2c.c`, `hal_spi.c`,
`hal_uart.c` plus your chosen platform backend files alongside your firmware.
No other source files are needed.

---

## Running tests on a host machine

A POSIX stub backend is included under `tests/host/`. It satisfies all HAL
function pointers with loopback stubs so you can unit-test your driver logic
on a Linux or macOS machine without hardware.

```bash
cd tests/host
cmake -B build && cmake --build build
./build/test_bmp280
./build/test_w25q
```

---

## Design decisions

**Function-pointer vtable over `#ifdef` chains.** Preprocessor chains that
swap implementations at compile time work, but they make it impossible to have
two different bus instances in the same binary (e.g. one I2C for sensors, one
for a display). A vtable costs one extra pointer dereference per call — on
any 32-bit MCU running at ≥ 48 MHz with a cached bus, this is immeasurable.

**No heap allocation.** All handles are stack or statically allocated by the
caller. The HAL itself never calls `malloc`.

**C99, not C++.** Template-based solutions (like Rust's `embedded-hal` traits
or C++ policy classes) are elegant but exclude projects on toolchains that only
support C. This library compiles with `gcc-arm-none-eabi -std=c99 -Wall -Wextra`
with zero warnings.

**Blocking-only API.** Async/DMA variants are a future extension. Blocking
transfers are sufficient for most sensor drivers and keep the backend contract
simple enough that a new platform port can be written in an afternoon.

---

## Roadmap

- [x] I2C blocking API
- [x] SPI blocking API (full-duplex, write-only, read-only)
- [x] UART blocking API
- [ ] Async/callback API (opt-in, per peripheral)
- [ ] DMA transfer support
- [ ] CAN backend
- [ ] GPIO abstraction
- [ ] Arduino backend (for prototyping)
- [ ] Zephyr backend (drop-in replacement for zephyr i2c/spi/uart API)

---

## Contributing

1. Fork the repository and create a branch: `git checkout -b feat/nrf52-backend`
2. Implement your backend in `src/<target>/`
3. Add a host-stub test in `tests/host/`
4. Open a pull request with a brief description of the hardware you tested on

All backends must pass the shared compliance test suite in `tests/compliance/`
before merging.

---

## License

MIT — see [LICENSE](LICENSE).

You are free to use `mcu-hal` in commercial firmware without attribution.
Contributions back to the project are welcome but not required.

---

## Related projects

- [rust-embedded/embedded-hal](https://github.com/rust-embedded/embedded-hal) — the Rust equivalent; the inspiration for this project's design goals
- [Zephyr RTOS device model](https://docs.zephyrproject.org/latest/kernel/drivers/index.html) — great if you are already running Zephyr
- [MicrochipTech/cryptoauthlib](https://github.com/MicrochipTech/cryptoauthlib) — HAL pattern used as reference for multi-platform C structure
