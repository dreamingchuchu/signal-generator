#include "state_manager.h"
#include "dds_engine.h"
#include "common.h"
#include "bpf_sampling.h"
#include "hal_timer.h"

static system_mode_t current_mode = MODE_LPF;
static freq_index_t current_freq_index = FREQ_INDEX_1KHZ;
static filter_type_t current_filter = FILTER_LPF;

void state_init(void)
{
    current_mode = MODE_LPF;
    current_freq_index = FREQ_INDEX_1KHZ;
    current_filter = FILTER_LPF;
    dds_set_frequency(1000);
}

void state_process_event(button_event_t event)
{
    if (event == BTN_KEY1_SHORT) {
        if (current_mode == MODE_LPF) {
            current_mode = MODE_BPF;
            current_freq_index = FREQ_INDEX_20KHZ;
            current_filter = FILTER_BPF;
            bpf_sampling_set_rate(BPF_SAMPLING_RATE_DEFAULT);
            dds_set_frequency(20000);
        } else {
            current_mode = MODE_LPF;
            current_freq_index = FREQ_INDEX_1KHZ;
            current_filter = FILTER_LPF;
            hal_timer_disable_irq();
            hal_timer_init_by_rate(DEFAULT_SAMPLING_RATE);
            dds_set_sample_rate(DEFAULT_SAMPLING_RATE);
            dds_set_frequency(1000);
            hal_timer_enable_irq();
            hal_timer_start();
        }
    } else if (event == BTN_KEY2_SHORT) {
        if (current_mode == MODE_LPF) {
            current_freq_index = (current_freq_index + 1) % 4;
            uint32_t freq = freq_table[current_freq_index];
            dds_set_frequency(freq);
        }
    }
}
    } else if (event == BTN_KEY2_SHORT) {
        if (current_mode == MODE_LPF) {
            current_freq_index = (current_freq_index + 1) % 4;
            uint32_t freq = freq_table[current_freq_index];
            dds_set_frequency(freq);
        }
    }
}

system_mode_t state_get_mode(void)
{
    return current_mode;
}

uint32_t state_get_frequency(void)
{
    return freq_table[current_freq_index];
}

filter_type_t state_get_filter(void)
{
    return current_filter;
}

void state_set_mode(system_mode_t mode)
{
    current_mode = mode;
    if (mode == MODE_BPF) {
        current_freq_index = FREQ_INDEX_20KHZ;
        current_filter = FILTER_BPF;
        bpf_sampling_set_rate(BPF_SAMPLING_RATE_DEFAULT);
        dds_set_frequency(20000);
    } else {
        current_freq_index = FREQ_INDEX_1KHZ;
        current_filter = FILTER_LPF;
        hal_timer_disable_irq();
        hal_timer_init_by_rate(DEFAULT_SAMPLING_RATE);
        dds_set_sample_rate(DEFAULT_SAMPLING_RATE);
        dds_set_frequency(1000);
        hal_timer_enable_irq();
        hal_timer_start();
    }
}
}
