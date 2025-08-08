/*
 * judgment.c
 *
 *  Created on: 2025年5月22日
 *      Author: fengjinxu
 */
//这个库主要是为了根据gps写出对不同元素存点的判断
//同时罗列出三个科目，以及元素
#include "judgment.h"


//===================================================变量声明===================================================
volatile RunState runState = STOP;
volatile RunSpeedMode runSpeedMode = RUN_STOP;


//GPS存储指针
int16 GPS_cnt_all=0;//用于统计总共获取到的GPS点数
//每个科目存储的GPS点位,单位均为m
volatile int16 GPS_cnt_one=0;
double lon_point_one[50]={0};
double lat_point_one[50]={0};
//volatile int16 GPS_cnt_one=4;
//double lon_point_one[50]={120.041610, 120.042110, 120.042119 , 120.041597};
//double lat_point_one[50]={30.234875, 30.234872, 30.234582, 30.234557};
GPS_FLAGS judge_GPS_Point_one[15]={start};//用于科目一判断每个GPS点存储的元素

volatile int16 GPS_cnt_two=0;
double lon_point_two[50]={0};
double lat_point_two[50]={0};
//volatile int16 GPS_cnt_two=12;
//double lon_point_two[50]={120.16046142578125,120.16045379638672,120.16043853759766,120.16044616699219,120.16042327880859,120.16041564941406,120.16043853759766,120.16044616699219,120.16042327880859,120.16043853759766,120.16042327880859,120.16042327880859};
//double lat_point_two[50]={30.292517708374024,30.292537689208984,30.292552947998047,30.292572021484375,30.292585372924805,30.292608261108398,30.292610168457031,30.292587280273438,30.292564392089844,30.29255485534668,30.292533874511719,30.292516708374023};

GPS_FLAGS judge_GPS_Point_two[15]={start};//用于科目二判断每个GPS点存储的元素

volatile int16 GPS_cnt_three=0;
double lon_point_three[50]={0};
double lat_point_three[50]={0};
GPS_FLAGS judge_GPS_Point_three[15]={start};//用于判断科目三每个GPS点存储的元素

volatile int16 GPS_cnt_four=0;
double lon_point_four[50]={0};
double lat_point_four[50]={0};

volatile int16 judge_GPS_finish=0;//用于判断读点是否完毕，完毕的话值为1，否则为0

extern double lat_deviation;//经纬度偏差值
extern double lon_deviation;

//===================================================函数实现===================================================

//读取科目一的GPS点位
//cnt_one用于统计总共读取了几个点，采用全局静态变量
void GPS_Get_One()
{
    GPS_GET_Point(GPS_cnt_all);
    lon_point_one[GPS_cnt_one]=lon_point[GPS_cnt_all];
    lat_point_one[GPS_cnt_one]=lat_point[GPS_cnt_all];
    GPS_cnt_one++;
    GPS_cnt_all++;
}
//读取科目二的GPS点位
//cnt_one用于统计总共读取了几个点，采用全局静态变量
void GPS_Get_Two()
{
    GPS_GET_Point(GPS_cnt_all);
    lon_point_two[GPS_cnt_two]=lon_point[GPS_cnt_all];
    lat_point_two[GPS_cnt_two]=lat_point[GPS_cnt_all];
    GPS_cnt_two++;
    GPS_cnt_all++;
}
//读取科目三的GPS点位
//cnt_one用于统计总共读取了几个点，采用全局静态变量
void GPS_Get_Three()
{
    GPS_GET_Point(GPS_cnt_all);
    lon_point_three[GPS_cnt_three]=lon_point[GPS_cnt_all];
    lat_point_three[GPS_cnt_three]=lat_point[GPS_cnt_all];
    GPS_cnt_three++;
    GPS_cnt_all++;
}

