/*
 * I2C 驱动 — 硬件 I2C 轮询方式
 *
 * 照搬 EyeHateI/MSPM0G3507_IIC_OLED (GitHub) 已验证写法。
 * PA28=SDA, PA31=SCL, I2C0, 从机地址 0x3C。
 */

#include "hal_i2c.h"
#include "ti_msp_dl_config.h"
#include <ti/driverlib/dl_i2c.h>

#define OLED_ADDR  0x3C

void hal_i2c_init(void)
{
    /* I2C 由 SYSCFG_DL_init() 完成初始化 */
}

/*
 * 与 GitHub 原版 I2C_WriteByte 完全一致的流程:
 *   等空闲 → 启动传输 → 填 FIFO → 等 BUSY_BUS → 查错误
 */
bool hal_i2c_write(uint8_t addr, const uint8_t *data, uint16_t len)
{
    (void)addr; /* I2C 地址已硬编码为 OLED_ADDR */

    /* 等总线空闲 */
    while (!(DL_I2C_getControllerStatus(I2C_OLED_INST)
           & DL_I2C_CONTROLLER_STATUS_IDLE));

    /* 先启动传输 (自动生成 START + 地址 + STOP) */
    DL_I2C_startControllerTransfer(I2C_OLED_INST, OLED_ADDR,
        DL_I2C_CONTROLLER_DIRECTION_TX, len);

    /* 再填 TX FIFO */
    DL_I2C_fillControllerTXFIFO(I2C_OLED_INST, data, len);

    /* 等传输完成 (注意: BUSY_BUS, 不是 BUSY) */
    while (DL_I2C_getControllerStatus(I2C_OLED_INST)
           & DL_I2C_CONTROLLER_STATUS_BUSY_BUS);

    /* 检查错误 */
    if (DL_I2C_getControllerStatus(I2C_OLED_INST)
        & DL_I2C_CONTROLLER_STATUS_ERROR) {
        DL_I2C_resetControllerTransfer(I2C_OLED_INST);
        return false;
    }

    return true;
}

void hal_i2c_wait_complete(void)
{
    while (DL_I2C_getControllerStatus(I2C_OLED_INST)
           & DL_I2C_CONTROLLER_STATUS_BUSY_BUS);
}
