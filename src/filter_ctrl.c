#include "filter_ctrl.h"
#include "hal_gpio.h"
#include <ti/driverlib/dl_gpio.h>

void filter_init(void)
{
    hal_gpio_init_output(GPIOB, DL_GPIO_PIN_13);
    hal_gpio_init_output(GPIOB, DL_GPIO_PIN_14);
    hal_gpio_init_output(GPIOB, DL_GPIO_PIN_15);
    
    hal_gpio_write(GPIOB, DL_GPIO_PIN_13, 0);
    hal_gpio_write(GPIOB, DL_GPIO_PIN_14, 0);
    hal_gpio_write(GPIOB, DL_GPIO_PIN_15, 0);
}

void filter_set_type(filter_type_t type)
{
    if (type == FILTER_LPF) {
        hal_gpio_write(GPIOB, DL_GPIO_PIN_13, 0);
        hal_gpio_write(GPIOB, DL_GPIO_PIN_14, 0);
        hal_gpio_write(GPIOB, DL_GPIO_PIN_15, 0);
    } else {
        hal_gpio_write(GPIOB, DL_GPIO_PIN_13, 1);
        hal_gpio_write(GPIOB, DL_GPIO_PIN_14, 0);
        hal_gpio_write(GPIOB, DL_GPIO_PIN_15, 0);
    }
}