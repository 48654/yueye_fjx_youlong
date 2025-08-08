/*
 * speed.c
 *
 *  Created on: 2025年5月17日
 *      Author: fengjinxu
 */
#include "speed.h"

//===================================================变量声明===================================================
volatile SpeedParam speedParam;
volatile SpeedInfo speedInfo;
TrackDectionParam trackDectionParam;
ElementDistance elementDistance;

SpeedType speedType = FULL_ACCELE;
BrakeType brakeType = STRIGHT_BRAKE_NORMAL;




//===================================================函数实现===================================================

/*************************************************
Function: speedParam_init()
Description: 速度参数结构体初始化
Input: null
Output: null
Return: null
Others: null
Author: ZJUT
 *************************************************/
void speedParam_init()
{
    //匀速
    SP.constantSpeed = 400;

    //变速，这里是国赛最好成绩的速度
    //跑不到不要硬给，慢慢来
    //speedk这种只有参考价值，自己要重新调过
    SP.maxSpeed = 600; //直道最大速度
    SP.minSpeed = 200;
    SP.normalSpeed = 250;
    SP.curveSpeed = 215;
    //变速参数
    SP.speedK = 75; //二次公式系数，用于刹车，越小刹的越快
    SP.speedK2 = 75;//用于入弯
    SP.annulusSpeedK2 = 85; //s弯二次公式系数
    SP.strightSpeedCut = 20;  //长直道刹车减速
    SP.switchSpeedTop = 55;
    //元素
    for (int i = 0; i < 3; i++)
    {
        SP.rampUpSpeed[i] = 280;
        SP.rampOnSpeed[i] = 280;
        SP.rampDownSpeed[i] = 280;
    }
    //s弯速度
    SP.annulusSpeed = 200;
    SP.annulusMinSpeed = 200;

    SP.outUCrossSpeed=200; //折返减速

    SP.garageSpeed = 200; //到达终点时的刹车速度

    SP.grassSpeed = 300;   //草地速度

    SP.holeSpeed= 250; ////桥洞速度

    SP.joltSpeed = 200;

    SP.brakeEdge_normal = 30;
    SP.brakeEdge_curve = 30;
    SP.brakeEdge_min = 30;
}

/*************************************************
Function: trackDectionParam_init()
Description: 速度规划结构体初始化
Input: null
Output: null
Return: null
Others: null
Author: ZJUT
 *************************************************/
void trackDectionParam_init()
{
    TDP.strightAD = 15;    //入直道的判断
    TDP.enterCurveAD = 15; //入弯减速的判断

    TDP.brakeTime = 12;
    TDP.limitTime = 20;

    //brakeTest给0就用1的参数，直道能拉的最快，给1234时，top和speed递减，就是刹的越来越晚
    //不过给1234对应的maxspeed会被brakeSpeed限幅，最高速度也会低，总而言之就是调几套合适的刹车模式
    //其实没啥用，删了吧
    TDP.brakeTest = 0;
    TDP.brakeTop_1 = 57;
    TDP.brakeTop_2 = 56;
    TDP.brakeTop_3 = 52;
    TDP.brakeTop_4 = 51;
    TDP.brakeTop_0 = 49;

    TDP.brakeSpeedTop_1 = 54;
    TDP.brakeSpeedTop_2 = 52;
    TDP.brakeSpeedTop_3 = 51;
    TDP.brakeSpeedTop_4 = 49;
    TDP.brakeSpeedTop_0 = 47;

}

/*************************************************
Function: SpeedInfo_Init()
Description: 速度信息结构体初始化
Input: null
Output: null
Return: null
Others: null
Author: ZJUT
 *************************************************/
void SpeedInfo_Init()
{
    SI.var[0] = 0;
    SI.var[1] = 0;
    SI.var[2] = 0;



    SI.nowSpeed = 0;
    SI.aimSpeed = 0;
    SI.preAimSpeed = 0;
    SI.prepreAimSpeed= 0;



    SI.motorPWM = 0;

    SI.differential = 38;
    SI.realSpeedTop = YM;
}

