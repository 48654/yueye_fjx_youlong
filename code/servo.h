/*
 * servo.h
 *
 *  Created on: 2025年5月21日
 *      Author: 18754
 */

#ifndef CODE_SERVO_H_
#define CODE_SERVO_H_
#include "zf_common_headfile.h"

extern uint32 SERVO_PWM_MID;
extern uint32 SERVO_PWM_MAX;
extern uint32 SERVO_PWM_MIN;
extern uint32 servoPWM;

#define SERVO_ANGLE_MAX     27      //20//18
#define SERVO_ANGLE_MIN     -27     //-45
#define SERVO_PWM_CH        ATOM3_CH1_P33_5
#define SERVO_HZ            100

//游龙的pid

//单纯的PID,位置式增量式都可以用
typedef struct
{
    float target;//目标
    float feedBack;//当前返回值
    float error;//误差
    float preError;//前误差
    float prePreError;//前前误差

    float integral;//积分
    float derivative;//微分量

    float output;//输出
    float sumAll;//增量式专用递增

    uint32 taw; // 不完全微分专用置信度，范围0-10 0完全信任前一个d_error，10完全信任这次的偏差变化量
} Servo_PID_Calc;

typedef struct
{
    uint16 kp;      // 比例参数
    uint16 ki;      // 积分参数
    uint16 kd;      // 微分参数
    uint16 skp;      // 比例参数
    uint16 ski;      // 积分参数
    uint16 skd;      // 微分参数
    uint16 gkp;      //gps内pid
    uint16 gki;
    uint16 gkd;
    uint16 i_limit; // 积分限幅
}Servo_PID_Param;

typedef struct
{
    uint8 Servo_pid_flag;       //舵机是否使用 PID 控制的标志位
    uint8 Servo_force_flag;     //舵机是否处于强制打角模式的标志位
    uint16 Servo_aim_duty;      //舵机目标 PWM 占空比值（也就是控制信号）
    double Servo_input_angle ;  //舵机当前的输入角度（用于控制判断）
    double Servo_forceAngle_min;//用于判断是否强制打角的最小角度阈值
} SERVO_STRUCT;

extern Servo_PID_Param servoPIDParam;
extern Servo_PID_Calc servoPIDCal;

void PID_Calc_Init(Servo_PID_Calc *sptr);
void servo_init(void);
void servoPID_init(void);
void servo_setangle(int setangle);//控制角度
void servo_setduty(int duty);//控制占空比
void Force_servo(void);
void Back_run_judge(void);
void add_back_servo(void);
void servo_tansform(void);
int Calc_ServoPID(Servo_PID_Calc *pp, Servo_PID_Param *param);
void servoPIDParam_init();


extern SERVO_STRUCT my_servo;
extern double backAngle;
extern float aimAngle;


#endif /* CODE_SERVO_H_ */
