#ifndef _HAL_DAC_H_
#define _HAL_DAC_H_

#include <stdint.h>

void hal_dac_init(void);
void hal_dac_output(uint16_t value);

#endif