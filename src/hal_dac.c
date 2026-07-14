/*
 * 修改历史：
 * 2026-07-09: 适配MSPM0 SDK 2.10.00.04
 *   - 修正DL_DAC12_enableOutput为DL_DAC12_enableOutputPin
 */
#include "hal_dac.h"
#include <ti/driverlib/dl_dac12.h>
#include <ti/driverlib/m0p/dl_core.h>

void hal_dac_init(void)
{
    DL_DAC12_setAmplifier(DAC0, DL_DAC12_AMP_ON);
    DL_DAC12_enableOutputPin(DAC0);
}

void hal_dac_output(uint16_t value)
{
    if (value > 4095) {
        value = 4095;
    }
    DL_DAC12_output12(DAC0, value);
}
