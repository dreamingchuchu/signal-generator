#include "bpf_sampling.h"
#include "dds_engine.h"
#include "hal_timer.h"
#include "state_manager.h"
#include "systick.h"
#include <ti/driverlib/dl_timera.h>
#include "ti_msp_dl_config.h"

static uint8_t auto_sync_enabled = 1;
static uint8_t tolerance_us = 1;

static bpf_config_log_entry_t config_log_buffer[CONFIG_LOG_CAPACITY];
static uint8_t config_log_index = 0;
static uint8_t config_log_count = 0;

static int32_t validate_rate_range(uint32_t rate_hz)
{
    if (rate_hz < BPF_SAMPLING_RATE_MIN) {
        return ERR_SAMPLING_RATE_EXCEED;
    }
    if (rate_hz > BPF_SAMPLING_RATE_MAX) {
        return ERR_SAMPLING_RATE_EXCEED;
    }
    return 0;
}

static uint32_t calc_timer_period(uint32_t rate_hz)
{
    if (rate_hz == 0) {
        return 10;
    }
    
    uint32_t period_us = 1000000U / rate_hz;
    
    if (period_us < 1) period_us = 1;
    if (period_us > 1000000) period_us = 1000000;
    
    return period_us;
}

static void log_config_change(uint32_t old_rate, uint32_t new_rate, uint8_t operator_id)
{
    bpf_config_log_entry_t *entry = &config_log_buffer[config_log_index];
    
    entry->old_rate = old_rate;
    entry->new_rate = new_rate;
    entry->timestamp = systick_get_tick();
    entry->operator_id = operator_id;
    
    config_log_index = (config_log_index + 1) % CONFIG_LOG_CAPACITY;
    if (config_log_count < CONFIG_LOG_CAPACITY) {
        config_log_count++;
    }
}

void bpf_sampling_init(void)
{
    auto_sync_enabled = 1;
    tolerance_us = 1;
    config_log_index = 0;
    config_log_count = 0;
}

int32_t bpf_sampling_set_rate(uint32_t rate_hz)
{
    int32_t result = validate_rate_range(rate_hz);
    if (result != 0) {
        return result;
    }
    
    uint32_t old_rate = dds_get_sample_rate();
    
    uint32_t period_us = calc_timer_period(rate_hz);
    
    hal_timer_disable_irq();
    hal_timer_stop();
    
    hal_timer_init(period_us);
    
    dds_set_sample_rate(rate_hz);
    
    uint32_t current_freq = dds_get_frequency();
    if (current_freq > 0) {
        dds_set_frequency(current_freq);
    }
    
    hal_timer_enable_irq();
    hal_timer_start();
    
    log_config_change(old_rate, rate_hz, 0);
    
    if (current_freq > 0) {
        uint32_t sampling_points = rate_hz / current_freq;
        if (sampling_points < 10) {
            return WARN_SAMPLING_POINTS_LOW;
        }
    }
    
    return 0;
}

uint32_t bpf_sampling_get_rate(void)
{
    uint32_t rate = dds_get_sample_rate();
    
    if (rate < 1) rate = 1;
    if (rate > 1000000) rate = 1000000;
    
    return rate;
}

uint32_t bpf_sampling_get_timer_period(void)
{
    return hal_timer_get_period();
}

static uint32_t calc_sampling_points(uint32_t sample_rate, uint32_t signal_freq)
{
    if (signal_freq == 0) {
        return 0;
    }
    return sample_rate / signal_freq;
}

static uint8_t assess_distortion_risk(uint32_t sampling_points)
{
    if (sampling_points >= 15) {
        return DISTORTION_RISK_LOW;
    } else if (sampling_points >= 10) {
        return DISTORTION_RISK_MEDIUM;
    } else {
        return DISTORTION_RISK_HIGH;
    }
}

int32_t bpf_sampling_get_quality(bpf_sampling_quality_t *quality)
{
    if (quality == NULL) {
        return ERR_SAMPLING_RATE_INVALID;
    }
    
    uint32_t sample_rate = dds_get_sample_rate();
    if (sample_rate == 0) {
        return ERR_SAMPLING_RATE_INVALID;
    }
    
    quality->sample_rate = sample_rate;
    quality->timer_period_us = hal_timer_get_period();
    quality->signal_freq_hz = dds_get_frequency();
    
    quality->sampling_points = calc_sampling_points(quality->sample_rate, quality->signal_freq_hz);
    quality->distortion_risk_level = assess_distortion_risk(quality->sampling_points);
    
    return 0;
}

int32_t bpf_sampling_check_consistency(void)
{
    uint32_t sample_rate = dds_get_sample_rate();
    if (sample_rate == 0) {
        return ERR_SAMPLING_RATE_INVALID;
    }
    
    uint32_t actual_period = hal_timer_get_period();
    
    uint32_t expected_period = 1000000U / sample_rate;
    
    int32_t deviation = (int32_t)actual_period - (int32_t)expected_period;
    if (deviation < 0) deviation = -deviation;
    
    if (deviation <= tolerance_us) {
        return 0;
    }
    
    if (auto_sync_enabled) {
        uint32_t corrected_rate = 1000000U / actual_period;
        dds_set_sample_rate(corrected_rate);
        
        uint32_t current_freq = dds_get_frequency();
        if (current_freq > 0) {
            dds_set_frequency(current_freq);
        }
        
        return 1;
    }
    
    return 2;
}