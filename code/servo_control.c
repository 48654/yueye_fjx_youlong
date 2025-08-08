/*
 * servo_control.c
 *
 *  Created on: 2025年5月22日
 *      Author: 18754
 */

#include "zf_common_headfile.h"
#include "servo_control.h"

extern SERVO_STRUCT my_servo;
extern Servo_PID_Param servoPIDParam;
extern Servo_PID_Calc servoPIDCal;
double target_lat = 0;
double target_lon = 0;
double target_angle = 0;
double target_gpsangle;
uint8_t GPS_go = 1;
uint8_t imu_go = 1;
double Turn_imu = 0;
double anglediff = 0;

//通过这个函数可以直接设置舵机摆角
//可以用于运行中舵机摆角控制
void Servo_Conotrol_GPS(double target_lat, double target_lon)//输入目标经纬度，控制转弯
{
    servoPIDCal.feedBack = imuangle.Yaw;
    //servoPIDCal.target = GPS_CalAngle_Plan1(target_lat, target_lon);//方案一：设置起始角
    servoPIDCal.target = get_two_points_azimuth(lat_time, lon_time, target_lat, target_lon);//方案二：统一起始线
    if(servoPIDCal.target > 180)
    {
        servoPIDCal.target -= 360;
    }

    Calc_ServoPID(&servoPIDCal, &servoPIDParam);
    my_servo.Servo_aim_duty = SERVO_PWM_MID - servoPIDCal.output;

    servo_setduty(my_servo.Servo_aim_duty);
}

void Servo_Conotrol_Angle(double target_angle)//输入目标角度，输入的是相对于当前imu的角度
{
    servoPIDCal.feedBack = imuangle.Yaw;
    servoPIDCal.target = target_angle;
    if(servoPIDCal.target > 180)
    {
        servoPIDCal.target -= 360;
    }
    else if(servoPIDCal.target < -180)
    {
        servoPIDCal.target += 360;
    }
    Calc_ServoPID(&servoPIDCal, &servoPIDParam);
    my_servo.Servo_aim_duty = SERVO_PWM_MID - servoPIDCal.output;

    servo_setduty(my_servo.Servo_aim_duty);     //放中断里去了
}

//gps和imu一起控制舵机转角
double weight = 0.8; //imu占方向控制的权重
void Servo_Conotrol_GPS_imu()
{

//    double weight=0.8; //imu占方向控制的权重
    servoPIDCal.feedBack = imuangle.Yaw;
    //servoPIDCal.target = GPS_CalAngle_Plan1(target_lat, target_lon);//方案一：设置起始角
    target_gpsangle = get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon);
    if(target_gpsangle > 180)
    {
        target_gpsangle -=360;
    }
    if(target_gpsangle * imu_target >= 0)   servoPIDCal.target = weight*imu_target+(1-weight)*target_gpsangle;
    else
    {
//        anglediff = (180 - fabs(imu_target))*weight+(180 - fabs(target_gpsangle))*(1 - weight);
//        if(imu_target > 0)  servoPIDCal.target = imu_target + anglediff;
//        else servoPIDCal.target = imu_target - anglediff;
        servoPIDCal.target = imu_target;
    }

    if(servoPIDCal.target > 180)
    {
        servoPIDCal.target -= 360;
    }
    else if(servoPIDCal.target <= -180)
    {
        servoPIDCal.target += 360;
    }

    Calc_ServoPID(&servoPIDCal, &servoPIDParam);
    my_servo.Servo_aim_duty = SERVO_PWM_MID - servoPIDCal.output;

    servo_setduty(my_servo.Servo_aim_duty);
}



//输入需要改变的目标点位经纬度
void Servo_Target_GPS(double lon, double lat)
{
    GPS_go = 1;
    imu_go = 0;
    target_lon = lon;
    target_lat = lat;
}

void Servo_Turn_Angle(double angle)
{
    GPS_go = 0;
    imu_go = 1;
    Turn_imu = imuangle.Yaw;
    target_angle = Turn_imu + angle;
    if(target_angle > 180) target_angle -= 360.0;
    else if(target_angle < -180) target_angle += 360.0;
}

void Servo_Turn_imuAngle(double angle)
{
    GPS_go = 0;
    imu_go = 1;
    target_angle = angle;
    if(target_angle > 180) target_angle -= 360.0;
    if(target_angle < -180) target_angle += 360.0;
}

void Servo_TurnAround(double nowlat, double nowlon, double targetlat, double targetlon, int direction)
{
    double angle = 180.0 / 6.0;
    double distance_10ms = 1;//测量得到每次延迟时间为十毫秒时，水平位移为1m
    double distance_now = get_two_points_distance(nowlat, nowlon, targetlat, targetlon);
    uint32 t = distance_now * 10.0 / distance_10ms;
    double preDaty_Z = imuangle.Yaw;//掉头前的角度
    if(direction == 1)
    {
        for(uint8 i = 0; i < 6; i++)
        {
            system_delay_ms(t);
            Servo_Turn_Angle(angle);
        }
    }
    else
    {
        for(uint8 i = 0; i < 6; i++)
        {
            system_delay_ms(t);
            Servo_Turn_Angle(-1*angle);
        }
    }

    preDaty_Z += 180;
    if(preDaty_Z > 180) preDaty_Z -= 360.0;
    else if(preDaty_Z < -180) preDaty_Z += 360.0;
    if(imuangle.Yaw != preDaty_Z) Servo_Turn_Angle(preDaty_Z - imuangle.Yaw);//若是没转到-180°，则再调整一点
}

void Servo_Testdis()
{

    double angle = 180.0 / 6.0;
    for(uint8 i = 0; i < 6; i++)
    {
        system_delay_ms(10);
        Servo_Turn_Angle(angle);
    }
}

//float kbleft[2] = {0};
//float kbright[2] = {0};
//float kbmid[2] = {0};
//
//
//void directionControl()
//{
//    //首先拟合三条线，每条控制线的点数记录下来
//    II.midnum = getRampLine(kbmid, MIDLINE);
//    II.leftnum = getLine(kbleft, LEFTLINE);
//    II.rightnum = getLine(kbright, RIGHTLINE);
//    //取出左右图的点数
//    uint16 lnum = II.lnum_all;
//    uint16 rnum = II.rnum_all;
//    //开始选控制线线
//    //特殊元素尽量不要直接定死控制线，如果设定的话就要保证整个状态那条线都不要出问题
//    //两种选线规则，一个是针对左右图点数，一个是针对控制线的点数，都是程序自己选的
//    //特殊元素的时候我们只要给定用哪种规则就好了
//}
