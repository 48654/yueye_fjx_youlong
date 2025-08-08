/*
 * moter_encoder.h
 *
 *  Created on: 2025年5月16日
 *      Author: fengjinxu
 */

#ifndef CODE_MOTOR_ENCODER_H_
#define CODE_MOTOR_ENCODER_H_
#include "zf_common_headfile.h"

#define MAX_DUTY            8000                  //最大占空比输出限制
#define PWM_CH1             (ATOM0_CH2_P21_4)
#define PWM_CH2             (ATOM0_CH3_P21_5)
#define MOTOR_HZ            1000

#define ENCODER_2                   (TIM2_ENCODER)      //编码器定时器
#define ENCODER_2_A                 (TIM2_ENCODER_CH1_P33_7)
#define ENCODER_2_B                 (TIM2_ENCODER_CH2_P33_6)

#define MOTOR_PWM_MAX 300  //限幅
#define MOTOR_PWM_MIN 0 //限幅
//===================================================结构体，枚举声明===================================================
//单纯的PID,位置式增量式都可以用
typedef struct{
        float target;//目标值
        float feedBack;//实际值
        float error;//当前误差
        float preError;//上一次误差
        float prePreError;//上上次误差

        float integral; //积分项累加值，累计历史误差
        float derivative; //微分项计算值，反映误差变化趋势

        float output; //最终输出值
}PID_Calc;

typedef struct{
        uint16 kp; //比例系数，控制响应速度
        uint16 ki; //积分系数，消除稳态误差
        uint16 kd; //微分系数
        uint16 change_ki;//动态积分调整参数
        uint16 change_kib;//积分调整衰减系数
}Param_ZJUTPID;




//===================================================变量声明===================================================
extern volatile int32 Motor_duty;  //当前占空比

extern uint8 dir;           //计数方向
extern int16 encoder;           //编码器值

extern volatile uint16 spdout;
extern volatile uint16 spdoutf;

extern int32 start_speed;
extern int32 end_speed;
extern int32 aim_speed;

extern PID_Calc zjutPID;
extern Param_ZJUTPID zjutPIDParam;
extern uint32 cnt_motorPID_period;

//extern volatile StopReason stopReason;
//===================================================函数声明===================================================
void motor_encoder_init(void);
void motor_test(int32 duty_pwm);
void encoder_test(void);
void stopMotor(void);
void Speed_get(void);


void motorPIDInit();
void motorPIDParamInit();
int calcMotorPID_ZJUT(PID_Calc *PID, Param_ZJUTPID *param);

void setMotorPWM(void);
uint8 carBrakeFinished();
void adjustMotorPID_visualScope(uint32 aimSpeed);

void getEncoder(void);







#endif /* CODE_MOTOR_ENCODER_H_ */
