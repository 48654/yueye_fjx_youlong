/*
 * common.c
 *
 *  Created on: 2025年5月6日
 *      Author: fengjinxu
 */


#include "common.h"




void time_init(void)
{
    //第一个参数为定时器中断通道，第二个为间隔多少秒执行
    pit_ms_init(CCU60_CH0, 10);
    pit_ms_init(CCU60_CH1, 5);
    pit_ms_init(CCU61_CH0, 4);
    enableInterrupts();

}

void LED_init(void)
{
    gpio_init(P20_8,GPO,GPIO_HIGH ,GPO_PUSH_PULL);
    gpio_init(P20_9,GPO,GPIO_HIGH ,GPO_PUSH_PULL);
    gpio_init(P21_5,GPO,GPIO_HIGH ,GPO_PUSH_PULL);
    gpio_init(P21_4,GPO,GPIO_HIGH ,GPO_PUSH_PULL);
}

void init_all(void)
{
    BEEP_init();//蜂鸣器初始化

    time_init();//定时器初始化

    LED_init();
    Key_init(KEY_MAX);
    switch_init();
    //设置屏幕显示方向
    tft180_set_dir(TFT180_DEFAULT_DISPLAY_DIR);
    tft180_init();


    Attitude_Init();
    gnss_init(GN42A);
    motor_encoder_init();
    servo_init();

    wireless_uart_init();

    speed_init();
    ElementDistance_Init();
    path_drawer_init(&path_drawer);
    path_drawer.scale = 1.0; // 设置合适的缩放比例
    uart_receiver_init();
    //GPS_init();


//    mt9v03x_init();
//    cameraDebugVarInit();
//
//    cameraVarInitFromEeprom();
}


