#ifndef _DDS_ENGINE_H_
#define _DDS_ENGINE_H_

#include <stdint.h>

#define BPF_SAMPLING_RATE_MIN     200000U
#define BPF_SAMPLING_RATE_MAX     400000U
#define BPF_SAMPLING_RATE_DEFAULT 300000U
#define DEFAULT_SAMPLING_RATE     100000U

void dds_init(void);
void dds_set_frequency(uint32_t freq_hz);
uint32_t dds_get_frequency(void);
void dds_start(void);
void dds_stop(void);
void dds_timer_isr(void);
uint32_t dds_get_sample_rate(void);
void dds_set_sample_rate(uint32_t rate_hz);

#endif