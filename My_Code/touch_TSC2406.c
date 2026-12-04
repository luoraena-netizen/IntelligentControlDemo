#include "touch_TSC2046.h"
#include "lcd_config.h"

#define CMD_X   0xD0U
#define CMD_Y   0x90U

/**
 * @brief 软件SPI简单延时
 */
static void tp_spi_delay(void)
{
    for(volatile uint16_t i = 0; i < TP_SPI_DELAY_CNT; i++);
}

/**
 * @brief SPI单字节收发
 * @param tx 发送字节
 * @retval 收到字节
 */
static uint8_t tp_xfer(uint8_t tx)
{
    uint8_t rx = 0U;
    for (uint8_t i = 0U; i < 8U; i++)
    {
        if (tx & 0x80U) TP_MOSI_H();
        else            TP_MOSI_L();
        tx <<= 1U;
        TP_SCK_L(); tp_spi_delay();
        TP_SCK_H();
        rx <<= 1U;
        if (TP_MISO_READ()) rx |= 0x01U;
        tp_spi_delay();
    }
    return rx;
}

/**
 * @brief 读取触摸原始ADC值（未校准，用于触摸校准）
 * @param rx 输出：X通道原始ADC
 * @param ry 输出：Y通道原始ADC
 * @note 多次采样取平均，不做坐标映射
 * @example
 * @code
 * uint16_t r_x,r_y;
 * TP_ReadRaw(&r_x,&r_y);
 * @endcode
 */
void TP_ReadRaw(uint16_t *rx, uint16_t *ry)
{
    if(rx == NULL || ry == NULL) return;
    uint32_t sx = 0U, sy = 0U;
    for (uint8_t i = 0U; i < TP_SAMPLE_CNT; i++)
    {
        TP_CS_L();
        tp_xfer(CMD_X);
        uint8_t h = tp_xfer(0x00U);
        uint8_t l = tp_xfer(0x00U);
        TP_CS_H();
        sx += (((uint16_t)(h << 8U) | l) >> 3U);

        TP_CS_L();
        tp_xfer(CMD_Y);
        h = tp_xfer(0x00U);
        l = tp_xfer(0x00U);
        TP_CS_H();
        sy += (((uint16_t)(h << 8U) | l) >> 3U);
    }
    *rx = (uint16_t)(sx / TP_SAMPLE_CNT);
    *ry = (uint16_t)(sy / TP_SAMPLE_CNT);
}

/**
 * @brief 获取触摸像素坐标，带首帧丢弃+均值滤波，上层接口不变
 * @param x 输出：屏幕X像素坐标
 * @param y 输出：屏幕Y像素坐标
 * @retval 1=检测到触摸按下，0=无触摸
 * @note 上层调用方式和原来完全一致，无需修改main.c
 * @example
 * @code
 * if(TP_GetPoint(&tp_x, &tp_y) == 1)
 * {
 *     LCD_DrawPoint(tp_x, tp_y, LCD_RED);
 * }
 * @endcode
 */
uint8_t TP_GetPoint(uint16_t *x, uint16_t *y)
{
    // 指针空保护 ✅
    if(x == NULL || y == NULL)
        return 0;

    // IRQ高电平：松开，直接退出
    if (TP_IRQ_READ() == GPIO_PIN_SET)
        return 0;

    uint16_t r1x, r1y;
    uint16_t r2x, r2y;

    TP_ReadRaw(&r1x, &r1y);      // 第一帧，冲击噪声，直接扔掉
    HAL_Delay(2);
    if (TP_IRQ_READ() == GPIO_PIN_SET) // 读完第一帧就松手，无效
        return 0;
    TP_ReadRaw(&r2x, &r2y);      // 第二帧有效采样
    HAL_Delay(2);
    if (TP_IRQ_READ() == GPIO_PIN_SET)
        return 0;
    uint16_t r3x, r3y;
    TP_ReadRaw(&r3x, &r3y);      // 再加一帧，两帧有效做平均

    // 只用后面干净两帧，不再带上r1（修复原来逻辑错误）
    uint16_t adc_x_raw = (r2x + r3x) / 2U;
    uint16_t adc_y_raw = (r2y + r3y) / 2U;
    int16_t adc_x = (int16_t)adc_x_raw;
    int16_t adc_y = (int16_t)adc_y_raw;

    // 限幅
    if(adc_x < (int16_t)TP_X_MIN) adc_x = TP_X_MIN;
    if(adc_x > (int16_t)TP_X_MAX) adc_x = TP_X_MAX;
    if(adc_y < (int16_t)TP_Y_MIN) adc_y = TP_Y_MIN;
    if(adc_y > (int16_t)TP_Y_MAX) adc_y = TP_Y_MAX;

    // 分母为0保护 ✅
    if(TP_X_MAX <= TP_X_MIN || TP_Y_MAX <= TP_Y_MIN)
        return 0;

    uint16_t lcd_w = LCD_GetWidth();
    uint16_t lcd_h = LCD_GetHeight();
    // 屏幕宽高合法性保护 ✅
    if(lcd_w == 0 || lcd_h == 0)
        return 0;

    uint32_t tmp_x = ((uint32_t)(adc_x - TP_X_MIN) * (lcd_w - 1U)) / (TP_X_MAX - TP_X_MIN);
    uint32_t tmp_y = ((uint32_t)(adc_y - TP_Y_MIN) * (lcd_h - 1U)) / (TP_Y_MAX - TP_Y_MIN);

    // ========== 最简单：补偿180度倒置，只这两行 ==========
    *x = (lcd_w  - 1U) - tmp_x;
    *y = (lcd_h - 1U) - tmp_y;

    return 1;
}

/**
 * @brief TSC2046触摸模块初始化
 * @retval 1，初始化完成
 * @note IO由CubeMX配置，内部为空；移植时放SPI/IO初始化
 * @example
 * @code
 * TP_Init();
 * @endcode
 */
uint8_t TP_Init(void)
{
    return 1U;
}
