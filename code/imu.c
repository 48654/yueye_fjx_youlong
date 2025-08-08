/*
 * imu.c
 *
 *  Created on: 2025年5月14日
 *      Author: fengjinxu
 */
#include "imu.h"

//===================================================变量声明===================================================
gyro_param_t Gyro_Offset;//陀螺仪零飘结构体
IMU_param_t  IMU_Data;   //减去零飘数据结构体

int16 gyro_Offset_flag=0;

float T_M=0;
float Daty_Z=0;
float T_N=0;



//===================================================函数实现===================================================
//陀螺仪零飘初始化
//注意中断为5ms
int16 IMU_gyro_Offset_Init()
{
    Gyro_Offset.Xdata = 0;
    Gyro_Offset.Ydata = 0;
    Gyro_Offset.Zdata = 0;
    for (uint16_t i = 0; i < 1000; i++)
    {
        imu660ra_get_gyro();
        Gyro_Offset.Xdata += imu660ra_gyro_x;
        Gyro_Offset.Ydata += imu660ra_gyro_y;
        Gyro_Offset.Zdata += imu660ra_gyro_z;
    }

    Gyro_Offset.Xdata /= 1000;
    Gyro_Offset.Ydata /= 1000;
    Gyro_Offset.Zdata /= 1000;

    return gyro_Offset_flag=1;
}

/**
 * @brief 将采集的数值转化为实际物理值, 并对陀螺仪进行去零漂处理
 * 加速度计初始化配置 -> 测量范围: ±8g        对应灵敏度: 4096 LSB/g
 * 陀螺仪初始化配置   -> 测量范围: ±2000 dps  对应灵敏度: 16.4 LSB/dps   (degree per second)
 * @tips: gyro = (gyro_val / 16.4) °/s = ((gyro_val / 16.4) * PI / 180) rad/s
 */
void IMU_GetValues()//将采集的数值转化为实际物理值, 并对陀螺仪进行去零漂处理
{
//2000dps:IMU660--16.4
//2000dps:IMU963--14.3

    //! 陀螺仪角速度必须转换为弧度制角速度: deg/s -> rad/s
    imu660ra_get_gyro();
    IMU_Data.gyro_x = ((float) imu660ra_gyro_x - Gyro_Offset.Xdata) * PI / 180 / 16.4f;
    IMU_Data.gyro_y = ((float) imu660ra_gyro_y - Gyro_Offset.Ydata) * PI / 180 / 16.4f;
    IMU_Data.gyro_z = ((float) imu660ra_gyro_z - Gyro_Offset.Zdata) * PI / 180 / 16.4f;
}


//上面的作用是先进行零飘初始化，再转换单位
//接下来是进行积分来获取航向角


//放在5ms中断内积分
void IMU_YAW_integral()
{
    IMU_GetValues();
    if(IMU_Data.gyro_z<0.015&&IMU_Data.gyro_z>-0.015)//滤波
    {
        Daty_Z-=0;

    }
    else
    {
        IMU_Handle_180();//规划为0-180和0-(-180)   Daty_Z
        IMU_Handle_360();//规划为0-360和0-(-360)   T_M
        IMU_Handle_0();  //规划为0-正无穷和0-负无穷  T_N
    }

}

//注意imu中断初始化为5ms
void IMU_init()//IMU初始化
{

    imu660ra_init();   //IMU660惯导初始化
//    imu963ra_init();   //IMU660惯导初始化

    IMU_gyro_Offset_Init();// 陀螺仪零漂初始化

}


void IMU_SHOW()
{
//    static int ZT_FLAG=0;


    tft180_show_string(0, 16*0, "Yaw:");
    tft180_show_float(60,16*0,Daty_Z,3,6);

    tft180_show_string(0, 16*1, "T_M:");
    tft180_show_float(60,16*1,T_M,3,6);

    tft180_show_string(0, 16*2, "T_N:");
    tft180_show_float(60,16*2,T_N,3,6);

}

void IMU_Handle_180()
{
    Daty_Z-=RAD_TO_ANGLE(IMU_Data.gyro_z*0.005);//(积分过程)本来是逆时针为正,现在改为顺时针为正

    if((Daty_Z>0&&Daty_Z<=180)  ||   (Daty_Z<0&&Daty_Z>=(-180)))//顺时针
    {
        Daty_Z= +Daty_Z;
    }
    else if(Daty_Z>180 && Daty_Z<=360)
    {
        Daty_Z-=360;
    }
    else if(Daty_Z<(-180) && Daty_Z>=(-360))
    {
        Daty_Z+=360;
    }

}


void IMU_Handle_360()
{
    T_M-=RAD_TO_ANGLE(IMU_Data.gyro_z*0.005);//(积分过程)本来是逆时针为正,现在改为顺时针为正

    if(T_M>360||T_M<-360)//限制IMU的数值在0-360之间
    {
        T_M=0;
    }
}

void IMU_Handle_0()
{
    T_N-=RAD_TO_ANGLE(IMU_Data.gyro_z*0.005);//(积分过程)本来是逆时针为正,现在改为顺时针为正

}

