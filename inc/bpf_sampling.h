#ifndef _BPF_SAMPLING_H_
#define _BPF_SAMPLING_H_

#include <stdint.h>

#define ERR_SAMPLING_RATE_EXCEED    (-1)
#define ERR_TIMER_CONFIG_FAIL      (-2)
#define ERR_SAMPLING_RATE_INVALID  (-3)
#define WARN_SAMPLING_POINTS_LOW   (1)

#define DISTORTION_RISK_LOW        (0)
#define DISTORTION_RISK_MEDIUM     (1)
#define DISTORTION_RISK_HIGH       (2)

#define CONFIG_LOG_CAPACITY        (10)

typedef struct {
    uint32_t sample_rate;
    uint32_t timer_period_us;
    uint32_t signal_freq_hz;
    uint32_t sampling_points;
    uint8_t distortion_risk_level;
} bpf_sampling_quality_t;

typedef struct {
    uint32_t old_rate;
    uint32_t new_rate;
    uint32_t timestamp;
    uint8_t operator_id;
} bpf_config_log_entry_t;

void bpf_sampling_init(void);
int32_t bpf_sampling_set_rate(uint32_t rate_hz);
uint32_t bpf_sampling_get_rate(void);
uint32_t bpf_sampling_get_timer_period(void);
int32_t bpf_sampling_get_quality(bpf_sampling_quality_t *quality);
int32_t bpf_sampling_check_consistency(void);

#endif