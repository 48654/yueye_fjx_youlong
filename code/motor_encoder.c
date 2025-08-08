/*
 * motor_encoder.c
 *
 *  Created on: 2025年5月16日
 *      Author: fengjinxu
 */

#include "motor_encoder.h"

//===================================================变量声明===================================================
volatile int32 Motor_duty=2000;
uint8 dir = 1;        //计数方向
int16 encoder= 0;         //实时编码器值

//编码器脉冲计数
volatile uint16 spdout=0;
volatile uint16 spdoutf=0;//用于扩展计数范围

//速度设置
int32 start_speed=800; //当前速度
int32 end_speed=0;
int32 aim_speed=0;//目标速度
////////////////////////////////////////PID
//祖传
PID_Calc zjutPID;
Param_ZJUTPID zjutPIDParam;

uint32 cnt_motorPID_period = 0;



int carStallCnt;//堵转保护检测

//===================================================函数实现===================================================


//电机测试，参数为占空比
void motor_test(int32 duty_pwm)
{
    tft180_show_string(0, 0, " motor_test");
    duty_pwm = 1000;
    pwm_set_duty(PWM_CH1, 0);
    pwm_set_duty(PWM_CH2, duty_pwm);
}

void encoder_test()
{
    encoder= encoder_get_count(ENCODER_2);
    tft180_show_string(0, 0, " ENCODER_2 :");
    tft180_show_int(0, 16, encoder,5);
    Vofa_data(100,encoder,0,0,0,0); // 发送数据到串口

}
//获得当前运行速度,但也只是编码器的脉冲数
//总脉冲数=spdoutf*10000+spdout
void Speed_get(void)
{
    if(runSpeedMode!=RUN_STOP && runSpeedMode!=VARIABLE_SPEED)
    {
        //gpt12_clear(GPT12_T5);
        encoder= encoder_get_count(ENCODER_2);
        spdout+=abs(encoder);
        if(spdout>10000)
        {
            spdoutf+=1;
            spdout=0;
        }
        encoder_clear_count(ENCODER_2);
    }
    else
    {
        spdout=0;
        spdoutf=0;
    }
}

void stopMotor()
{
    pwm_set_duty(PWM_CH1, 0);
    pwm_set_duty(PWM_CH2, 0);
}
////开环速度控制
//void Speed_set(void)
//{
//    if(runSpeedMode!=RUN_STOP)
//    {
//        if(runMode==Stop)
//        {
//            start_speed-=100;
//            if(start_speed<=600)
//            {
//                start_speed=0;
//            }
//        }
//        else{
//            if(aim_speed>start_speed)
//            {
//                runMode=accelerate_RUN;
//            }
//            if(aim_speed<start_speed)
//            {
//                runMode=moderate_RUN;
//            }
//            if(runMode==accelerate_RUN)
//            {
//                start_speed+=100;
//                if(start_speed==(aim_speed+100))
//                {
//                    runMode=uniform_run;
//                }
//                if(start_speed>aim_speed)
//                {
//                    start_speed=aim_speed;
//                }
//            }
//            if(runMode==moderate_RUN)
//            {
//                start_speed-=100;
//                if(start_speed==(aim_speed-100))
//                {
//                    runMode=uniform_run;
//                }
//                if(start_speed<aim_speed)
//                {
//                    start_speed=aim_speed;
//                }
//            }
//        }
//        motor_test(start_speed);
//    }
//}
//===================================================PID控制===================================================
void motorPIDInit()
{


    zjutPID.target = 0;
    zjutPID.feedBack = 0;
    zjutPID.error = 0;
    zjutPID.preError = 0;
    zjutPID.prePreError = 0;
    zjutPID.integral = 0;
    zjutPID.derivative = 0;
    zjutPID.output = 0;
}

void motorPIDParamInit()
{


    zjutPIDParam.kp = 180;
    zjutPIDParam.ki = 9;
    zjutPIDParam.kd = 150;
    zjutPIDParam.change_ki = 10;
    zjutPIDParam.change_kib = 4;
}

void getEncoder()
{
    SI.var[2] = SI.var[1];
    SI.var[1] = SI.var[0];
    SI.nowSpeed = (int)encoder_get_count(ENCODER_2)*2.5*0.5;
    encoder_clear_count(ENCODER_2);

    //均值滤波
    SI.var[0] = (SI.nowSpeed + SI.var[1] + SI.var[2]) / 3;

}


