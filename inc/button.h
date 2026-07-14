#ifndef _BUTTON_H_
#define _BUTTON_H_

#include "common.h"

void button_init(void);
void button_scan(void);
button_event_t button_get_event(void);

#endif