/*
 * 系统计时模块 - 基于SysTick实现
 * 提供毫秒级计时功能，用于按键消抖等时间相关功能
 */
#include "systick.h"
#include <ti/driverlib/m0p/dl_core.h>

static volatile uint32_t system_tick = 0;

void systick_init(void)
{
    SysTick_Config(32000);
}

uint32_t systick_get_tick(void)
{
    return system_tick;
}

void SysTick_Handler(void)
{
    system_tick++;
}