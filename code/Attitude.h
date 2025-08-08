#ifndef Mahony_ATTITUDE_H
#define Mahony_ATTITUDE_H

#include "zf_common_typedef.h"
#include "zf_common_headfile.h"
#include "MahonyAHRS.h"



typedef struct{
  float Pitch;  //俯仰角
  float Yaw;    //偏航角
  float Roll;   //滚转角
}EulerAngleTypedef;
//这个结构体用来定义angle

bool Attitude_Init(void);
void Attitude_Calculate(void);

float subAngle(float op1, float op2);    //计算两个角度的差值，并确保结果是一个在-180度到180度范围内的角度。

extern vuint8 IsGyroOffsetReset;
extern EulerAngleTypedef imuangle;

#endif
