/*
 * servo_control.h
 *
 *  Created on: 2025年5月22日
 *      Author: 18754
 */

#ifndef CODE_SERVO_CONTROL_H_
#define CODE_SERVO_CONTROL_H_
#include "zf_common_headfile.h"

//===================================================变量声明===================================================
extern double target_lon;/*目标经度，通过获取到的这个目标经纬度，配合中断里的舵机pid更新目标角，从而使小车转向目标点位*/
extern double target_lat;/*目标纬度，通过获取到的这个目标经纬度，配合中断里的舵机pid更新目标角，从而使小车转向目标点位*/
extern double target_angle;
extern double target_gpsangle;
extern uint8_t GPS_go;  //是否启动GPS控制舵机转向,与Servo_Conotrol_GPS配合使用
extern uint8_t imu_go;  //是否启动角度控制舵机转向,与Servo_Conotrol_Angle配合使用
extern double Turn_imu; //与Servo_Conotrol_Angle配合使用。记录要转弯的那一刻的imu角度，加上函数中的target_angle，消除imu的相对正北的问题
extern double weight;



//===================================================函数声明===================================================
//这两个函数是放在中断里的舵机pid，自动调用了，不需主控调用了
void Servo_Conotrol_GPS(double target_lat, double target_lon);//输入目标经纬度，控制转弯
void Servo_Conotrol_Angle(double target_angle);//输入目标角度，控制转弯


void Servo_Conotrol_GPS_imu();

//这两个函数是主控中要进行的朝某点位走，或是朝某角度走。主控调用他们。
void Servo_Target_GPS(double lon, double lat);//更新目标的经纬度，使位于中断函数中的舵机pid对准新目标
void Servo_Turn_Angle(double angle);//更新要转弯的角度，不已正北为基准，给angle 一个值，则会转到相对于当前车子imu的angle角度
void Servo_Turn_imuAngle(double angle);//根据imu初始化的位置，转动angle度

void Servo_TurnAround(double nowlat, double nowlon, double targetlat, double targetlon, int direction);
void Servo_Testdis();
#endif /* CODE_SERVO_CONTROL_H_ */
