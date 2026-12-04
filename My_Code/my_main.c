#include "stm32f4xx.h"                  // Device header
#include "usart.h"
#include "tim.h"
#include <stdio.h>
#include "my_key.h"
#include "lcd_config.h"
void my_main(void)
{
    HAL_TIM_Base_Start_IT(&htim6);
   // 底层端口初始化 LCD_Port_Init();
    // LCD初始化
    LCD_Init();
    // 触摸初始化 TP_Init();
    // 清屏为白色背景
    LCD_Clear(LCD_WHITE);

    while (1)
    {
        
    }
}


/* 定时器回调函数 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim==&htim6)
    {
		Key_Tick();
    }
}
/* 串口重定向函数 */
int fputc(int ch, FILE *f)
{
    // Implement your UART transmission here
    HAL_UART_Transmit(&huart4, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}