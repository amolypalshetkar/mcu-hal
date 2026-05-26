add_executable(test_host
    test_main.c
    host_i2c.c
    host_spi.c
    host_uart.c
)
target_link_libraries(test_host PRIVATE mcu-hal)
