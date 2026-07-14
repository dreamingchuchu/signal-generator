#ifndef _COMMON_H_
#define _COMMON_H_

#include <stdint.h>

typedef enum {
    MODE_LPF = 0,
    MODE_BPF = 1
} system_mode_t;

typedef enum {
    FILTER_LPF = 0,
    FILTER_BPF = 1
} filter_type_t;

typedef enum {
    BTN_NONE = 0,
    BTN_KEY1_SHORT,
    BTN_KEY2_SHORT
} button_event_t;

typedef enum {
    FREQ_INDEX_200HZ = 0,
    FREQ_INDEX_500HZ = 1,
    FREQ_INDEX_1KHZ = 2,
    FREQ_INDEX_2KHZ = 3,
    FREQ_INDEX_20KHZ = 4
} freq_index_t;

extern const uint32_t freq_table[];
extern const uint32_t phase_inc_table[];

#endif