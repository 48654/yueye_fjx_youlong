/*
 * speed.h
 *
 *  Created on: 2025年5月17日
 *      Author: fengjinxu
 */

#ifndef CODE_SPEED_H_
#define CODE_SPEED_H_
#include "zf_common_headfile.h"

#define SI  speedInfo
#define SP  speedParam
#define TDP trackDectionParam
//===================================================结构体，枚举声明===================================================
typedef struct SpeedInfo
{
    int var[3];                //编码器值
    int nowSpeed;              //实际速度
    int aimSpeed;               //目标速度
    int preAimSpeed;           //上一次目标速度
    int prepreAimSpeed;        //上上次目标速度
    int motorPWM;              //PWM

    uint16 differential;      //差速
    uint8 realSpeedTop;       //与摄像头有关，忽略不管
} SpeedInfo;

typedef enum SpeedType
{
    NORMAL_SHIFT,       //二次公式，避免突变
    FULL_ACCELE,        //直线全速
    BRAKE,              //刹车
} SpeedType;

typedef enum BrakeType
{
    STRIGHT_BRAKE_NORMAL,           //刹车到直道正常速度
    STRIGHT_BRAKE_CURVE,            //刹车到s弯和颠簸路段等正常速度
    MINSP_BRAKE,                     //刹车到低于最小速度
} BrakeType;


typedef struct SpeedParam
{
        uint16 maxSpeed;                      // 直道最大速度   长直道速度
        uint16 minSpeed;                      // 最小速度 (全部的)

        uint16 normalSpeed;                   //normalShift变速时非弯道的最高速度，variableSpeed时非加速状态下的最高速度
        uint16 curveSpeed;                    //二次公式弯道最高速度

        uint16 speedK;                        //刹车系数
        uint16 speedK2;                       //二次公式系数，用于入弯
        uint16 annulusSpeedK2;                //s弯二次公式系数

        //各元素的速度
        uint16 constantSpeed;                 //匀速
        uint16 annulusSpeed;                  //s弯速度
        uint16 annulusMinSpeed;               //s弯最小速度
        uint16 outUCrossSpeed;                //折返减速
        uint16 grassSpeed;                     //草地速度
        uint16 rampUpSpeed[3];                //过坡道速度
        uint16 rampOnSpeed[3];                //坡上速度
        uint16 rampDownSpeed[3];              //下坡速度
        uint16 joltSpeed;                     //颠簸路段速度
        uint16 holeSpeed;                     //桥洞速度
        uint16 garageSpeed;                   //到达终点时的刹车速度（车库）

        uint16 switchSpeedTop;                //normalShift变速时切换最高速的的行数,与摄像头有关，忽略不管
        uint16 strightSpeedCut;               //长直道刹车减速
        uint16 brakeEdge_normal;              //正常速度刹车，当前速度 > 目标速度 + 阈值 ➔ 触发刹车
        uint16 brakeEdge_curve;                //弯道速度刹车，其余同上
        uint16 brakeEdge_min;                 //最低速度附近刹车，其余同上
} SpeedParam;

typedef struct TrackDectionParam
{
        uint16 strightAD;              //入直道的判断
        uint16 enterCurveAD;           //入弯减速的判断

        uint16 brakeTime;              //刹车时间
        uint16 limitTime;              //砍积分时间（没用到）

        uint16 brakeTest;              //刹车类型
        uint16 brakeTop_1;
        uint16 brakeTop_2;
        uint16 brakeTop_3;
        uint16 brakeTop_4;
        uint16 brakeTop_0;

        uint16 brakeSpeedTop_1;        //各种刹车时的TOP点
        uint16 brakeSpeedTop_2;
        uint16 brakeSpeedTop_3;
        uint16 brakeSpeedTop_4;
        uint16 brakeSpeedTop_0;

} TrackDectionParam;

typedef struct {
    double straight;
    double outUCross_Pre;
    double outUCross_After;
    double garage;
    double coneTank;
    double ramp;
    double grass;
    double jolt;
    double hole;
} ElementDistance;

//===================================================变量声明===================================================
extern volatile SpeedParam SP;
extern volatile SpeedInfo SI;
extern TrackDectionParam trackDectionParam;
extern ElementDistance elementDistance;

extern SpeedType speedType;
extern BrakeType brakeType;
//===================================================函数声明===================================================
void speed_init(void);
void speedParam_init(void);
void SpeedInfo_Init(void);
void trackDectionParam_init(void);
void ElementDistance_Init(void);

double getAimDistance_two(uint16 num);

int getAimBrakeSpeed();
uint8 isBrakeFinished(BrakeType brakeType);

int getAimSpeed_constantSpeed_one(uint16 num);
int getAimSpeed_one(uint16 num);

int getAimSpeed_constantSpeed_two(uint16 num);
int getAimSpeed_two(uint16 num);

int getAimSpeed_constantSpeed_three(uint16 num);
int getAimSpeed_three(uint16 num);
#endif /* CODE_SPEED_H_ */
