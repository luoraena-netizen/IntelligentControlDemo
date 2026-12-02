#include "stm32f4xx.h"                  // Device header
#include "usart.h"
#include <stdio.h>
void my_main(void)
{
    
    while (1)
    {
    }
}

int fputc(int ch, FILE *f)
{
    // Implement your UART transmission here
    HAL_UART_Transmit(&huart4, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}