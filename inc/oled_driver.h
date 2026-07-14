#ifndef _OLED_DRIVER_H_
#define _OLED_DRIVER_H_

#include "common.h"

void oled_init(void);
void oled_clear(void);
void oled_refresh(void);
void oled_show_char(uint8_t x, uint8_t y, char ch);
void oled_show_string(uint8_t x, uint8_t y, const char *str);
void oled_show_num(uint8_t x, uint8_t y, uint32_t num, uint8_t len);
void oled_update_display(system_mode_t mode, uint32_t freq, filter_type_t filter);

#endif