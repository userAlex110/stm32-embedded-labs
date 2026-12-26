#include "sensor.h"
#include <stdio.h>

// Board setup is supplied by CubeMX. Call once after I2C1 and UART4 init.
static const uint16_t addr = 0x40u << 1;
HAL_StatusTypeDef sensor_reset(I2C_HandleTypeDef *bus) {
    uint8_t reset = 0xfe;
    HAL_StatusTypeDef rc = HAL_I2C_Master_Transmit(bus, addr, &reset, 1, 300);
    if (rc == HAL_OK) HAL_Delay(50);
    return rc;
}

static HAL_StatusTypeDef read_word(I2C_HandleTypeDef *bus, uint8_t cmd, uint16_t *out) {
    uint8_t bytes[2];
    HAL_StatusTypeDef rc = HAL_I2C_Master_Transmit(bus, addr, &cmd, 1, 300);
    if (rc != HAL_OK) return rc;
    rc = HAL_I2C_Master_Receive(bus, addr, bytes, 2, 300);
    if (rc == HAL_OK) *out = (((uint16_t)bytes[0] << 8) | bytes[1]) & 0xfffcu;
    return rc;
}

// Blocking call for the foreground loop only.
HAL_StatusTypeDef sample_once(I2C_HandleTypeDef *bus, UART_HandleTypeDef *uart) {
    uint16_t rh, temp;
    HAL_StatusTypeDef rc = read_word(bus, 0xe5, &rh);
    if (rc != HAL_OK) return rc;
    rc = read_word(bus, 0xe3, &temp);
    if (rc != HAL_OK) return rc;
    int t = 17572 * (int)temp / 65536 - 4685;
    int h = 125 * (int)rh / 65536 - 6;
    int mag = t < 0 ? -t : t;
    char line[64];
    int n = snprintf(line, sizeof line, "RH=%d%% T=%s%d.%02d C\r\n",
                     h, t < 0 ? "-" : "", mag / 100, mag % 100);
    if (n < 0 || (size_t)n >= sizeof line) return HAL_ERROR;
    return HAL_UART_Transmit(uart, (uint8_t *)line, (uint16_t)n, 300);
}

