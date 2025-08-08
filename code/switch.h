/*
 * switch.h
 *
 *  Created on: 2025年5月7日
 *      Author: fengjinxu
 */

#ifndef CODE_SWITCH_H_
#define CODE_SWITCH_H_
#include "zf_common_headfile.h"

#define  GET_SWITCH1()  !gpio_get_level(P02_4)
#define  GET_SWITCH2()  !gpio_get_level(P10_2)
#define  GET_SWITCH3()  !gpio_get_level(P02_5)
#define  GET_SWITCH4()  !gpio_get_level(P02_6)
//////////////////枚举定义
//开关端口的枚举
typedef enum
{
    SWITCH_1,
    SWITCH_2,
    SWITCH_3,
    SWITCH_4,
    SWITCH_MAX,
}SWITCH_e;

//开关状态枚举
typedef enum
{
    SWITCH_ON = 1,         //拨码开启时对应电平
    SWITCH_OFF = 0,        //拨码关闭时对应电平
} SWITCH_STATUS_e;


////////////////函数声明
extern SWITCH_STATUS_e Switch_Get(SWITCH_e i);
extern void switch_init(void);

//测试
extern void switch_test(void);
#endif /* CODE_SWITCH_H_ */
