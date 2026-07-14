#ifndef _STATE_MANAGER_H_
#define _STATE_MANAGER_H_

#include "common.h"

void state_init(void);
void state_process_event(button_event_t event);
void state_set_mode(system_mode_t mode);
system_mode_t state_get_mode(void);
uint32_t state_get_frequency(void);
filter_type_t state_get_filter(void);

#endif