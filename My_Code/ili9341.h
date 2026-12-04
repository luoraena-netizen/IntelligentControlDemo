#ifndef __ILI9341_H
#define __ILI9341_H

#include "lcd_port.h"

void LCD_Init(void);
void LCD_SetDirection(uint8_t dir);
void LCD_Clear(uint16_t color);
void LCD_Fill(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
void LCD_DrawLine(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color);
void LCD_ShowChar(uint16_t x, uint16_t y, char ch, uint16_t fc, uint16_t bc, uint8_t scale, uint8_t mode);
void LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint16_t fc, uint16_t bc, uint8_t scale, uint8_t mode);
void LCD_ShowNum(uint16_t x, uint16_t y, int32_t num, uint8_t len, uint16_t fc, uint16_t bc, uint8_t scale, uint8_t mode);

// 获取当前宽高，上层不要直接硬写240/320，调用这个
uint16_t LCD_GetWidth(void);
uint16_t LCD_GetHeight(void);

#endif
