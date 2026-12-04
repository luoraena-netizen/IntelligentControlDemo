#ifndef __LCD_CONFIG_H
#define __LCD_CONFIG_H

#include "stm32f4xx_hal.h"
#include "touch_TSC2046.h"
#include "lcd_port.h"
#include "ili9341.h"
// ====================== 屏幕配置 ======================
#define LCD_WIDTH       240U
#define LCD_HEIGHT      320U
// 默认方向 0=竖屏 240*320，和你LCD_SetDirection(0)对应
#define LCD_DEFAULT_DIR 0U

// ====================== TSC2046 触摸校准参数（你实测的值） ======================
#define TP_X_MIN        207U
#define TP_X_MAX        3897U
#define TP_Y_MIN        349U
#define TP_Y_MAX        3976U

// 触摸滤波系数：(old*3 + new)/4，0~4，越大越稳、越滞后
#define TP_FILTER_K     3U
// 触摸采样次数
#define TP_SAMPLE_CNT   4U

// ====================== SPI 延时（软件SPI，移植根据主频微调） ======================
#define TP_SPI_DELAY_CNT 20U

// ====================== 颜色宏，统一放这里，不再多处重复定义 ======================
#define LCD_WHITE       0xFFFFU
#define LCD_BLACK       0x0000U
#define LCD_BLUE        0x001FU
#define LCD_RED         0xF800U
#define LCD_GREEN       0x07E0U
#define LCD_CYAN        0x7FFFU
#define LCD_MAGENTA     0xF81FU
#define LCD_YELLOW      0xFFE0U

#endif
