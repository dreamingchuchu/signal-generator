/*
 * 修改历史：
 * 2026-07-09: 适配MSPM0 SDK 2.10.00.04
 *   - 替换DL_GPIO_configInputPins为DL_GPIO_initDigitalInputFeatures
 *   - 替换DL_GPIO_configOutputPins为DL_GPIO_initDigitalOutputFeatures
 *   - 替换DL_GPIO_INPUT_PULL_UP为DL_GPIO_RESISTOR_PULL_UP
 *   - 移除DL_GPIO_OUTPUT_LOW参数
 */
#include "hal_gpio.h"
#include <ti/driverlib/dl_gpio.h>
#include "ti_msp_dl_config.h"

static uint32_t get_pincm_index(GPIO_Regs *port, uint32_t pin)
{
    if (port == GPIOA) {
        if (pin == DL_GPIO_PIN_3) return IOMUX_PINCM8;
        if (pin == DL_GPIO_PIN_4) return IOMUX_PINCM9;
        if (pin == DL_GPIO_PIN_5) return IOMUX_PINCM10;
        if (pin == DL_GPIO_PIN_6) return IOMUX_PINCM11;
    } else if (port == GPIOB) {
        if (pin == DL_GPIO_PIN_13) return IOMUX_PINCM30;
        if (pin == DL_GPIO_PIN_14) return IOMUX_PINCM31;
        if (pin == DL_GPIO_PIN_15) return IOMUX_PINCM32;
    }
    return 0;
}

void hal_gpio_init_input(GPIO_Regs *port, uint32_t pin)
{
    uint32_t pincm_index = get_pincm_index(port, pin);
    DL_GPIO_initDigitalInputFeatures(pincm_index,
                                     DL_GPIO_INVERSION_DISABLE,
                                     DL_GPIO_RESISTOR_PULL_UP,
                                     DL_GPIO_HYSTERESIS_DISABLE,
                                     DL_GPIO_WAKEUP_DISABLE);
}

void hal_gpio_init_output(GPIO_Regs *port, uint32_t pin)
{
    uint32_t pincm_index = get_pincm_index(port, pin);
    DL_GPIO_initDigitalOutputFeatures(pincm_index,
                                      DL_GPIO_INVERSION_DISABLE,
                                      DL_GPIO_RESISTOR_NONE,
                                      DL_GPIO_DRIVE_STRENGTH_LOW,
                                      DL_GPIO_HIZ_DISABLE);
    DL_GPIO_clearPins(port, pin);
}

uint8_t hal_gpio_read(GPIO_Regs *port, uint32_t pin)
{
    return (DL_GPIO_readPins(port, pin) != 0) ? 1 : 0;
}

void hal_gpio_write(GPIO_Regs *port, uint32_t pin, uint8_t value)
{
    if (value) {
        DL_GPIO_setPins(port, pin);
    } else {
        DL_GPIO_clearPins(port, pin);
    }
}
