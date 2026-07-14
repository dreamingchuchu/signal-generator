#ifndef _HAL_GPIO_H_
#define _HAL_GPIO_H_

#include <stdint.h>
#include <ti/driverlib/dl_gpio.h>

void hal_gpio_init_input(GPIO_Regs *port, uint32_t pin);
void hal_gpio_init_output(GPIO_Regs *port, uint32_t pin);
uint8_t hal_gpio_read(GPIO_Regs *port, uint32_t pin);
void hal_gpio_write(GPIO_Regs *port, uint32_t pin, uint8_t value);

#endif