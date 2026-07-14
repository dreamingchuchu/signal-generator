#ifndef _HAL_TIMER_H_
#define _HAL_TIMER_H_

#include <stdint.h>

void hal_timer_init(uint32_t period_us);
void hal_timer_init_by_rate(uint32_t rate_hz);
void hal_timer_start(void);
void hal_timer_stop(void);
void hal_timer_enable_irq(void);
void hal_timer_disable_irq(void);
uint32_t hal_timer_get_period(void);

#endif