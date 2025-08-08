/*
 * KEY.h
 *
 *  Created on: 2025年5月7日
 *      Author: fengjinxu
 */

#ifndef CODE_KEY_H_
#define CODE_KEY_H_
#include "zf_common_headfile.h"

//对按键消抖的一些宏定义
#define KEY_DOWN_TIME           10      //消抖确认按下时间
#define KEY_HOLD_TIME           50      //长按hold确认时间，最多253，否则需要修改 keytime 的类型

//定义按键消息FIFO大小，最多存多少次按键动作
#define KEY_MSG_FIFO_SIZE       20      //最多 255，否则需要修改key_msg_front/key_msg_rear类型

//key状态枚举定义
typedef enum
{
    KEY_DOWN  =   0,         //按键按下时对应电平
    KEY_UP    =   1,         //按键弹起时对应电平

    KEY_HOLD,               //长按按键(用于定时按键扫描)

} KEY_STATUS_e;

//按键消息FIFO状态
typedef enum
{
    KEY_MSG_EMPTY,      //没有按键消息
    KEY_MSG_NORMAL,     //正常，有按键消息，但不满
    KEY_MSG_FULL,       //按键消息满
} key_msg_e;

//按键消息结构体
typedef struct
{
    KEY_e           key;        //按键编号
    KEY_STATUS_e    status;     //按键状态
} KEY_MSG_t;

/////////////////变量声明
extern volatile KEY_MSG_t keymsg;

/////////////////函数声明
extern void    Key_init(KEY_e key);
extern KEY_STATUS_e key_get(KEY_e key);
extern void send_key_msg(KEY_MSG_t keymsg);
extern uint8 get_key_msg(KEY_MSG_t *keymsg);
extern void key_IRQHandler(void);
void key_IRQHandler_lianxv(void);

//按键测试
extern uint8 KEY_e_test[];
extern void key_test(void);

#endif /* CODE_KEY_H_ */
