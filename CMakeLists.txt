cmake_minimum_required(VERSION 3.18)
project(mcu-hal C)
set(CMAKE_C_STANDARD 99)

# Platform selection: cmake -DMCU_HAL_PLATFORM=stm32 ..
set(MCU_HAL_PLATFORM "host" CACHE STRING "Target platform backend")

# Core HAL sources (platform-agnostic)
add_library(mcu-hal
    src/hal_i2c.c
    src/hal_spi.c
    src/hal_uart.c
)
target_include_directories(mcu-hal PUBLIC include)

# Platform backend
if(MCU_HAL_PLATFORM STREQUAL "stm32")
    target_sources(mcu-hal PRIVATE
        src/stm32/stm32_i2c.c
        src/stm32/stm32_spi.c
        src/stm32/stm32_uart.c)
elseif(MCU_HAL_PLATFORM STREQUAL "esp32")
    target_sources(mcu-hal PRIVATE
        src/esp32/esp32_i2c.c
        src/esp32/esp32_spi.c
        src/esp32/esp32_uart.c)
elseif(MCU_HAL_PLATFORM STREQUAL "host")
    target_sources(mcu-hal PRIVATE
        tests/host/host_i2c.c
        tests/host/host_spi.c
        tests/host/host_uart.c)
    add_subdirectory(tests/host)
endif()
