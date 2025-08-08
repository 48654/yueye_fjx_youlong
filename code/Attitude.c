/*
 * describe: Attitude calculate
 * 姿态解算部分
 * author:项彦凯 yankaixiang
 * date: 2022-12-25
 * date: 2024-2-3 修正
 * date: 2024-2-12
 * @description:都什么年代了还在用祖传BMX055，换个新的吧！！！
 * @description: 只需要把陀螺仪的数据传入即可，特别注意角速度 加速度单位要换算！！
 * 单位是：加速度：arbitrary units g 角速度：  单位 degrees/s
 * @description: 理论上所有陀螺仪数据一股脑塞进去即可，参数不需要调，也支持磁力计。以后姿态解算都用这个吧。飞控上扒下来的，px4都在用，大疆军工方案也是这个
 * Attitude_Calculate是姿态解算函数 可以赛循环也可以塞中断 ，Attitude_Init陀螺仪飘初始化
 * 这个代码是给大家的姿态解算的DEMO 基于imu963ra
 */



#include "Attitude.h"

EulerAngleTypedef imuangle;

// 布尔变量，标记是否已重置陀螺仪偏置
vuint8 IsGyroOffsetReset = 1; // 当该变量为0时，表示已经重置了陀螺仪偏置，然后在中断中读取传感器数据


// 全局变量，用于保存首次运行时的姿态，以及得出之后相对初始姿态的偏转角度
bool isFirstRun = true;
float firstEulerAngle[3] = {0.0f, 0.0f, 0.0f};



//==================================================================================================
#define gyroscope_threshold 5
//--------------------------------------------------------------------------------------
    static float gyroscopeOffset[3] = {0.0f, 0.0f, 0.0f};    //gyro
    float gyroscope[3] ={0.0f,0.0f,0.0f};                   //gyro
    float accelerometer[3] = {0.0f, 0.0f, 0.0f};    //acc
//    float magnetometer[3] = {0.0f, 0.0f, 0.0f};     //mag
    float eulerAngle[3] = {0.0f, 0.0f, 0.0f};       //euler angle
//--------------------------------------------------------------------------------------


//===================================================================================================

bool Attitude_Init(void)
{
    imu660ra_init();
    //===========================================================================================
    for (int i = 0; i < 1000; ++i) { //0漂初始化
        imu660ra_get_acc();
        imu660ra_get_gyro();

        //0漂初始化阈值判断
        if(fabsf(gyroscope[0])+ fabsf(gyroscope[1])+ fabsf(gyroscope[2])<gyroscope_threshold) {
            gyroscopeOffset[0] += imu660ra_gyro_transition(imu660ra_gyro_x);
            gyroscopeOffset[1] += imu660ra_gyro_transition(imu660ra_gyro_y);
            gyroscopeOffset[2] += imu660ra_gyro_transition(imu660ra_gyro_z);
        }
        else
        {
            i--;   //超过阈值了再取一次
        }
        system_delay_ms(5);  //按照自己的采样率来取值 demo是500Hz即2ms中断
    }
    gyroscopeOffset[0]/=1000;
    gyroscopeOffset[1]/=1000;
    gyroscopeOffset[2]/=1000;

    IsGyroOffsetReset = 0;

    //=============================================================================================

    Mahony_Init(200);  //设置采样率  这个是2ms解算一次 采样率为500Hz
    imu660ra_get_acc();  //利用加速度计 进行一个初始的大致位置计算。去掉这句也可以进行姿态解算但是位置收敛速度会很慢
    //默认也没加磁力计 如果有需要可以加一下，磁力计比较麻烦要进行校准
    // 不加磁力计的另一个原因是干扰太严重了.
    MahonyAHRSinit(imu660ra_acc_transition(imu660ra_acc_x),imu660ra_acc_transition(imu660ra_acc_y),imu660ra_acc_transition(imu660ra_acc_z),0,0,0);  //上电快速开始初始化
    // 重置GyroOffset更新标志，表示偏移量已初始化

    return true;
}

