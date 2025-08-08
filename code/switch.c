/*
 * switch.c
 *
 *  Created on: 2025年5月7日
 *      Author: fengjinxu
 */

#include "switch.h"

/////////////拨码开关端口引脚定义
gpio_pin_enum SWITCH_PTxn[SWITCH_MAX] = {P02_4,P10_2,P02_5,P02_6};

//拨码开关初始化
void switch_init()
{
    uint8 i = SWITCH_MAX;

    //初始化全部 按键
    while(i--)
    {
        gpio_init(SWITCH_PTxn[i], GPI, 0, GPO_PUSH_PULL);
    }
}

//获取按键状态
SWITCH_STATUS_e Switch_Get(SWITCH_e i)
{
    if(gpio_get_level(SWITCH_PTxn[i]) == SWITCH_OFF)
    {
        return SWITCH_OFF;
    }
    return SWITCH_ON;
}

//按键测试
void switch_test()
{
    if(GET_SWITCH1() || GET_SWITCH2() || GET_SWITCH3() || GET_SWITCH4())
    {
        BEEP_on();
        system_delay_ms(100);
        BEEP_off();
    }
}


