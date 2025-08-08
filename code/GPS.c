/*
 * GPS.c
 *
 *  Created on: 2025年5月15日
 *      Author: fengjinxu
 */
#include "GPS.h"
#include <math.h>
//===================================================变量声明===================================================

//单位为m
double lon_point[50]={0};
double lat_point[50]={0};

//逐飞库获取的实时经纬度,单位为m
double lat_time;
double lon_time;

float InitAngle = 0;

//存储圆环点位，第一维代表第几个圆环，第二位代表第几个点
double lon_dcs_CirclePoint[20][40] = {0};
double lat_dcs_CirclePoint[20][40] = {0};

double lat_deviation = 0;
double lon_deviation = 0;
extern double lon_point_start;//起始点经纬度
extern double lat_point_start;

KalmanFilter gps_kalman_filter;//尝试卡尔曼滤波
extern GpsAdvancedFilter gps_filter;

double lat_time_2;
double lon_time_2;
//===================================================函数实现===================================================
//获取当前位置的经纬度，单位为m
//获取到的经纬度存入数组lon_point[num]和lat_point[num]中中
void GPS_GET_Point(uint16 num)
{
    double lon_test[50];
    double lon_all=0.0;
    double lat_test[50];
    double lat_all=0.0;
    for(int j=0;j<5;j++)//滤波
    {
        for(int i=1;i<2;)
        {
            if(gnss_flag==1)
            {
                gnss_data_parse();
                gnss_flag=0;
                tft180_show_string(0, 0, " writting");
                if(gnss.state==1)
                {
                    gnss.state=0;
                    lon_test[j]=gnss.longitude;
                    lon_all+=lon_test[j];
                    lat_test[j]=gnss.latitude;
                    lat_all+=lat_test[j];
                    i++;
                    tft180_show_int_colour(0, 16, RED, WHITE, i,1);
                }
            }
        }

    }
    lon_point[num]=lon_all/5.0;
    lat_point[num]=lat_all/5.0;
    tft180_show_string(0, 32, " Write is OK!");
}

//获取实时运行的经纬度
//void GPS_GET_Current()
//{
//    double lon_test[50];
//    double lon_all=0.0;
//    double lat_test[50];
//    double lat_all=0.0;
//    for(int j=0;j<5;j++)
//    {
//        for(int i=1;i<2;)
//        {
//            if(gnss_flag==1)
//            {
//                gnss_data_parse();
//                gnss_flag=0;
//                tft180_show_string(0, 0, " writting");
//                if(gnss.state==1)
//                {
//                    gnss.state=0;
//                    lon_test[j]=gnss.longitude;
//                    lon_all+=lon_test[j];
//                    lat_test[j]=gnss.latitude;
//                    lat_all+=lat_test[j];
//                    i++;
//                    tft180_show_int_colour(0, 16, RED, WHITE, i,1);
//                }
//            }
//        }
//    }
//    lon_time=lon_all/5.0;
//    lat_time=lat_all/5.0;
//    tft180_show_string(0, 32, " Write is OK!");
//}
void GPS_GET_Current()
{
    for(int i=1;i<2;)
    {
        if(gnss_flag==1)
        {
            gnss_data_parse();
            gnss_flag=0;
            tft180_show_string(0, 0, " writting");
            if(gnss.state==1)
            {
                gnss.state=0;
                lon_time=gnss.longitude;
                lat_time=gnss.latitude;
                i++;
                tft180_show_int_colour(0, 16, RED, WHITE, i,1);
            }
        }
    }

    tft180_show_string(0, 32, " Write is OK!");
}

void GPS_GET_Current_2()
{
    for(int i=1;i<2;)
    {
        if(gnss_flag==1)
        {
            gnss_data_parse();
            gnss_flag=0;
            tft180_show_string(0, 0, " writting");
            if(gnss.state==1)
            {
                gnss.state=0;
                lon_time_2=gnss.longitude;
                lat_time_2=gnss.latitude;
                i++;
                tft180_show_int_colour(0, 16, RED, WHITE, i,1);
            }
        }
    }

    tft180_show_string(0, 32, " Write is OK!");
}

void GPS_test()
{
  //  BEEP_on();
    GPS_GET_Point(0);
    tft180_show_float(0, 48, lon_point[0],3,4);
    tft180_show_float(0, 64, lat_point[0],3,4);

}

//该函数用于测gps的误差
void distance_test()
{
    double distance_one;
    GPS_GET_Point(0);
    GPS_GET_Current();

    distance_one=get_two_points_distance(lat_time, lon_time,lat_point[0],lon_point[0]);
    tft180_show_string(0,80,"distance_one:");
    tft180_show_float(0,96,distance_one,4,3);

    tft180_show_float(0,16*7,lon_time,3,5);
    tft180_show_float(80,16*8,lat_time,3,5);

    tft180_show_float(0,16*8,lon_time,3,5);
    tft180_show_float(80,16*8,lat_time,3,5);

}