void motor_encoder_init(void)
{
    motorPIDInit();
    motorPIDParamInit();
    encoder_dir_init(ENCODER_2, ENCODER_2_A, ENCODER_2_B);
    pwm_init(PWM_CH1, 17000, 0);                                                // PWM 通道 1 初始化频率 17KHz 占空比初始为 0
    pwm_init(PWM_CH2, 17000, 0);
}

//检查刹车是否完成
//返回值 1：完成  2：未完成
uint8 carBrakeFinished()
{
    if(SI.var[0] <= 0) return 1;
    return 0;
}


//祖传的PID，积分分离+遇限削弱积分+不完全微分
int calcMotorPID_ZJUT(PID_Calc *PID, Param_ZJUTPID *param)
{
    float kp, ki, kd;
    float once_i;
    //参数设定，记得float转换
    kp = (float)param->kp / 10;
    if(PID->error + PID->preError>= 0)               //变积分控制（加速时?即偏差较大的时候，削弱积分的效果,不然容易超调）(这次目标-这次实际值+上次目标-上次实际值)>0即认为加速
        ki = ((float)param->change_ki / 10.0) - ((float)param->change_ki / 10.0) / (1 + exp((float)param->change_kib - 0.2 * fabs(PID->error)));
    else                                             //减速时? (偏差出现正负变化即偏差很小，这时候加大积分作用，因为偏差小)  不用变速积分
        ki =  (float)param->ki / 10;
    kd = (float)param->kd / 10;

    //偏差
    PID->error = PID->target - PID->feedBack;
    //不完全微分,这次的和上次的共同作用
    PID->derivative = (PID->error - PID->preError)*0.5 + PID->derivative * 0.5;
    //本次应该累积的积分值
    once_i = ki * 0.5 * (PID->error + PID->preError);
    //积分分离，在这里先算一次输出，这里是有i项的，但是i项是否累积在后面做决策,便于代码编写，该函数内积分项是乘上系数的值
    PID->output = kp * PID->error + PID->integral + kd * PID->derivative;


    //看是否已经超出执行器的工作范畴，超过的话不进行使溢出更加严重的偏差累积
    //未超出
    if(PID->output > MOTOR_PWM_MIN && PID->output < MOTOR_PWM_MAX)
    {
        PID->output += once_i;
        if(PID->output > MOTOR_PWM_MAX)
        {
            float temp = PID->output - MOTOR_PWM_MAX;       //temp是积分过饱和的部分
            once_i -= temp;                    //把积分的量 砍掉过饱和的部分
            PID->output = MOTOR_PWM_MAX;              //占空比设为满
        }
        else if(PID->output < MOTOR_PWM_MIN)
        {
            float temp = PID->output - MOTOR_PWM_MIN;
            once_i -= temp;
            PID->output = MOTOR_PWM_MIN;
        }
        PID->integral += once_i;
    }
    //超出，只累积与饱和方向相反的误差
    if((PID->output >= MOTOR_PWM_MAX && once_i < 0) || (PID->output <= MOTOR_PWM_MIN && once_i > 0))
    {
        PID->integral += once_i;
        PID->output += once_i;
    }

    PID->preError = PID->error;
    return (int)PID->output;
}