void Attitude_Calculate()
{
    // replace this with actual gyroscope data in degrees/s
    imu660ra_get_acc();
    imu660ra_get_gyro();
    //imu963ra_get_mag();
    //要进行角度切换 具体角度单位请看下面的注释
    gyroscope[0]= imu660ra_gyro_transition(imu660ra_gyro_x/10*10); //replace this with actual accelerometer data in degrees/s
    gyroscope[1]= imu660ra_gyro_transition(imu660ra_gyro_y/10*10);
    gyroscope[2]= imu660ra_gyro_transition(imu660ra_gyro_z/10*10);
    accelerometer[0]=imu660ra_acc_transition(imu660ra_acc_x/10*10);
    accelerometer[1]=imu660ra_acc_transition(imu660ra_acc_y/10*10);
    accelerometer[2]=imu660ra_acc_transition(imu660ra_acc_z/10*10); // replace this with actual accelerometer data in g
//    magnetometer[0]=imu660ra_mag_transition(imu660ra_mag_x);
//    magnetometer[1]=imu660ra_mag_transition(imu660ra_mag_y);
//    magnetometer[2]=imu660ra_mag_transition(imu660ra_mag_z);// replace this with actual magnetometer data in arbitrary units;
    //=================================================================
    //减去零飘 如果前面零漂去了 这里记得注释
    gyroscope[0]-= gyroscopeOffset[0];
    gyroscope[1]-= gyroscopeOffset[1];
    gyroscope[2]-= gyroscopeOffset[2];

//===================================================================================================
    //姿态解算 后三位为磁力计，一般不用就行 填0
    Mahony_update(gyroscope[0],gyroscope[1],gyroscope[2],accelerometer[0],accelerometer[1],accelerometer[2],0,0,0);
    Mahony_computeAngles(); //角度计算
    eulerAngle[0]=getPitch(); //获取Pitch
    eulerAngle[1]=getRoll(); //获取Roll
    eulerAngle[2]=getYaw();  //获取Yaw



// 如果是首次运行，保存初始姿态
    if (isFirstRun) {
        firstEulerAngle[0] = eulerAngle[0];
        firstEulerAngle[1] = eulerAngle[1];
        firstEulerAngle[2] = eulerAngle[2];
        isFirstRun = false;
    }


    else {
//        if(eulerAngle[2] > -0.015 && eulerAngle[2] < 0.015) return;
    // 计算相对于初始姿态的角度变化
            imuangle.Pitch = -subAngle(eulerAngle[0], firstEulerAngle[0]);
            imuangle.Roll = -subAngle(eulerAngle[1], firstEulerAngle[1]);
            imuangle.Yaw = -subAngle(eulerAngle[2], firstEulerAngle[2]);
    }

    // 现在，angleDiff 包含了相对于初始姿态的角度变化
    // 可以使用 angleDiff[0](Pitch), angleDiff[1](Roll), angleDiff[2](Yaw)
}


/**
 * 计算两个角度的差值，并确保结果是一个在-180度到180度范围内的角度。
 *
 * @param op1 第一个操作数，表示初始角度。
 * @param op2 第二个操作数，表示要从初始角度中减去的角度。
 * @return 返回两个角度相减后的结果，该结果经过调整，保证其在-180到180度之间。
 */
float subAngle(float op1, float op2)
{
    float angle;
    angle = op1 - op2;

//    while(angle>36) angle-=72;
//    while(angle<-36) angle+=72;
    // 如果两个角度的差值在-180度到180度之间，则直接返回该差值。
    if (op1 - op2 <= 180 && op1 - op2 >= -180)
    {
        angle = op1 - op2;
    }
    // 如果差值大于180度，则通过减去360度来调整，保证结果在-180到180度之间。
    else if (op1 - op2 > 180)
    {
        angle = op1 - op2 - 360;
    }
    // 如果差值小于-180度，则通过加上360度来调整，保证结果在-180到180度之间。
    else if (op1 - op2 < -180)
    {
        angle = op1 - op2 + 360;
    }
    return angle;
}