void ElementDistance_Init(void) {
    elementDistance.straight = 2.3;             // 直道识别距离
    elementDistance.outUCross_Pre = 1.4;        // 折返点识别距离
    elementDistance.outUCross_After = 1.7;      // 折返点识别距离
    elementDistance.garage = 0.5;               // 车库识别距离
    elementDistance.coneTank = 1.5;              // 锥桶识别距离
    elementDistance.ramp = 1.2;                  // 坡道识别距离
    elementDistance.grass = 1.0;                  // 草地识别距离
    elementDistance.jolt = 1.0;                    // 颠簸路段识别距离
    elementDistance.hole = 0.7;                  // 桥洞识别距离
}

double getAimDistance_two(uint16 num)
{
    if (num >= GPS_cnt_two) return 0.8; // 默认值

    switch (judge_GPS_Point_two[num])
    {
        case straight:
            return elementDistance.straight;
        case outUCross_pre:
            return  elementDistance.outUCross_Pre;
        case outUCross_after:
            return elementDistance.outUCross_After;
        case garage:
            return elementDistance.garage;
        case cone_tank:
            return elementDistance.coneTank;
        case ramp_pre:
        case ramp_after:
            return elementDistance.ramp;
        case grass_pre:
        case grass_after:
            return elementDistance.grass;
        case jolt_pre:
        case jolt_after:
            return elementDistance.jolt;
        case hole_pre:
        case hole_after:
            return elementDistance.hole;
        default:
            return 0.8; // 默认识别距离
    }
}

/*************************************************
Function: speed_init()
Description: 速度方面大初始化
Input: null
Output: null
Return: null
Others: null
Author: ZJUT
 *************************************************/
void speed_init()
{
    speedParam_init();
    SpeedInfo_Init();
    trackDectionParam_init();
}

/*************************************************
Function: getAimBrakeSpeed()
Description: 获取刹车速度
Input: null
Output: null
Return: 刹车速度
Others: 根据不同刹车类型确定speedcut，就是减速值，然后在二次公式基础上减掉，就是刹车的速度
Author: ZJUT
 *************************************************/
int getAimBrakeSpeed()
{
    int brakeSpeed;
    int speedCut;
    int maxsp;


    switch (brakeType)
    {
        case STRIGHT_BRAKE_NORMAL:
            speedCut = SP.strightSpeedCut;

                maxsp = SP.curveSpeed;
            break;
        case STRIGHT_BRAKE_CURVE:
            speedCut = SP.strightSpeedCut;
            maxsp = SP.curveSpeed;
            break;
        case MINSP_BRAKE:
            speedCut = SP.strightSpeedCut;
            maxsp = SP.minSpeed;
            break;
    }
    brakeSpeed = (int)(maxsp - (SI.nowSpeed - maxsp) * SP.speedK) - speedCut;
    if (brakeSpeed + speedCut < SP.minSpeed)    brakeSpeed = SP.minSpeed - speedCut;
    if (brakeSpeed + speedCut > SP.normalSpeed)   brakeSpeed = SP.normalSpeed - speedCut;

    return brakeSpeed;
}


/*************************************************
Function: isBrakeFinished(int aimSpeed)
Description: 判断刹车是否完成
Input: null
Output: null
Return: 刹车是否完成,1为刹车成功
Others: null
Author: ZJUT
 *************************************************/
uint8 isBrakeFinished(BrakeType brakeType)
{

    int speed_expected;
    switch (brakeType)
    {
        case STRIGHT_BRAKE_NORMAL:
            // 直道减速

                speed_expected = SP.curveSpeed;
            break;
        case STRIGHT_BRAKE_CURVE:
            // 短直道减速
            speed_expected = SP.curveSpeed;
            break;
        case MINSP_BRAKE:
            speed_expected = SP.minSpeed;
            break;
    }

    if(SI.nowSpeed <= speed_expected) return 1;
    return 0;
}
/*************************************************
Function: getAimSpeed_constantSpeed()
Description:科目一 目标速度获取--constantSpeed
Input: 为第几个GPS点位
Output: null
Return: 匀速跑目标速度
Others: null
Author: ZJUT BOOM7_WRY
 *************************************************/
