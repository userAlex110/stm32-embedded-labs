#pragma once
#include "stm32mp1xx_hal.h"
HAL_StatusTypeDef sensor_reset(I2C_HandleTypeDef *bus);
HAL_StatusTypeDef sample_once(I2C_HandleTypeDef *bus, UART_HandleTypeDef *uart);
