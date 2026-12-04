#ifndef __LCD_PORT_H
#define __LCD_PORT_H

#include "stm32f4xx_hal.h"
#include "lcd_config.h"

// FSMC 地址配置
#define LCD_BASE_ADDR   ((uint32_t)0x6C000000)
#define LCD_RS_OFFSET   (0x80)                 // RS接A6，16bit半字寻址
#define LCD_REG         (*(volatile uint16_t *)(LCD_BASE_ADDR))
#define LCD_RAM         (*(volatile uint16_t *)(LCD_BASE_ADDR + LCD_RS_OFFSET))

// 背光、复位
#define LCD_BL_H()      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET)
#define LCD_BL_L()      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET)
#define LCD_RST_H()     HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_SET)
#define LCD_RST_L()     HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_RESET)

// TSC2046 软件SPI引脚
#define TP_SCK_H()      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET)
#define TP_SCK_L()      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET)
#define TP_MOSI_H()     HAL_GPIO_WritePin(GPIOF, GPIO_PIN_11, GPIO_PIN_SET)
#define TP_MOSI_L()     HAL_GPIO_WritePin(GPIOF, GPIO_PIN_11, GPIO_PIN_RESET)
#define TP_CS_H()       HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET)
#define TP_CS_L()       HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET)
#define TP_MISO_READ()  HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2)
#define TP_IRQ_READ()   HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_1)

void LCD_Port_Init(void);

#endif
