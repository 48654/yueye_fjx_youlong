/*
 * imu.h
 *
 *  Created on: 2025年5月14日
 *      Author: fengjinxu
 */

#ifndef CODE_IMU_H_
#define CODE_IMU_H_
#include "zf_common_headfile.h"
//===================================================结构体，枚举声明===================================================
typedef struct{
    float Xdata;   //零飘参数X
    float Ydata;   //零飘参数Y
    float Zdata;   //零飘参数Z
}gyro_param_t ;

typedef struct{
    float acc_x;   //x轴加速度
    float acc_y;   //y轴加速度
    float acc_z;   //z轴加速度

    float gyro_x;  //x轴角速度
    float gyro_y;  //y轴角速度
    float gyro_z;  //z轴角速度
}IMU_param_t ;






//===================================================变量声明===================================================
extern int16 gyro_Offset_flag;
extern float Daty_Z;
extern float T_M;
extern float T_N;






//===================================================函数声明===================================================
int16 IMU_gyro_Offset_Init(void);
void IMU_GetValues(void);
void IMU_YAW_integral(void);
void IMU_init(void);
void IMU_SHOW(void);
void  IMU_Handle_180(void);
void  IMU_Handle_360(void);
void  IMU_Handle_0  (void);

#endif /* CODE_IMU_H_ */
