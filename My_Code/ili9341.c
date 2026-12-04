#include "ili9341.h"
#include "lcd_font.h"

static uint16_t s_width  = LCD_WIDTH;
static uint16_t s_height = LCD_HEIGHT;

static inline void LCD_WrCmd(uint8_t cmd)   { LCD_REG = (uint16_t)cmd; }
static inline void LCD_WrDat16(uint16_t dat){ LCD_RAM = dat; }
static inline void LCD_WrDat8(uint8_t dat)  { LCD_RAM = (uint16_t)dat; }

/**
 * @brief 获取屏幕当前宽度（随屏幕方向动态更新）
 * @retval 当前有效像素宽度
 * @example
 * @code
 * uint16_t w = LCD_GetWidth();
 * @endcode
 */
uint16_t LCD_GetWidth(void)
{
    return s_width;
}

/**
 * @brief 获取屏幕当前高度（随屏幕方向动态更新）
 * @retval 当前有效像素高度
 * @example
 * @code
 * uint16_t h = LCD_GetHeight();
 * @endcode
 */
uint16_t LCD_GetHeight(void)
{
    return s_height;
}

/**
 * @brief 设置ILI9341屏幕扫描方向，切换横竖屏
 * @param dir 方向编号 0/1/2/3
 * @note 0:竖屏240*320  1:横屏320*240  2:镜像竖屏 3:镜像横屏；非法值默认0
 * @example
 * @code
 * LCD_SetDirection(0); // 竖屏
 * LCD_SetDirection(1); // 横屏
 * @endcode
 */
void LCD_SetDirection(uint8_t dir)
{
    switch (dir)
    {
        case 0:
            LCD_WrCmd(0x36); LCD_WrDat8(0x48);
            s_width  = 240U;
            s_height = 320U;
            break;
        case 1:
            LCD_WrCmd(0x36); LCD_WrDat8(0x28);
            s_width  = 320U;
            s_height = 240U;
            break;
        case 2:
            LCD_WrCmd(0x36); LCD_WrDat8(0x88);
            s_width  = 240U;
            s_height = 320U;
            break;
        case 3:
            LCD_WrCmd(0x36); LCD_WrDat8(0xE8);
            s_width  = 320U;
            s_height = 240U;
            break;
        default:
            LCD_WrCmd(0x36); LCD_WrDat8(0x48);
            s_width  = 240U;
            s_height = 320U;
            break;
    }
}

/**
 * @brief ILI9341屏幕初始化，硬件复位+寄存器配置+开启背光
 * @example
 * @code
 * LCD_Init();
 * LCD_Clear(LCD_WHITE);
 * @endcode
 */
void LCD_Init(void)
{
    LCD_RST_L();
    HAL_Delay(20);
    LCD_RST_H();
    HAL_Delay(120);

    LCD_WrCmd(0xCF); LCD_WrDat8(0x00); LCD_WrDat8(0xC1); LCD_WrDat8(0x30);
    LCD_WrCmd(0xED); LCD_WrDat8(0x64); LCD_WrDat8(0x03); LCD_WrDat8(0x12); LCD_WrDat8(0x81);
    LCD_WrCmd(0xE8); LCD_WrDat8(0x85); LCD_WrDat8(0x00); LCD_WrDat8(0x78);
    LCD_WrCmd(0xCB); LCD_WrDat8(0x39); LCD_WrDat8(0x2C); LCD_WrDat8(0x00); LCD_WrDat8(0x34); LCD_WrDat8(0x06);
    LCD_WrCmd(0xF7); LCD_WrDat8(0x20);
    LCD_WrCmd(0xEA); LCD_WrDat8(0x00); LCD_WrDat8(0x00);
    LCD_WrCmd(0xC0); LCD_WrDat8(0x23);
    LCD_WrCmd(0xC1); LCD_WrDat8(0x10);
    LCD_WrCmd(0xC5); LCD_WrDat8(0x3E); LCD_WrDat8(0x28);
    LCD_WrCmd(0xC7); LCD_WrDat8(0x86);

    LCD_SetDirection(LCD_DEFAULT_DIR);
    LCD_WrCmd(0x3A); LCD_WrDat8(0x55);
    LCD_WrCmd(0xB1); LCD_WrDat8(0x00); LCD_WrDat8(0x18);
    LCD_WrCmd(0xB6); LCD_WrDat8(0x08); LCD_WrDat8(0x82); LCD_WrDat8(0x27);
    LCD_WrCmd(0xF2); LCD_WrDat8(0x00);
    LCD_WrCmd(0x26); LCD_WrDat8(0x01);

    LCD_WrCmd(0xE0);
    LCD_WrDat8(0x0F); LCD_WrDat8(0x31); LCD_WrDat8(0x2B); LCD_WrDat8(0x0C); LCD_WrDat8(0x0E); LCD_WrDat8(0x08);
    LCD_WrDat8(0x4E); LCD_WrDat8(0xF1); LCD_WrDat8(0x37); LCD_WrDat8(0x07); LCD_WrDat8(0x10); LCD_WrDat8(0x03);
    LCD_WrDat8(0x0E); LCD_WrDat8(0x09); LCD_WrDat8(0x00);
    LCD_WrCmd(0xE1);
    LCD_WrDat8(0x00); LCD_WrDat8(0x0E); LCD_WrDat8(0x14); LCD_WrDat8(0x03); LCD_WrDat8(0x11); LCD_WrDat8(0x07);
    LCD_WrDat8(0x31); LCD_WrDat8(0xC1); LCD_WrDat8(0x48); LCD_WrDat8(0x08); LCD_WrDat8(0x0F); LCD_WrDat8(0x0C);
    LCD_WrDat8(0x31); LCD_WrDat8(0x36); LCD_WrDat8(0x0F);

    LCD_WrCmd(0x11);
    HAL_Delay(120);
    LCD_WrCmd(0x29);
    LCD_BL_H();
}

