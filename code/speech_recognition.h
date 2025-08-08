/*
 * speech_recognition.h
 *
 *  Created on: 2025年7月4日
 *      Author: fengjinxu
 */

#ifndef CODE_SPEECH_RECOGNITION_H_
#define CODE_SPEECH_RECOGNITION_H_

#include "zf_common_headfile.h"

typedef enum{
    two_led,  //双闪
    left_led,  //左转
    right_led,  //右转
    near_led,  //近光灯
    far_led,   //远光灯
}Led_Instruction;

typedef enum{
    go_straight,   //向前直行十米
    go_backwards,  //后退直行十米
    snake_straight,  //蛇形前进
    snake_backwards,  //蛇形后退
    clockwise,    //顺时针转一圈
    counterclockwise,    //逆时针转一圈
}Move_Instruction;

typedef enum{
    stop_one,   //停车区1
    stop_two, //停车区2
    stop_three,  //停车区3
}Stop_Instruction;

extern int8 Instruction[5];
extern uint8 course_four_read_cnt;

extern double lat_start_course_four;
extern double lon_start_course_four;


void go_straight_ten(void);
void go_backforward_ten(void);
void go_snake_straight(void);
void go_snake_backforward(void);
void go_clockwise(void);
void go_counterclockwise(void);

void go_stop_one(void);
void go_stop_two(void);
void go_stop_three(void);
#endif /* CODE_SPEECH_RECOGNITION_H_ */
