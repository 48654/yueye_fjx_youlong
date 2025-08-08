/*
 * KEY.c
 *
 *  Created on: 2025年5月7日
 *      Author: fengjinxu
 */
#include "KEY.h"
volatile KEY_MSG_t keymsg = {KEY_B, KEY_UP};  //按键消息结构体

//引脚声明
//上，下，左，右，选择，发车
gpio_pin_enum KEY_PTxn[KEY_MAX] = {P20_10, P20_8,  P20_6, P20_7, P20_9, P15_4};

//按键初始化
void    Key_init(KEY_e key)
{
    if(key < KEY_MAX)
    {
        gpio_init(KEY_PTxn[key], GPI, 1, GPI_PULL_UP);
    }
    else
    {
        key = KEY_MAX;

        //初始化全部 按键
        while(key--)
        {
            gpio_init(KEY_PTxn[key], GPI, 1, GPI_PULL_UP);
        }
    }
}

//按键状态的获取,带延时消抖

KEY_STATUS_e key_get(KEY_e key)
{
    if(gpio_get_level(KEY_PTxn[key]) == KEY_DOWN)
    {
//        system_delay_ms(10);
        //祖传代码这个if判断有问题，不知道培训的有没有
//        if( gpio_get_level(KEY_PTxn[key]) == KEY_DOWN)
//        {
            return KEY_DOWN;
//        }
    }
    return KEY_UP;
}

///////////////////////////////////////////////接下来的代码是按键定时检测
KEY_MSG_t           key_msg[KEY_MSG_FIFO_SIZE];             //按键消息FIFO
//key_msg_rear指发送的第几个按键消息
//key_msg_front指获取到的第几个按键消息
volatile uint8      key_msg_front = 0, key_msg_rear = 0;    //接收FIFO的指针
volatile uint8      key_msg_flag = KEY_MSG_EMPTY;           //按键消息FIFO状态


//发送按键消息到FIFO
void send_key_msg(KEY_MSG_t keymsg)
{
    uint8 tmp;
    //保存在FIFO内
    if(key_msg_flag == KEY_MSG_FULL)
    {
        //满了直接不处理
        return ;//这里return起到终止函数运行的作用
    }
    key_msg[key_msg_rear].key = keymsg.key;
    key_msg[key_msg_rear].status = keymsg.status;

    key_msg_rear++;
    if(key_msg_rear >= KEY_MSG_FIFO_SIZE)
    {
        key_msg_rear = 0;                       //重头开始
    }

    tmp = key_msg_rear;
    if(tmp == key_msg_front)                   //这里指存储的按键信息数=已经读取的按键信息数
    {
        key_msg_flag = KEY_MSG_FULL;
    }
    else
    {
        key_msg_flag = KEY_MSG_NORMAL;
    }
}

//从FIFO里获取按键消息
//1为获取成功，0为没获取到按键消息
//参数为按键消息结构体
uint8 get_key_msg(KEY_MSG_t *keymsg)
{
    uint8 tmp;

    if(key_msg_flag == KEY_MSG_EMPTY)               //按键消息FIFO为空，直接返回0
    {
        return 0;
    }
    /**********************出队**********************/
    keymsg->key = key_msg[key_msg_front].key;       //从FIFO队首中获取按键值
    keymsg->status = key_msg[key_msg_front].status; //从FIFO队首中获取按键类型

    key_msg_front++;                                //FIFO队首指针加1，指向下一个消息
    /************************************************/

    if(key_msg_front >= KEY_MSG_FIFO_SIZE)          //FIFO指针队首溢出则从0开始计数
    {
        key_msg_front = 0;                          //重头开始计数（循环利用数组）
    }

    tmp = key_msg_rear;
    if(key_msg_front == tmp)                        //比较队首和队尾是否一样，一样则表示FIFO已空了
    {
        key_msg_flag = KEY_MSG_EMPTY;
    }
    else
    {
        key_msg_flag = KEY_MSG_NORMAL;
    }

    return 1;
}

//定时检测key状态
//放到中断中，10ms执行一次
void key_IRQHandler(void)
{
    KEY_e   keynum;
    static uint8 keytime[KEY_MAX] = {0};                          //静态数组，保存各数组按下时间

    KEY_MSG_t keymsg;                                  //按键消息

    for(keynum = (KEY_e)0 ; keynum < KEY_MAX; keynum ++)    //每个按键轮询
    {
        if(key_get(keynum) == KEY_DOWN)                     //判断按键是否按下
        {
            keytime[keynum]++;                              //按下时间累加

            if(keytime[keynum] <= KEY_DOWN_TIME)            //判断时间是否没超过消抖确认按下时间
            {
                continue;                                   //没达到，则继续等待
            }
            else if(keytime[keynum] == (KEY_DOWN_TIME + 1) )  //判断时间是否为消抖确认按下时间
            {
                //确认按键按下
                keymsg.key = keynum;
                keymsg.status = KEY_DOWN;
                send_key_msg(keymsg);                       //把按键值和按键类型发送消息到FIFO
            }
        }
        else
        {
            if(keytime[keynum] > KEY_DOWN_TIME)             //如果确认过按下按键
            {
                keymsg.key = keynum;
                keymsg.status = KEY_UP;
                send_key_msg(keymsg);                       //发送按键弹起消息

            }

            keytime[keynum] = 0;                            //时间累计清0
        }

    }
}

void key_IRQHandler_lianxv(void)
{
    KEY_e   keynum;
    static uint8 keytime[KEY_MAX] = {0};                          //静态数组，保存各数组按下时间

    KEY_MSG_t keymsg;                                  //按键消息

    for(keynum = (KEY_e)0 ; keynum < KEY_MAX; keynum ++)    //每个按键轮询
    {
        if(key_get(keynum) == KEY_DOWN)                     //判断按键是否按下
        {
            keytime[keynum]++;                              //按下时间累加

            if(keytime[keynum] <= KEY_DOWN_TIME)            //判断时间是否没超过消抖确认按下时间
            {
                continue;                                   //没达到，则继续等待
            }
            else if(keytime[keynum] == (KEY_DOWN_TIME + 1) )  //判断时间是否为消抖确认按下时间
            {
                //确认按键按下
                keymsg.key = keynum;
                keymsg.status = KEY_DOWN;
                send_key_msg(keymsg);                       //把按键值和按键类型发送消息到FIFO
            }
        }
        else
        {
            if(keytime[keynum] > KEY_DOWN_TIME)             //如果确认过按下按键
            {
                keymsg.key = keynum;
                keymsg.status = KEY_UP;
                send_key_msg(keymsg);                       //发送按键弹起消息

            }


        }
        keytime[keynum] = 0;                            //时间累计清0
    }
}

//按键测试
uint8 KEY_e_test[]={(KEY_e)KEY_U,(KEY_e)KEY_D,(KEY_e)KEY_L,(KEY_e)KEY_R,(KEY_e)KEY_B,(KEY_e)KEY_RUN,(KEY_e)KEY_MAX};
void key_test()
{
    for(int  i=0;i<KEY_MAX;i++)
    {
        if(keymsg.key==KEY_e_test[i] && keymsg.status==KEY_DOWN)
        {
            BEEP_on();
            system_delay_ms(100);
            BEEP_off();
            printf("%d",keymsg.key);
        }
        else printf("..");
    }
}


