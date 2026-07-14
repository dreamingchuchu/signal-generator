/*
 * 修改历史：
 * 2026-07-09: 适配MSPM0 SDK 2.10.00.04
 *   - 替换DL_getTick为systick_get_tick（DL_getTick在新版SDK中不存在）
 */
#include "button.h"
#include "hal_gpio.h"
#include "systick.h"
#include <ti/driverlib/m0p/dl_core.h>

typedef enum {
    BTN_STATE_IDLE,
    BTN_STATE_PRESSED,
    BTN_STATE_DEBOUNCE
} button_state_t;

static button_state_t key1_state = BTN_STATE_IDLE;
static button_state_t key2_state = BTN_STATE_IDLE;
static volatile button_event_t cached_event = BTN_NONE;
static uint32_t key1_press_time = 0;
static uint32_t key2_press_time = 0;
static const uint32_t DEBOUNCE_TIME_MS = 50;

void button_init(void)
{
    hal_gpio_init_input(GPIOA, DL_GPIO_PIN_5);
    hal_gpio_init_input(GPIOA, DL_GPIO_PIN_6);
    key1_state = BTN_STATE_IDLE;
    key2_state = BTN_STATE_IDLE;
    cached_event = BTN_NONE;
}

void button_scan(void)
{
    uint32_t current_tick = systick_get_tick();
    
    uint8_t key1_level = hal_gpio_read(GPIOA, DL_GPIO_PIN_5);
    uint8_t key2_level = hal_gpio_read(GPIOA, DL_GPIO_PIN_6);
    
    if (cached_event == BTN_NONE) {
        if (key1_state == BTN_STATE_IDLE && key1_level == 0) {
            key1_state = BTN_STATE_DEBOUNCE;
            key1_press_time = current_tick;
        } else if (key1_state == BTN_STATE_DEBOUNCE) {
            if ((current_tick - key1_press_time) >= DEBOUNCE_TIME_MS) {
                if (key1_level == 0) {
                    key1_state = BTN_STATE_PRESSED;
                } else {
                    key1_state = BTN_STATE_IDLE;
                }
            }
        } else if (key1_state == BTN_STATE_PRESSED && key1_level == 1) {
            cached_event = BTN_KEY1_SHORT;
            key1_state = BTN_STATE_IDLE;
        }
        
        if (key2_state == BTN_STATE_IDLE && key2_level == 0) {
            key2_state = BTN_STATE_DEBOUNCE;
            key2_press_time = current_tick;
        } else if (key2_state == BTN_STATE_DEBOUNCE) {
            if ((current_tick - key2_press_time) >= DEBOUNCE_TIME_MS) {
                if (key2_level == 0) {
                    key2_state = BTN_STATE_PRESSED;
                } else {
                    key2_state = BTN_STATE_IDLE;
                }
            }
        } else if (key2_state == BTN_STATE_PRESSED && key2_level == 1) {
            cached_event = BTN_KEY2_SHORT;
            key2_state = BTN_STATE_IDLE;
        }
    }
}

button_event_t button_get_event(void)
{
    button_event_t event = cached_event;
    cached_event = BTN_NONE;
    return event;
}
