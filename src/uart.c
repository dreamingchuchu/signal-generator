/*
 * UART 串口命令解析
 *
 * 环形缓冲 + RX 中断 + 主循环轮询。
 * 命令 (大小写均可):
 *   F<频率>  例如 F200 F500 F1K F2K F20K F1000 F1500
 *   M0       LPF 模式
 *   M1       BPF 模式 (20kHz)
 */

#include "uart.h"
#include "ti_msp_dl_config.h"
#include <ti/driverlib/dl_uart_main.h>
#include <string.h>
#include <ctype.h>

#define RX_BUF_SIZE   64
#define LINE_BUF_SIZE 16

static volatile uint8_t rx_buf[RX_BUF_SIZE];
static volatile uint8_t rx_head = 0;
static volatile uint8_t rx_tail = 0;
static uint8_t  line_buf[LINE_BUF_SIZE];
static uint8_t  line_pos = 0;

/* ── 发送一个字节 (等 FIFO 有空, 超时放弃) ── */
static void uart_putc(uint8_t ch)
{
    uint32_t t = 50000;
    while (DL_UART_Main_isTXFIFOFull(UART_0_INST)) {
        if (--t == 0) return;
    }
    DL_UART_Main_transmitData(UART_0_INST, ch);
}

/* ── 发送字符串 ────────────────────────────── */
static void uart_puts(const char *s)
{
    while (*s) {
        uart_putc((uint8_t)*s++);
    }
}

/* ── UART 初始化 ────────────────────────────── */
void uart_init(void)
{
    NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
    rx_head = 0;
    rx_tail = 0;
    line_pos = 0;

    /* 启动消息: 确认串口工作 */
    uart_puts("\r\n=== MSPM0G3507 Signal Generator ===\r\n");
    uart_puts("F<Hz> = set freq  M0=LPF  M1=BPF\r\n\r\n");
}

/* ── RX 中断服务 ────────────────────────────── */
void UART_0_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_0_INST)) {
        case DL_UART_MAIN_IIDX_RX:
            rx_buf[rx_head] = DL_UART_Main_receiveData(UART_0_INST);
            rx_head = (rx_head + 1) % RX_BUF_SIZE;
            break;
        default:
            break;
    }
}

/* ── 读取一个字节 ───────────────────────────── */
static bool uart_getc(uint8_t *ch)
{
    if (rx_tail == rx_head) return false;
    *ch = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) % RX_BUF_SIZE;
    return true;
}

/* ── 解析频率字符串 ────────────────────────── */
static bool parse_freq(const char *s, uint32_t *freq)
{
    uint32_t num = 0;
    uint8_t i;

    for (i = 0; s[i] >= '0' && s[i] <= '9'; i++) {
        num = num * 10 + (uint32_t)(s[i] - '0');
    }
    if (i > 0 && s[i] == '\0') {
        *freq = num;
        return (num >= 1 && num <= 50000);
    }
    if (i > 0 && (s[i] == 'K' || s[i] == 'k') && s[i+1] == '\0') {
        *freq = num * 1000;
        return (*freq >= 1 && *freq <= 50000);
    }
    return false;
}

/* ── 解析一行命令 ───────────────────────────── */
static bool parse_line(uart_cmd_t *cmd)
{
    line_buf[line_pos] = '\0';
    for (uint8_t i = 0; i < line_pos; i++) {
        line_buf[i] = (uint8_t)toupper((int)line_buf[i]);
    }

    if (line_buf[0] == 'F' && line_pos > 1) {
        uint32_t f;
        if (parse_freq((char *)&line_buf[1], &f)) {
            cmd->type  = UART_CMD_FREQ;
            cmd->value = f;
            return true;
        }
    } else if (line_buf[0] == 'M' && line_pos == 2) {
        if (line_buf[1] == '0' || line_buf[1] == '1') {
            cmd->type  = UART_CMD_MODE;
            cmd->value = line_buf[1] - '0';
            return true;
        }
    }

    return false;
}

/* ── 主循环轮询 ─────────────────────────────── */
bool uart_poll(uart_cmd_t *cmd)
{
    uint8_t ch;
    cmd->type = UART_CMD_NONE;

    while (uart_getc(&ch)) {
        if (ch == '\r' || ch == '\n') {
            if (line_pos > 0) {
                bool ok = parse_line(cmd);
                line_pos = 0;
                if (ok) {
                    uart_puts("[OK]\r\n");
                    return true;
                }
            }
        } else if (ch == '\b' || ch == 0x7F) {
            if (line_pos > 0) line_pos--;
        } else if (line_pos < LINE_BUF_SIZE - 1) {
            line_buf[line_pos++] = ch;
        }
    }

    return false;
}
