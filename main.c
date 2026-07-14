/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <ti/driverlib/m0p/dl_interrupt.h>
#include "ti_msp_dl_config.h"
#include "dds_engine.h"
#include "button.h"
#include "state_manager.h"
#include "oled_driver.h"
#include "common.h"
#include "systick.h"
#include "uart.h"
#include "filter_ctrl.h"
#include "bpf_sampling.h"

void TIMER_0_INST_IRQHandler(void)
{
    dds_timer_isr();
}

int main(void)
{
    SYSCFG_DL_init();
    
    systick_init();
    dds_init();
    button_init();
    state_init();
    filter_init();
    oled_init();
    uart_init();
    bpf_sampling_init();

    dds_start();
    
    oled_update_display(state_get_mode(), dds_get_frequency(), state_get_filter());
    
    while (1) {
        bool need_update = false;

        button_scan();

        /* 按键 → 走 state_manager */
        button_event_t event = button_get_event();
        if (event != BTN_NONE) {
            state_process_event(event);
            need_update = true;
        }

        /* 串口命令 */
        uart_cmd_t cmd;
        if (uart_poll(&cmd)) {
            if (cmd.type == UART_CMD_FREQ) {
                dds_set_frequency(cmd.value);
                need_update = true;
            } else if (cmd.type == UART_CMD_MODE) {
                state_set_mode(cmd.value ? MODE_BPF : MODE_LPF);
                need_update = true;
            }
        }

        /* 有变更才刷新: 模式=state, 频率=DDS 实际值 */
        if (need_update) {
            oled_update_display(state_get_mode(),
                dds_get_frequency(), state_get_filter());
        }
    }
}
