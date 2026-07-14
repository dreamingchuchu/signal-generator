/*
 * 修改历史：
 * 2026-07-09: 适配MSPM0 SDK 2.10.00.04
 *   - 替换dl_timer.h为dl_timera.h（TIMER_0_INST为TIMA0类型）
 *   - 替换DL_TimerG_*为DL_TimerA_*系列API
 *   - 添加dl_core.h包含以支持NVIC_EnableIRQ
 */
#include "hal_timer.h"
#include <ti/driverlib/dl_timera.h>
#include <ti/driverlib/m0p/dl_core.h>
#include "ti_msp_dl_config.h"

void hal_timer_init(uint32_t period_us)
{
    if (period_us < 1) period_us = 1;
    if (period_us > 1000000) period_us = 1000000;

    /* TimerA向上计数模式：周期 = (LOAD+1) / CPUCLK_FREQ
     * 因此 LOAD = (period_us * CPUCLK_FREQ) / 1000000 - 1
     * 参考TI配置工具注释：TIMER_0_INST_LOAD_VALUE = (10us * 32000000 Hz) - 1
     */
    uint32_t load_value = (period_us * CPUCLK_FREQ) / 1000000;
    if (load_value > 0) {
        load_value -= 1;
    }

    DL_TimerA_stopCounter(TIMER_0_INST);
    DL_TimerA_setLoadValue(TIMER_0_INST, load_value);
}

void hal_timer_start(void)
{
    DL_TimerA_startCounter(TIMER_0_INST);
}

void hal_timer_stop(void)
{
    DL_TimerA_stopCounter(TIMER_0_INST);
}

void hal_timer_enable_irq(void)
{
    NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
}

void hal_timer_disable_irq(void)
{
    NVIC_DisableIRQ(TIMER_0_INST_INT_IRQN);
}

uint32_t hal_timer_get_period(void)
{
    uint32_t load_value = DL_TimerA_getLoadValue(TIMER_0_INST);
    uint32_t period_us = ((load_value + 1) * 1000000U) / CPUCLK_FREQ;
    
    if (period_us < 1) period_us = 1;
    if (period_us > 1000000) period_us = 1000000;
    
    return period_us;
}
