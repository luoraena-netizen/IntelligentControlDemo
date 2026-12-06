#include "stm32f4xx.h"                  // Device header
#include "my_key.h"
// ====================== 只读配置======================
//可以根据扫描周期(5)调整（机械抖动一般为5-20ms）
#define KEY_SHORT_THR     4    // 消抖阈值-->>5ms周期-->>20ms
#define KEY_DOUBLE_THR    60   // 双击阈值,如果没有双击事件，将阈值调整为0（避免延缓单击的判断）
#define KEY_LONG_THR      400   // 长按触发阈值
#define KEY_LONG_REPEAT   20    // 长按后重复触发阈值
KEY_EVENT key_event[KEY_COUNT]; //按键事件的标志
KEY_STATE key_state[KEY_COUNT];//状态机的标志
uint16_t key_time[KEY_COUNT]; // 每个按键计时，单位是扫描周期

/* 主函数使用实例 */
/* if (Key_Check(KEY1, KEY_EVENT_SINGLE)||Key_Check(KEY1,KEY_EVENT_REPEAT))
{
    Key_Clear();
} */

// ==================多模式切换时要重置按键，避免不同模式间按键混乱=======================
//清除对应按键的事件标志
void Key_Clear_index(uint8_t index){
   key_event[index] = KEY_EVENT_NONE;
}
//保险点就调用一次按键执行对应事件后就清零所有的，//避免响应多事件，处理先发生的
void Key_Clear(void){
    uint8_t i;
    for (i = 0; i < KEY_COUNT; i++) {
        key_event[i] = KEY_EVENT_NONE;
    }
}

void Key_Tick(void)
{
    uint8_t i;
    static uint8_t Count=0;
    static uint8_t CurrState[KEY_COUNT], LastCurrState[KEY_COUNT];
    for (i = 0; i < KEY_COUNT; i ++)
	{
		if (key_time[i] > 0)
		{
			key_time[i] --;
		}
	}
    Count++; /* 进入5ms中断 */
    if(Count%KEY_SHORT_THR==0) /* 20ms查询一次 */
    {
        for(i=0;i<KEY_COUNT;i++)
        {
            LastCurrState [i]= CurrState[i];
            CurrState[i] = Key_GetState(i);
            if (CurrState[i] == KEY_PRESS)
            {
                key_event[i] |= KEY_EVENT_HOLD;
            }
            else
            {
                key_event[i] &= ~KEY_EVENT_HOLD;
            }
            if (CurrState[i] == KEY_PRESS&& LastCurrState[i] == KEY_NOPRESS)
			{
				key_event[i] |= KEY_EVENT_DOWN;
			}
			if (CurrState[i] == KEY_NOPRESS && LastCurrState[i] == KEY_PRESS)
			{
				key_event[i] |= KEY_EVENT_UP;
			}

            switch(key_state[i])
            {
                case KEY_IDLE:
                    if (CurrState[i] == KEY_PRESS)
                    {
                        key_state[i] = KEY_LONG;
                        key_time[i] = KEY_LONG_THR;
                    }
                    break;
                case KEY_LONG:
                    if (CurrState[i] == KEY_NOPRESS)
                    {
                        key_state[i] = KEY_DOUBLE;
                        key_time[i] = KEY_DOUBLE_THR;
                    }
                    else  if (key_time[i] == 0)
                    {
                        key_state[i] = KEY_REPEAT;
                        key_time[i] = KEY_LONG_REPEAT;
                        key_event[i] |= KEY_EVENT_LONG;
                    }
                    break;
                case KEY_REPEAT:
                    if (CurrState[i] == KEY_NOPRESS)
                    {
                        key_state[i] = KEY_IDLE;
                    }
                    else  if (key_time[i] == 0)
                    {
                        key_time[i] = KEY_LONG_REPEAT;
                        key_event[i] |= KEY_EVENT_REPEAT;
                        key_state[i] = KEY_REPEAT;
                    }
                    break;
                case KEY_DOUBLE:
                    if (CurrState[i] == KEY_PRESS)
                    {
                        key_state[i] = KEY_SINGLE;
                        key_event[i] |= KEY_EVENT_DOUBLE;
                    }
                    else if (key_time[i] == 0)
                    {
                        key_state[i] = KEY_IDLE;
                        key_event[i] |= KEY_EVENT_SINGLE;
                    }
                    break;
                case KEY_SINGLE:
                    if (CurrState[i] == KEY_NOPRESS)
                    {
                        key_state[i] = KEY_IDLE;
                    }
                    break;
                default:
                    key_state[i] = KEY_IDLE;
                    break;
            }

        }
    }
}

uint8_t Key_GetState(uint8_t index)
{
    if(index==KEY1)
    {
        if (HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_PIN) == GPIO_PIN_RESET)
        {
            return KEY_PRESS; 
        }
    }
    else if(index==KEY2)
    {
        if (HAL_GPIO_ReadPin(KEY2_GPIO_PORT, KEY2_PIN) == GPIO_PIN_RESET)
        {
            return KEY_PRESS; 
        }
    }
    /* else... */
    return KEY_NOPRESS; 
}

uint8_t Key_Check(uint8_t index, uint8_t Event)
{
	if (key_event[index] & Event)
	{
		if (Event != KEY_EVENT_HOLD)
		{
			key_event[index] &= ~Event;
		}
		return 1;
	}
	return 0;
}
