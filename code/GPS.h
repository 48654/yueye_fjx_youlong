/*
 * GPS.h
 *
 *  Created on: 2025年5月15日
 *      Author: fengjinxu
 */

#ifndef CODE_GPS_H_
#define CODE_GPS_H_
#include "zf_common_headfile.h"
#include "gps_filter.h"
//===================================================结构体，枚举声明===================================================




//===================================================变量声明===================================================
extern double lon_point[50];
extern double lat_point[50];

//逐飞库获取的实时经纬度,单位为m
extern double lat_time;
extern double lon_time;

extern int16 GPS_cnt_all;
extern volatile int16 GPS_cnt_one;
extern double lon_point_one[50];
extern double lat_point_one[50];


extern volatile int16 GPS_cnt_two;
extern double lon_point_two[50];
extern double lat_point_two[50];



extern volatile int16 GPS_cnt_three;
extern double lon_point_three[50];
extern double lat_point_three[50];

extern float InitAngle ;//用于角度转换的初始角度（-180~180°）
extern double lon_dcs_CirclePoint[20][40];
extern double lat_dcs_CirclePoint[20][40];

extern double lat_deviation;//经纬度偏差值
extern double lon_deviation;
extern double lat_time_2;
extern double lon_time_2;
//extern GpsAdvancedFilter gps_filter;

//===================================================函数声明===================================================
void GPS_GET_Point(uint16 num);
extern void GPS_GET_Current(void);
void GPS_GET_Current_2(void);
void GPS_test(void);
void distance_test(void);

void GPS_Generate_Circle(double lon, double lat , float radius_cm, uint8 direction_circle, uint8 direction_comeback,uint16 point_num, uint16 start_idx);
float GPS_InitAngle(double Task_Point_Lat[], double Task_Point_Lon[],uint16 GPS_cnt);
float GPS_CalAngle_Plan1(int16 target_lat, int16 target_lon);
void GPS_Get_Deviation(void);//算坐标误差


/*尝试卡尔曼滤波*/
typedef struct {
    double lat;     // 纬度 (度)
    double lon;     // 经度 (度)
    double v_lat;   // 纬度速度 (度/秒)
    double v_lon;   // 经度速度 (度/秒)
    double p_lat;   // 纬度误差协方差
    double p_lon;   // 经度误差协方差
    double q_lat;   // 纬度过程噪声
    double q_lon;   // 经度过程噪声
    double r;       // 测量噪声
} KalmanFilter;

// 函数声明
void kalman_filter_init(KalmanFilter *kf, double r, double q);
void kalman_filter_update(KalmanFilter *kf, double lat_meas, double lon_meas, double dt);
void GPS_init(void);
#endif /* CODE_GPS_H_ */
