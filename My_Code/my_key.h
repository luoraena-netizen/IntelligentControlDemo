#ifndef __MY_KEY_H
#define __MY_KEY_H

/* 需要更改的部分 */
#define KEY_COUNT                2   //按键数量 

#define KEY1_PIN                 GPIO_PIN_15
#define KEY1_GPIO_PORT           GPIOA

#define KEY2_PIN                 GPIO_PIN_6
#define KEY2_GPIO_PORT           GPIOE

#define KEY1  0
#define KEY2  1

/* ****************************************** */
#define KEY_PRESS                0
#define KEY_NOPRESS              1
/* 如果需要可以根据使用的操作进行裁剪 */
typedef enum {
	KEY_EVENT_NONE=0,
    KEY_EVENT_HOLD=0x01,         //正按住
    KEY_EVENT_DOWN=0x02,         //按下时刻
    KEY_EVENT_UP=0x04,           //松开瞬间  ...前三个是电平事件
    KEY_EVENT_SINGLE=0x08,       //短按
    KEY_EVENT_DOUBLE=0x10,		 //双击
    KEY_EVENT_LONG=0x20,         //长按
    KEY_EVENT_REPEAT=0x40         //重复      ...时间阈值触发事件(高级功能)
} KEY_EVENT;
/* 状态机的状态 */
typedef enum{
    KEY_IDLE=0,                   // 空闲，检测是否有按下
    KEY_SINGLE=1,                 // 检测到单击，等待松开
    KEY_DOUBLE=2,                 // 检测到双击，等待松开
    KEY_LONG=3,                   // 检测到长按，等待松开
    KEY_REPEAT=4,                 // 检测到重复按下，等待松开
} KEY_STATE;

void Key_Clear_index(uint8_t index);

void Key_Clear(void);

void Key_Tick(void);

uint8_t Key_GetState(uint8_t index);

uint8_t Key_Check(uint8_t index, uint8_t Event);

#endif // __MY_KEY_H 

