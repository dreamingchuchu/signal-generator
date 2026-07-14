#ifndef _SYSTICK_H_
#define _SYSTICK_H_

#include <stdint.h>

void systick_init(void);
uint32_t systick_get_tick(void);

#endif