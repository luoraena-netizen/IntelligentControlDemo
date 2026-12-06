#include "stm32f4xx.h"                  // Device header
#include "usart.h"
#include "my_main.h"
#include "tim.h"
#include <stdio.h>
void vTask1(void *pvParameters);
void my_main(void)
{
    HAL_TIM_Base_Start_IT(&htim6);
   // 底层端口初始化 LCD_Port_Init();
    // LCD初始化
    LCD_Init();
    // 触摸初始化 TP_Init();
    // 清屏为白色背景
    LCD_Clear(LCD_WHITE);
    xTaskCreate(vTask1, "Task1", 128, NULL, 1, NULL);
    vTaskStartScheduler();
    while (1)
    {
        
    }git
}

/* 串口重定向函数 */
int fputc(int ch, FILE *f)
{
    // Implement your UART transmission here
    HAL_UART_Transmit(&huart4, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

void vTask1(void *pvParameters)
{
    while (1)
    {
        // 在这里执行任务的操作
        printf("Hello, FreeRTOS!\r\n");
        vTaskDelay(pdMS_TO_TICKS(1000)); // 延时 1 秒
    }
}