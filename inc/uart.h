#ifndef _UART_H_
#define _UART_H_

#include <stdint.h>
#include <stdbool.h>

/* 命令类型 */
typedef enum {
    UART_CMD_NONE = 0,
    UART_CMD_FREQ,   /* F200, F500, F1K, F2K, F20K */
    UART_CMD_MODE,   /* M0=LPF, M1=BPF */
} uart_cmd_type_t;

/* 解析结果 */
typedef struct {
    uart_cmd_type_t type;
    uint32_t value;  /* 频率 Hz 或 模式 0/1 */
} uart_cmd_t;

void uart_init(void);
bool uart_poll(uart_cmd_t *cmd);

#endif
