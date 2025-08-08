/*
 * judgment.h
 *
 *  Created on: 2025年5月22日
 *      Author: fengjinxu
 */

#ifndef CODE_JUDGMENT_H_
#define CODE_JUDGMENT_H_

#include "zf_common_headfile.h"

//===================================================结构体，枚举声明===================================================

//运行状态
typedef enum RunState
{
    STOP,
    READY,//准备就绪
    RUNNING,
    BRAKING, //刹车或减速
} RunState;


//速度控制模式
typedef enum RunSpeedMode
{
    VARIABLE_SPEED, //变速模式
    CONSTANT_SPEED, //恒速模式
    RUN_STOP, //停止
    Circle_RUN, //小圈模式
    CircleBig_RUN, //大圈模式
    CircleTurn_RUN, //转弯模式

} RunSpeedMode;

typedef enum{
    start,                              //起点
    straight,                           //直道
    ramp_pre,                           //坡道前
    ramp_after,                         //坡道后
    cone_tank,                          //锥桶
    startline,                          //起跑线
    outUCross_pre,                          //折返线
    outUCross_after,                    //折返线
    grass_pre,                          //草地
    grass_after,                        //草地
    jolt_pre,                           //颠簸路段
    jolt_after,                         //颠簸路段
    rampDelay,                          //下坡延时
    hole_pre,                           //桥洞
    hole_after,                         //桥洞
    garage,                             //终点（车库）
}GPS_FLAGS;

//判断目前是科目几
typedef enum{
    course_one,
    course_two,
    course_three,
    course_four,
}course;


//===================================================变量声明===================================================
extern volatile RunState runState;
extern volatile RunSpeedMode runSpeedMode;

extern volatile int16 judge_GPS_finish;

extern int16 GPS_cnt_all;
extern volatile int16 GPS_cnt_one;
extern double lon_point_one[50];
extern double lat_point_one[50];
extern GPS_FLAGS judge_GPS_Point_one[15];

extern volatile int16 GPS_cnt_two;
extern double lon_point_two[50];
extern double lat_point_two[50];
extern GPS_FLAGS judge_GPS_Point_two[15];


extern volatile int16 GPS_cnt_three;
extern double lon_point_three[50];
extern double lat_point_three[50];
extern GPS_FLAGS judge_GPS_Point_three[15];

extern volatile int16 GPS_cnt_four;
extern double lon_point_four[50];
extern double lat_point_four[50];

//===================================================函数声明===================================================
extern void GPS_Get_One(void);
extern void GPS_Get_Two(void);
extern void GPS_Get_Three(void);
void GPS_Get_four(void);
extern void judge_GPS_point(course course_judge);

void GPS_CalDeviation(void);//给目标点位减去偏差

#endif /* CODE_JUDGMENT_H_ */