//计算InitAngle
//InitAngle指起点和终点这条线和正北方向的夹角
//-180~180°
//两个参数分别为获取的gps点位，单位为m
float GPS_InitAngle(double Task_Point_Lat[], double Task_Point_Lon[],uint16 GPS_cnt)//以起始点与掉头点连线为0°起始线，故需要计算此时的初始角度，在之后的角度计算减去//参数是科目X的点位数组
{
    double startline_lon = Task_Point_Lon[0];
    double startline_lat = Task_Point_Lat[0];

    double endline_lon = Task_Point_Lon[GPS_cnt/2];
    double endline_lat = Task_Point_Lat[GPS_cnt/2];

    InitAngle = get_two_points_azimuth(startline_lon,startline_lat, endline_lon, endline_lat);
    return ((180 >= InitAngle) ? InitAngle : (InitAngle - 360));
}

//获取现在车子的位置和目标点的方位角，基准为陀螺仪的初始位置
float GPS_CalAngle_Plan1(int16 target_lat, int16 target_lon)  //输入厘米制的经纬度，计算转换后的角度
{
    float angle=get_two_points_azimuth(lat_time, lon_time, target_lat, target_lon) - InitAngle;
    return angle > -180 ? angle : angle +360;//因为要减去初始角，所以需要二次判断是否超出范围
}


/**
 * @brief 根据圆心和半径，生成一段绕锥桶（半圆形）的轨迹点（单位为厘米）
 * @param lon   圆心经度
 * @param lat   圆心纬度
 * @param radius_cm    半径（单位：米）
 * @param direction    绕行方向（0：向右（顺时针），1：向左（逆时针））
 * @param point_num    要生成的轨迹点数量    我取了20个（半圆）
 * @param start_idx    存储这些点的数组起始下标（用于写入 lon_dcs_run 和 lat_dcs_run）
 */
void GPS_Generate_Circle(double lon, double lat , float radius_cm, uint8 direction_circle, uint8 direction_comeback,uint16 point_num, uint16 start_idx)
{
    for(uint16 i = 0; i<point_num; i++)
    {
        //半圆角度：方向决定角度范围
        float angle_deg;
        if(direction_comeback == 1) //表示去终点线路上
        {
            if (direction_circle == 0) // 向右绕，顺时针
                angle_deg = -90.0f + (180.0f / (point_num )) * i;
            else // 向左绕，逆时针
                angle_deg = -90.0f - (180.0f / (point_num)) * i;
        }
        else
        {
            if (direction_circle == 0) // 向右绕，顺时针
                angle_deg = 90.0f - (180.0f / (point_num )) * i;
            else // 向左绕，逆时针
                angle_deg = 90.0f + (180.0f / (point_num)) * i;
        }

        float angle_rad = ANGLE_TO_RAD(angle_deg);//转弧度

        // 根据极坐标公式，计算点在X（东西）和Y（南北）方向上的偏移（单位：厘米）
        double offset_lon_deg = radius_cm * cosf(angle_rad);  // 沿经度方向的偏移 (cm)
        double offset_lat_deg = radius_cm * sinf(angle_rad);  // 沿纬度方向的偏移 (cm)

        lon_dcs_CirclePoint[start_idx][i] = lon + offset_lon_deg;
        lat_dcs_CirclePoint[start_idx][i] = lat + offset_lat_deg;
    }
}

void GPS_Get_Deviation(void)//计算偏差，后续目标点位需减去此偏差
{
    GPS_GET_Current();

    lat_deviation = lat_time - lat_point_start;
    lon_deviation = lon_time - lon_point_start;
}

// 修改GPS_Get_Deviation函数，只在静止时采样
//void GPS_Get_Deviation(void)
//{
//    static uint8_t samples = 0;
//
//    //if (gps_is_stationary() && gnss.state == 1)
//    {
//        lat_deviation += lat_time - lat_point_start;
//        lon_deviation += lon_time - lon_point_start;
//        samples++;
//    }
//
//    if (samples >= 10) {
//        lat_deviation /= samples;
//        lon_deviation /= samples;
//        samples = 0;
//    }
//}




// 初始化卡尔曼滤波器
void kalman_filter_init(KalmanFilter *kf, double r, double q) {
    kf->lat = 0;
    kf->lon = 0;
    kf->v_lat = 0;
    kf->v_lon = 0;
    kf->p_lat = 1;
    kf->p_lon = 1;
    kf->q_lat = q;
    kf->q_lon = q;
    kf->r = r;
}

// 更新卡尔曼滤波器状态
void kalman_filter_update(KalmanFilter *kf, double lat_meas, double lon_meas, double dt) {
    // 预测步骤
    kf->lat += kf->v_lat * dt;
    kf->lon += kf->v_lon * dt;

    kf->p_lat += (kf->q_lat * dt * dt);
    kf->p_lon += (kf->q_lon * dt * dt);

    // 更新步骤
    double k_lat = kf->p_lat / (kf->p_lat + kf->r);
    double k_lon = kf->p_lon / (kf->p_lon + kf->r);

    kf->lat += k_lat * (lat_meas - kf->lat);
    kf->lon += k_lon * (lon_meas - kf->lon);

    kf->p_lat *= (1 - k_lat);
    kf->p_lon *= (1 - k_lon);

    // 更新速度估计
    kf->v_lat = (lat_meas - kf->lat) / dt;
    kf->v_lon = (lon_meas - kf->lon) / dt;
}

void GPS_init(void)
{
    gps_filter_init(&gps_filter); // 正确初始化滤波器;
}

