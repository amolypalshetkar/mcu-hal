#pragma once
#include <stdint.h>
#include <stddef.h>

typedef enum { HAL_OK = 0, HAL_ERROR = 1, HAL_TIMEOUT = 2, HAL_BUSY = 3 } hal_status_t;
typedef uint32_t hal_timeout_ms_t;
#define HAL_TIMEOUT_DEFAULT 100U