/**
 * @brief 全屏填充单一RGB565颜色
 * @param color RGB565颜色值
 * @example
 * @code
 * LCD_Clear(LCD_WHITE);
 * LCD_Clear(LCD_BLACK);
 * @endcode
 */
void LCD_Clear(uint16_t color)
{
    LCD_Fill(0U, 0U, s_width - 1U, s_height - 1U, color);
}

/**
 * @brief 矩形区域填充颜色
 * @param x1,y1 矩形左上角坐标
 * @param x2,y2 矩形右下角坐标
 * @param color RGB565颜色
 * @note 自带越界保护；x1>x2/y1>y2会自动交换
 * @example
 * @code
 * LCD_Fill(10,10,100,80,LCD_BLUE);
 * @endcode
 */
void LCD_Fill(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    if (x1 >= s_width || y1 >= s_height)
        return;
    if (x2 >= s_width)  x2 = s_width - 1U;
    if (y2 >= s_height) y2 = s_height - 1U;
    if (x1 > x2) { uint16_t t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { uint16_t t = y1; y1 = y2; y2 = t; }

    LCD_WrCmd(0x2A);
    LCD_WrDat8((x1 >> 8) & 0xFFU);
    LCD_WrDat8(x1 & 0xFFU);
    LCD_WrDat8((x2 >> 8) & 0xFFU);
    LCD_WrDat8(x2 & 0xFFU);

    LCD_WrCmd(0x2B);
    LCD_WrDat8((y1 >> 8) & 0xFFU);
    LCD_WrDat8(y1 & 0xFFU);
    LCD_WrDat8((y2 >> 8) & 0xFFU);
    LCD_WrDat8(y2 & 0xFFU);

    LCD_WrCmd(0x2C);
    uint32_t cnt = (uint32_t)(x2 - x1 + 1U) * (y2 - y1 + 1U);
    volatile uint16_t *p = &LCD_RAM;
    while (cnt--)
    {
        *p = color;
    }
}

/**
 * @brief 在指定坐标绘制一个像素点
 * @param x 横坐标
 * @param y 纵坐标
 * @param color RGB565颜色
 * @note 坐标越界直接return，不操作屏幕
 * @example
 * @code
 * LCD_DrawPoint(120,160,LCD_RED);
 * @endcode
 */
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= s_width || y >= s_height)
        return;

    LCD_WrCmd(0x2A);
    LCD_WrDat8((x >> 8) & 0xFFU);
    LCD_WrDat8(x & 0xFFU);
    LCD_WrDat8((x >> 8) & 0xFFU);
    LCD_WrDat8(x & 0xFFU);

    LCD_WrCmd(0x2B);
    LCD_WrDat8((y >> 8) & 0xFFU);
    LCD_WrDat8(y & 0xFFU);
    LCD_WrDat8((y >> 8) & 0xFFU);
    LCD_WrDat8(y & 0xFFU);

    LCD_WrCmd(0x2C);
    LCD_WrDat16(color);
}

/**
 * @brief Bresenham算法绘制直线
 * @param x1,y1 起点坐标
 * @param x2,y2 终点坐标
 * @param color RGB565颜色
 * @note 自带屏幕裁剪，超出屏幕的点自动吸附到屏幕边界
 * @example
 * @code
 * LCD_DrawLine(0,0,239,319,LCD_GREEN);
 * @endcode
 */
