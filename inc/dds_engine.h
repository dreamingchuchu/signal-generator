#ifndef _DDS_ENGINE_H_
#define _DDS_ENGINE_H_

#include <stdint.h>

void dds_init(void);
void dds_set_frequency(uint32_t freq_hz);
uint32_t dds_get_frequency(void);
void dds_start(void);
void dds_stop(void);
void dds_timer_isr(void);

#endif