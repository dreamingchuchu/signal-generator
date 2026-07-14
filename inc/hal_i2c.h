#ifndef _HAL_I2C_H_
#define _HAL_I2C_H_

#include <stdint.h>
#include <stdbool.h>

void hal_i2c_init(void);
bool hal_i2c_write(uint8_t addr, const uint8_t *data, uint16_t len);
void hal_i2c_wait_complete(void);

#endif