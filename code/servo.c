/*
 * servo.c
 *
 *  Created on: 2025年5月21日
 *      Author: 18754
 */

#include "servo.h"

//***关于pwm的说明：1500---0°，且左侧pwm>1500，右侧pwm<1500。
uint32 SERVO_PWM_MID =1500;
uint32 SERVO_PWM_MAX = 1800;
uint32 SERVO_PWM_MIN = 1200;
uint32 servoPWM = 0;

Servo_PID_Param servoPIDParam;
Servo_PID_Calc servoPIDCal;
SERVO_STRUCT my_servo;


double backAngle = 0;
float aimAngle = 0; //float32_t

void servo_init(void)
{
    servoPID_init();    //舵机PID初始化
    pwm_init(SERVO_PWM_CH, 100, SERVO_PWM_MID);
}

/******************************************************************************
 * @Function: void server_set(int setangle)
 * @brief:舵机角度设置
 * @author: kyw
 * @param {int} setangle
 * @return {*}
 * @Others:1500 0度
 *         1000 -45度
 *         500  -90度
 *         2000  45度
 *         2500  90度
 *******************************************************************************/
void servo_setangle(int setangle)
{
    if (setangle > SERVO_ANGLE_MIN && setangle < SERVO_ANGLE_MAX)
    pwm_set_duty(SERVO_PWM_CH, 1500+(setangle *1000/90));

}

void PID_Calc_Init(Servo_PID_Calc *sptr)
{
    sptr->target = 0;
    sptr->feedBack = 0;
    sptr->error = 0;
    sptr->preError = 0;
    sptr->prePreError = 0;
    sptr->integral = 0;
    sptr->derivative = 0;
    sptr->output = 0;
    sptr->sumAll = 0;
    sptr->taw = 5;
}

//祖传的舵机pd 不完全微分+限制输出
int Calc_ServoPID(Servo_PID_Calc *pp, Servo_PID_Param *param) // 舵机的 KP=1不写死
{
    float kp, kd;
    float error;
    static float d_error = 0;
    pp->error = pp->target - pp->feedBack;
    /////
    if(driftState == 0)
    {
        if(pp->error < -180) pp->error += 360;
       else if(pp->error > 180) pp->error-=360;
    }
    if(driftState == 1 && fabs(pp->error) <= 5) driftState = 0;
    /////
    error = pp->error;
    d_error = (pp->error - pp->preError) * (1 - pp->taw / 10.0) +
              d_error * (pp->taw / 10.0); // 不完全微分   (pp->error - pp->preError)是这次的偏差变化量，d_error是之前的偏差输出量  taw是两个的置信度
    pp->prePreError = pp->preError;
    pp->preError = error;

    if (runState == RUNNING )
    {
        kp = (float)(param->gkp / 100.0);
        kd = (float)(param->gkd / 100.0);
    }
    else
    {
        if (func_abs((int16)error) > 8)
        {
            kp = (float)(param->kp / 100.0);
            kd = (float)(param->kd / 100.0);
            // kp = kp * 0.5;
            // kd = kd * 1.5;
        }
        else{
        kp = (float)(param->skp / 100.0);
        kd = (float)(param->skd / 100.0);
      }
    }
    pp->output = (kp * error + kd * d_error);
    // pp->PID_Out = (kp * error + kd * d_error);

    //pwm限幅
    if (pp->output < (int)(SERVO_PWM_MIN - SERVO_PWM_MID))
    {
        pp->output = (int)(SERVO_PWM_MIN - SERVO_PWM_MID);
    }
    else if (pp->output > (int)(SERVO_PWM_MAX - SERVO_PWM_MID))
    {
        pp->output = (int)(SERVO_PWM_MAX - SERVO_PWM_MID);
    }
    return (pp->output);

}

//限幅舵机输出
void servo_setduty(int duty){
   // if(motor_control.brake_flag==0)
    {
        if (duty > SERVO_PWM_MAX)
        {
            pwm_set_duty(SERVO_PWM_CH, SERVO_PWM_MAX);
        }
        else if ((duty < SERVO_PWM_MIN))
        {
            pwm_set_duty(SERVO_PWM_CH, SERVO_PWM_MIN);
        }
        else if (duty <= PWM_DUTY_MAX && duty >= SERVO_PWM_MIN)
        {
            pwm_set_duty(SERVO_PWM_CH, duty);
        }
    }
}

//舵机pid参数初始化
void servoPIDParam_init()
{
    servoPIDParam.kp = 340;
    servoPIDParam.kd = 180;
    servoPIDParam.ki = 0;//不用ki
    servoPIDParam.i_limit = 0;//用不到置0
    servoPIDParam.skp = 980;
    servoPIDParam.skd = 140;
    servoPIDParam.ski = 0;//不用ki
    servoPIDParam.gkp =600;
    servoPIDParam.gkd = 140;
    servoPIDParam.gki = 0;//不用ki
}

/******************************************************************************
 * @Function: void servoPID_init(void){}
 * @brief:舵机pid初始化
 * @author: kyw
 * @return {*}
 * @Others:
 *******************************************************************************/
void servoPID_init(void){

    PID_Calc_Init(&servoPIDCal);
    servoPIDParam_init();
    my_servo.Servo_pid_flag = 1;
    my_servo.Servo_force_flag = 0;
    my_servo.Servo_aim_duty = 0;
    my_servo.Servo_input_angle = 0.0;
    my_servo.Servo_forceAngle_min = 0.0;
}





