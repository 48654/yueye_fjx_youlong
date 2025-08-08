/*
 * vofa.c
 *
 *  Created on: 2025年5月21日
 *      Author: fengjinxu
 */
#include "vofa.h"



void Vofa_data(int data1, int data2, int data3, int data4, int data5, int data6)
{
  float data[6];
  uint8 tail[4] = {0x00, 0x00, 0x80, 0x7f};
  data[0] = (float)data1;
  data[1] = (float)data2;
  data[2] = (float)data3;
  data[3] = (float)data4;
  data[4] = (float)data5;
  data[5] = (float)data6;

  uart_write_buffer(UART_INDEX, data, sizeof(float) * 6); // 通过串口传输数据，前面开多大的数组，后面占多大长度
  uart_write_buffer(UART_INDEX, tail, 4);                 // 结尾固定的数据包尾
}

void vofa_test()
{
    Vofa_data(1,0,1,2,3,4);
}

void ReceiveR_Control(void)
{
//    if(1 == uart_receiver.finsh_flag)                            // 帧完成标志判断
//    {
//        if(1 == uart_receiver.state)                             // 遥控器失控状态判断
//        {
//            printf("CH1-CH6 data: ");
//            for(int i = 0; i < 6; i++)
//            {
//                printf("%d ", uart_receiver.channel[i]);         // 串口输出6个通道数据
//            }
//            printf("\r\n");
//        }
//        else
//        {
//            printf("Remote control has been disconnected.\r\n"); // 串口输出失控提示
//        }
//        uart_receiver.finsh_flag = 0;                            // 帧完成标志复位
//    }
    if(1 == uart_receiver.finsh_flag)                            // 帧完成标志判断
    {
        if(1 == uart_receiver.state)                             // 遥控器失控状态判断
        {
            for(int i = 0; i < 6; i++)
            {
                printf("%d ", uart_receiver.channel[i]);         // 串口输出6个通道数据
            }
            printf("\r\n");
            if(uart_receiver.channel[3] == 992)
            {
                tft180_show_int(0, 16*9, uart_receiver.channel[3],4);
                SI.aimSpeed = 0;
                SI.preAimSpeed = 0;
                SI.prepreAimSpeed= 0;
                pwm_set_duty(PWM_CH1  ,  0   );
                pwm_set_duty(PWM_CH2  ,  0   );
                runState=STOP;
                if(task == 0)
                {
                    cnt_run=GPS_cnt_one;

                    tft180_show_int(0, 0, 1,4);
                }
                else if(task == 1)
                {
                    cnt_run=GPS_cnt_two;
                    tft180_show_int(0, 0,2,4);
                }
                else
                {
                    cnt_run=GPS_cnt_three;
                    tft180_show_int(0, 0,3,4);
                }
            }

        }
        else
        {
            printf("Remote control has been disconnected.\r\n"); // 串口输出失控提示
        }
        uart_receiver.finsh_flag = 0;                            // 帧完成标志复位
    }
}
