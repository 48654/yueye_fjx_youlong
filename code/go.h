/*
 * go.h
 *
 *  Created on: 2025年5月22日
 *      Author: fengjinxu
 */

#ifndef CODE_GO_H_
#define CODE_GO_H_
#include "zf_common_headfile.h"
//===================================================结构体，枚举声明===================================================







//===================================================变量声明===================================================
extern uint16 cnt_run;
//科目二参数：
extern double d_cone;//锥桶间距
extern double d_turn_2;//靠近锥桶时判断是否转弯的距离
extern double turn_angle_2;//靠近锥桶要转弯时的角度

extern double GPS_point_extern_lon[20];
extern double GPS_point_extern_lat[20];

extern double aim_lon;
extern double aim_lat;
extern double circle_angle;
//通过imu计算的转角
extern double imu_target;

extern char aim_point_distance[12][21];
extern float change_aim_point_distance[11];
//===================================================函数声明===================================================
void go_first(void);
void go_second(void);
void go_third(void);

void GPS_extern_straight_line(double lon1,double lat1,double lon2,double lat2);

void Go_Next(double Task_Point_lat[], double Task_Point_lon[], uint16 cnt_run);
void go(void);
//void gps_distance_test(void);

#endif /* CODE_GO_H_ */