//读取科目四的GPS点位
//cnt_one用于统计总共读取了几个点，采用全局静态变量
void GPS_Get_four()
{
    GPS_GET_Point(GPS_cnt_all);
    lon_point_four[GPS_cnt_four]=lon_point[GPS_cnt_all];
    lat_point_four[GPS_cnt_four]=lat_point[GPS_cnt_all];
    GPS_cnt_four++;
    GPS_cnt_all++;
}

//用于判断各个GPS点位代表的元素
//course_judge代表是科目几
void judge_GPS_point(course course_judge)
{
    if(course_judge==(course)course_one)
    {
        for(int i=1;i<GPS_cnt_one;i++)
        {
            if(i==1)
            {
                judge_GPS_Point_two[i]=startline;
            }
            else if(i==GPS_cnt_two)
            {
                judge_GPS_Point_two[i]=garage;
            }
            else if(i==(GPS_cnt_two/2))
            {
                judge_GPS_Point_two[i]=outUCross_pre;
            }
            else if(i==(GPS_cnt_two/2+1))
            {
                judge_GPS_Point_two[i]=outUCross_after;
            }
            else
            {
                judge_GPS_Point_two[i]=garage;
            }
        }
    }
    else if(course_judge==(course)course_two)
    {
        for(int i=0;i<GPS_cnt_two;i++)
        {
            if(i==1 || i == (GPS_cnt_two+1) / 2 + 1 || i == (GPS_cnt_two+1) / 2 - 2)
            {
                judge_GPS_Point_two[i]=straight;
            }
            else if(i==GPS_cnt_two - 1)
            {
                judge_GPS_Point_two[i]=garage;
            }
            else if(i == (GPS_cnt_two+1) / 2 - 1)
            {
                judge_GPS_Point_two[i]=outUCross_pre;
            }
            else if(i==((GPS_cnt_two+1) / 2))
            {
                judge_GPS_Point_two[i]=outUCross_after;
            }
            else
            {
                judge_GPS_Point_two[i]=cone_tank;
            }
        }
    }
    else
    {
        for(int i=1;i<GPS_cnt_three;i++)
        {
            if(i==0)
            {
                judge_GPS_Point_three[i]=startline;
            }
            else if(i==1)
            {
                judge_GPS_Point_three[i]=ramp_pre;
            }
            else if(i==2)
            {
                judge_GPS_Point_three[i]=ramp_after;
            }
            else if(i==3)
            {
                judge_GPS_Point_three[i]=jolt_pre;
            }
            else if(i==4)
            {
                judge_GPS_Point_three[i]=jolt_after;
            }
            else if(i==5)
            {
                judge_GPS_Point_three[i]=outUCross_pre;
            }
            else if(i==6)
            {
                judge_GPS_Point_three[i]=outUCross_after;
            }
            else if(i==7)
            {
                judge_GPS_Point_three[i]=hole_pre;
            }
            else if(i==8)
            {
                judge_GPS_Point_three[i]=hole_after;
            }
            else if(i==9)
            {
                judge_GPS_Point_three[i]=grass_pre;
            }
            else if(i==10)
            {
                judge_GPS_Point_three[i]=grass_after;
            }
            else if(i==11)
            {
                judge_GPS_Point_three[i]=garage;
            }
        }
    }
}

void GPS_CalDeviation(void)
{
    if(task==course_one)
    {
        for(uint8 i = 0; i < GPS_cnt_one; i++)
        {
            lat_point_one[i] += lat_deviation;
            lon_point_one[i] += lon_deviation;
        }
    }
    else if(task == course_two)
    {
        for(uint8 i = 0; i < GPS_cnt_two; i++)
        {
            lat_point_two[i] += lat_deviation;
            lon_point_two[i] += lon_deviation;
        }
    }
    else
    {
       for(uint8 i = 0; i < GPS_cnt_three; i++)
        {
            lat_point_three[i] += lat_deviation;
            lon_point_three[i] += lon_deviation;
        }
    }

    lat_point_start += lat_deviation;
    lon_point_start += lon_deviation;
}