int getAimSpeed_constantSpeed_one(uint16 num)
{

    int aimSpeed = SP.constantSpeed;
    if(judge_GPS_Point_one[num]==startline)
    {
        aimSpeed = SP.maxSpeed;
    }
    else if(judge_GPS_Point_one[num]==outUCross_after)
    {
        aimSpeed = driftSpeed_max;
    }
    else if(judge_GPS_Point_one[num]==garage)
    {
        //入库后刹死
        aimSpeed =SP.maxSpeed;
    }


    else
        aimSpeed= SP.maxSpeed;
    return aimSpeed;
}


/*************************************************
Function: getAimSpeed()
Description: 获取科目二目标速度
Input: 为第几个GPS点位
Output: null
Return: 目标速度
Others: null
Author: ZJUT BOOM7_WRY
 *************************************************/
int getAimSpeed_one(uint16 num)
{
        return getAimSpeed_constantSpeed_one(num);

}
/*************************************************
Function: getAimSpeed_constantSpeed()
Description:科目二 目标速度获取--constantSpeed
Input: 为第几个GPS点位
Output: null
Return: 匀速跑目标速度
Others: null
Author: ZJUT BOOM7_WRY
 *************************************************/
int getAimSpeed_constantSpeed_two(uint16 num)
{

    int aimSpeed = SP.constantSpeed;
    if (judge_GPS_Point_two[num] == straight)
    {
        aimSpeed = SP.constantSpeed;
    }
    else if (judge_GPS_Point_two[num] == outUCross_pre)
    {
        aimSpeed = 400;
    }
    else if (judge_GPS_Point_two[num] == outUCross_after)
    {
        aimSpeed = 200;
    }
    else if (judge_GPS_Point_two[num] == garage)
    {
        //入库后刹死
        aimSpeed = SP.garageSpeed;
    }
    else if (judge_GPS_Point_two[num] == cone_tank)
    {
        aimSpeed = SP.annulusSpeed;
    }

    else
        aimSpeed = SP.constantSpeed;
    return aimSpeed;
}


/*************************************************
Function: getAimSpeed()
Description: 获取科目二目标速度
Input: 为第几个GPS点位
Output: null
Return: 目标速度
Others: null
Author: ZJUT BOOM7_WRY
 *************************************************/
int getAimSpeed_two(uint16 num)
{
        return getAimSpeed_constantSpeed_two(num);

}

/*************************************************
Function: getAimSpeed_constantSpeed()
Description:科目三 目标速度获取--constantSpeed
Input: 为第几个GPS点位
Output: null
Return: 匀速跑目标速度
Others: null
Author: ZJUT BOOM7_WRY
 *************************************************/
int getAimSpeed_constantSpeed_three(uint16 num)
{

    int aimSpeed = SP.constantSpeed;
    if(judge_GPS_Point_three[num]==startline)
    {
        aimSpeed = SP.maxSpeed;
    }
    else if(judge_GPS_Point_three[num]==outUCross_after)
    {
        aimSpeed = driftSpeed_max;
    }
    else if(judge_GPS_Point_three[num]==garage)
    {
        //入库后刹死
        aimSpeed =SP.garageSpeed;
    }
    else if(judge_GPS_Point_two[num]==ramp_after)
    {
        aimSpeed = SP.rampUpSpeed[0];
    }

    else if(judge_GPS_Point_three[num]==grass_after)
    {

        aimSpeed =SP.grassSpeed;
    }
    else if(judge_GPS_Point_three[num]==jolt_after)
    {

        aimSpeed =SP.joltSpeed;
    }
    else if(judge_GPS_Point_three[num]==hole_after)
    {

        aimSpeed =SP.holeSpeed;
    }
    else
        aimSpeed= SP.constantSpeed;
    return aimSpeed;
}


/*************************************************
Function: getAimSpeed()
Description: 获取科目三目标速度
Input: 为第几个GPS点位
Output: null
Return: 目标速度
Others: null
Author: ZJUT BOOM7_WRY
 *************************************************/
int getAimSpeed_three(uint16 num)
{
        return getAimSpeed_constantSpeed_three(num);

}