void setMotorPWM()         //差速可能有代码BUG  问题应该出在舵机的那个PWM之前是无符号-无符号
{


    float differential;
    float PWM;
    float MAX_PWM;

    //ChangeVar是否使用通过拨码开关来控制          //这个是需要自己调整的 参数
    differential = (float)SI.differential / 100.0;
    //就是舵机PID的输出值 而不是舵机输出的PWM，最好去了D项的值
    PWM = (float)(SERVO_PWM_MID) - (float)(servoPWM);                   //无符号-无符号要出事 之前的问题估计在这里
    //这个是舵机往一个方向打脚的极限值
    MAX_PWM = (float)(SERVO_PWM_MAX + SERVO_PWM_MIN) / 2;

    static uint8 cnt = 0;
    //防止多次触发刹车
    if(cnt>20)  return;
    if(runState!=RUNNING)                                            //刹车 停下 起跑延时 的时候设置速度为0
    {
        SI.aimSpeed=0;
        if(carBrakeFinished()) cnt++;
        //防止误判
        if(cnt>20)
        {
            stopMotor();
            return;
        }
    }
    else                                                                    //差速是内轮给差速,内轮减速，外轮不需要，因为一般外轮是不会打滑的
    {
        //deepseek说是可能用于统计PID控制的周期数，或触发周期性操作（如参数更新）
        //目前不太确定，先保留吧
        cnt_motorPID_period++;

    }
    //目标速度平滑处理（滑动平均滤波）
    SI.aimSpeed = (SI.aimSpeed + SI.preAimSpeed + SI.prepreAimSpeed)/3;

    //更新历史速度值
    SI.preAimSpeed = SI.aimSpeed;
    SI.prepreAimSpeed = SI.preAimSpeed;


    //调试输出
    //visualScope_enable是一个调试开关
    if(visualScope_enable && runState!=BRAKING)
        printf("%d,%d\n",SI.var[0],SI.aimSpeed);

    //PID计算

    zjutPID.target = (float)SI.aimSpeed;
    zjutPID.feedBack = (float)SI.var[0];
    SI.motorPWM = calcMotorPID_ZJUT(&zjutPID, &zjutPIDParam);






    if(runState == BRAKING)       //  当判为刹车的时候 ，占空比限制在-500以上，应该是怕轮子滑移，停下时是0
    {
        if(SI.motorPWM < -500) SI.motorPWM = -500;

    }

//    SI.motorPWML = SI.motorPWML * 0.75;
//    SI.motorPWMR = SI.motorPWMR * 0.75;

//    if( SI.var[0]<80 && SI.motorPWM>450 )     //堵转保护
//    {
//        carStallCnt++;
//        if(carStallCnt>500)
//            carStallCnt=500;
//    }
//    else
//    {
//        carStallCnt=0;
//    }

    if(SI.motorPWM > MOTOR_PWM_MAX) SI.motorPWM = MOTOR_PWM_MAX;
    if(SI.motorPWM < MOTOR_PWM_MIN) SI.motorPWM = MOTOR_PWM_MIN;
    if(carStallCnt>60)
    {
        runState = BRAKING;


        pwm_set_duty(PWM_CH1, 0);
        pwm_set_duty(PWM_CH2, 0);

    }
    else
    {

        if(SI.motorPWM >= 0)
        {
            pwm_set_duty(PWM_CH1  ,  0   );
            pwm_set_duty(PWM_CH2  ,  SI.motorPWM*10             );
        }
        else
        {
            pwm_set_duty(PWM_CH1  ,  0);
            pwm_set_duty(PWM_CH2  ,  -SI.motorPWM*10             );
        }
    }
}

//用于调试pid，可视化输出
void adjustMotorPID_visualScope(uint32 aimSpeed)
{
    int aimSp = (int)aimSpeed - 300;

    getEncoder();

    zjutPID.target = (float)aimSp;
    zjutPID.feedBack = (float)SI.var[0];
    SI.motorPWM = calcMotorPID_ZJUT(&zjutPID, &zjutPIDParam);


    if(SI.motorPWM > MOTOR_PWM_MAX) SI.motorPWM = MOTOR_PWM_MAX;

    if(SI.motorPWM < MOTOR_PWM_MIN) SI.motorPWM = MOTOR_PWM_MIN;

    if( SI.var[0]<80 && SI.motorPWM>450 )     //堵转保护
    {
        carStallCnt++;
        if(carStallCnt>500)
            carStallCnt=500;
    }
    else
    {
        carStallCnt=0;
    }

    if(carStallCnt>60)
    {
        runState = BRAKING;

        pwm_set_duty(PWM_CH1  ,  0              );
        pwm_set_duty(PWM_CH2  ,  0              );
    }
    else
    {

        if(SI.motorPWM >= 0)
        {
            pwm_set_duty(PWM_CH1  ,  0  );
            pwm_set_duty(PWM_CH2     , 10*SI.motorPWM             );
        }
        else
        {
            pwm_set_duty(PWM_CH1     ,  0);
            pwm_set_duty(PWM_CH2    ,  10*(-SI.motorPWM)             );
        }
    }

    Vofa_data(SI.var[0],aimSp,0,0,0,0);
}











