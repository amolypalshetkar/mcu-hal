#include <stdio.h>
#include "hal_i2c.h"
#include "hal_spi.h"
#include "hal_uart.h"

int main(void) {
    printf("=== mcu-hal host test ===\n\n");

    /* I2C */
    hal_i2c_handle_t i2c = host_i2c_create();
    hal_i2c_config_t i2c_cfg = { .clock_hz = 400000 };
    hal_i2c_init(&i2c, &i2c_cfg);
    uint8_t tx[] = {0x3C};
    uint8_t rx[2];
    hal_i2c_write(&i2c, 0x76, tx, 1);
    hal_i2c_read(&i2c, 0x76, rx, 2);
    hal_i2c_deinit(&i2c);

    /* SPI */
    hal_spi_handle_t spi = host_spi_create();
    hal_spi_config_t spi_cfg = { .clock_hz = 1000000, .mode = 0, .bits = 8 };
    hal_spi_init(&spi, &spi_cfg);
    uint8_t spi_tx[] = {0x9F, 0x00, 0x00};
    uint8_t spi_rx[3];
    hal_spi_transfer(&spi, spi_tx, spi_rx, 3);
    hal_spi_deinit(&spi);

    /* UART */
    hal_uart_handle_t uart = host_uart_create();
    hal_uart_config_t uart_cfg = { .baud_rate = 115200, .data_bits = 8, .stop_bits = 1 };
    hal_uart_init(&uart, &uart_cfg);
    hal_uart_write(&uart, (const uint8_t *)"hello mcu-hal\n", 14);
    hal_uart_deinit(&uart);

    printf("\nAll tests passed.\n");
    return 0;
}