void LCD_DrawLine(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color)
{
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 < 0) x2 = 0;
    if (y2 < 0) y2 = 0;
    if (x1 >= (int16_t)s_width)  x1 = (int16_t)s_width - 1;
    if (y1 >= (int16_t)s_height) y1 = (int16_t)s_height - 1;
    if (x2 >= (int16_t)s_width)  x2 = (int16_t)s_width - 1;
    if (y2 >= (int16_t)s_height) y2 = (int16_t)s_height - 1;

    int16_t dx = (x2 > x1) ? (x2 - x1) : (x1 - x2);
    int16_t dy = (y2 > y1) ? (y2 - y1) : (y1 - y2);
    int16_t sx = (x1 < x2) ? 1 : -1;
    int16_t sy = (y1 < y2) ? 1 : -1;
    int16_t err = dx - dy;
    while (1)
    {
        LCD_DrawPoint((uint16_t)x1, (uint16_t)y1, color);
        if (x1 == x2 && y1 == y2) break;
        int16_t e2 = err * 2;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 <  dx) { err += dx; y1 += sy; }
    }
}

/**
 * @brief 显示单个5x7 ASCII字符
 * @param x,y 字符左上角起点
 * @param ch 字符，仅支持0x20~0x7E可见ASCII
 * @param fc 前景色
 * @param bc 背景色
 * @param scale 放大倍数 1,2,3...
 * @param mode 0=带背景覆盖 1=透明叠加
 * @example
 * @code
 * LCD_ShowChar(10,10,'A',LCD_RED,LCD_WHITE,2,0);
 * @endcode
 */
void LCD_ShowChar(uint16_t x, uint16_t y, char ch, uint16_t fc, uint16_t bc, uint8_t scale, uint8_t mode)
{
    if (scale < 1U) scale = 1U;
    if (ch < 0x20 || ch > 0x7E) ch = ' ';
    const uint8_t *p = &font5x7[(ch - 0x20U) * 5U];

    uint16_t w = 5U * scale;
    uint16_t h = 7U * scale;
    if(x + w > s_width || y + h > s_height) return;

    if (mode == 0U)
    {
        LCD_Fill(x, y, x + w - 1U, y + h - 1U, bc);
    }

    for (uint8_t col = 0U; col < 5U; col++)
    {
        uint8_t d = p[col];
        for (uint8_t row = 0U; row < 7U; row++)
        {
            if (d & (1U << row))
            {
                if (scale == 1U)
                {
                    LCD_DrawPoint(x + col, y + row, fc);
                }
                else
                {
                    LCD_Fill(x + col * scale, y + row * scale,
                             x + col * scale + scale - 1U, y + row * scale + scale - 1U, fc);
                }
            }
        }
    }
}

/**
 * @brief 显示字符串，支持\n自动换行
 * @param x,y 起始坐标
 * @param str 字符串指针
 * @param fc 前景色
 * @param bc 背景色
 * @param scale 放大倍数
 * @param mode 0=覆盖背景 1=透明叠加
 * @note 空指针直接return，防止HardFault
 * @example
 * @code
 * LCD_ShowString(10,20,"Hello\nTest",LCD_BLACK,LCD_WHITE,2,0);
 * @endcode
 */
void LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint16_t fc, uint16_t bc, uint8_t scale, uint8_t mode)
{
    if(str == NULL) return;
    uint16_t cx = x, cy = y;
    while (*str)
    {
        if (*str == '\n')
        {
            cx = x;
            cy += 8U * scale;
            str++;
            continue;
        }
        LCD_ShowChar(cx, cy, *str, fc, bc, scale, mode);
        cx += 6U * scale;
        str++;
    }
}

/**
 * @brief 显示整数，支持负数，固定长度输出
 * @param x,y 起始坐标
 * @param num 待显示数字 int32
 * @param len 固定显示长度，不足补空格
 * @param fc 前景色
 * @param bc 背景色
 * @param scale 放大倍数
 * @param mode 0=覆盖背景 1=透明
 * @example
 * @code
 * LCD_ShowNum(10,40,123,4,LCD_BLUE,LCD_WHITE,2,0);
 * LCD_ShowNum(10,70,-45,4,LCD_RED,LCD_WHITE,2,0);
 * @endcode
 */
void LCD_ShowNum(uint16_t x, uint16_t y, int32_t num, uint8_t len, uint16_t fc, uint16_t bc, uint8_t scale, uint8_t mode)
{
    char buf[16];
    uint8_t neg = 0U;
    uint8_t i = 0U;
    if (num < 0)
    {
        neg = 1U;
        num = -num;
    }
    if (num == 0)
    {
        buf[i++] = '0';
    }
    while (num > 0)
    {
        buf[i++] = '0' + (num % 10);
        num = num / 10;
    }
    if (neg)
    {
        buf[i++] = '-';
    }
    while (i < len)
    {
        buf[i++] = ' ';
    }
    buf[i] = '\0';
    for (uint8_t a = 0U, b = i - 1U; a < b; a++, b--)
    {
        char t = buf[a]; buf[a] = buf[b]; buf[b] = t;
    }
    LCD_ShowString(x, y, buf, fc, bc, scale, mode);
}
