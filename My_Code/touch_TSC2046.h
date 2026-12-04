#ifndef __TSC2046_H
#define __TSC2046_H

#include "lcd_port.h"

uint8_t TP_Init(void);
// 返回 1=有效触摸，0=无触摸；x/y:屏幕像素坐标 0~239 / 0~319
uint8_t TP_GetPoint(uint16_t *x, uint16_t *y);
// 读取原始ADC（校准的时候用）
void TP_ReadRaw(uint16_t *rx, uint16_t *ry);

#endif
