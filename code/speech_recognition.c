/*
 * speech_recognition.c
 *
 *  Created on: 2025Äê7ÔÂ4ÈÕ
 *      Author: fengjinxu
 */
#include "speech_recognition.h"

int8 Instruction[5]={0};
uint8 course_four_read_cnt=0;

double lat_start_course_four=0.0;
double lon_start_course_four=0.0;
void go_straight_ten()
{
    if(course_four_read_cnt==0)
    {
        GPS_GET_Current();
        lat_start_course_four=lat_time;
        lon_start_course_four=lon_time;
        course_four_read_cnt++;
    }
    SI.aimSpeed =300;
    if(get_two_points_distance(lat_time, lon_time,lat_start_course_four,lon_start_course_four)>=8)
    {
        SI.aimSpeed = 0;
        SI.preAimSpeed = 0;
        SI.prepreAimSpeed= 0;
        pwm_set_duty(PWM_CH1  ,  0   );
        pwm_set_duty(PWM_CH2  ,  0   );
        runState=STOP;
    }
}

void go_backforward_ten()
{
    if(course_four_read_cnt==0)
    {
        GPS_GET_Current();
        lat_start_course_four=lat_time;
        lon_start_course_four=lon_time;
        course_four_read_cnt++;

        Servo_Turn_Angle(180);
        SI.aimSpeed = 50;
        SI.preAimSpeed =50;
        SI.prepreAimSpeed =50;
        system_delay_ms(20);

    }
    SI.aimSpeed =300;
    if(get_two_points_distance(lat_time, lon_time,lat_start_course_four,lon_start_course_four)>=8)
    {
        SI.aimSpeed = 0;
        SI.preAimSpeed = 0;
        SI.prepreAimSpeed= 0;
        pwm_set_duty(PWM_CH1  ,  0   );
        pwm_set_duty(PWM_CH2  ,  0   );
        runState=STOP;
    }
}

void go_snake_straight()
{
    int8 cnt_turn=0;
    if(course_four_read_cnt==0)
    {
        GPS_GET_Current();
        lat_start_course_four=lat_time;
        lon_start_course_four=lon_time;
        course_four_read_cnt++;
    }
    if(cnt_turn==0)
    {
        Servo_Turn_imuAngle(20);
        cnt_turn++;
    }
    else if(cnt_turn==1)
    {
        Servo_Turn_imuAngle(-20);
        cnt_turn=0;
    }
    system_delay_ms(10);


    SI.aimSpeed =300;
    if(get_two_points_distance(lat_time, lon_time,lat_start_course_four,lon_start_course_four)>=8)
    {
        SI.aimSpeed = 0;
        SI.preAimSpeed = 0;
        SI.prepreAimSpeed= 0;
        pwm_set_duty(PWM_CH1  ,  0   );
        pwm_set_duty(PWM_CH2  ,  0   );
        runState=STOP;
    }
}

void go_snake_backforward()
{
    int8 cnt_turn=0;
    if(course_four_read_cnt==0)
    {
        GPS_GET_Current();
        lat_start_course_four=lat_time;
        lon_start_course_four=lon_time;
        course_four_read_cnt++;

        Servo_Turn_Angle(180);
        SI.aimSpeed = 50;
        SI.preAimSpeed =50;
        SI.prepreAimSpeed =50;
        system_delay_ms(20);

    }
    if(cnt_turn==0)
    {
        Servo_Turn_imuAngle(200);
        cnt_turn++;
    }
    else if(cnt_turn==1)
    {
        Servo_Turn_imuAngle(-160);
        cnt_turn=0;
    }
    system_delay_ms(10);


    SI.aimSpeed =300;
    if(get_two_points_distance(lat_time, lon_time,lat_start_course_four,lon_start_course_four)>=8)
    {
        SI.aimSpeed = 0;
        SI.preAimSpeed = 0;
        SI.prepreAimSpeed= 0;
        pwm_set_duty(PWM_CH1  ,  0   );
        pwm_set_duty(PWM_CH2  ,  0   );
        runState=STOP;
    }
}

void go_clockwise()
{
    SI.aimSpeed = 150;
    SI.preAimSpeed = 150;
    SI.prepreAimSpeed= 150;
    Servo_Turn_Angle(179);
    system_delay_ms(20);

    Servo_Turn_Angle(179);
    system_delay_ms(20);

    SI.aimSpeed = 0;
    SI.preAimSpeed = 0;
    SI.prepreAimSpeed= 0;
    pwm_set_duty(PWM_CH1  ,  0   );
    pwm_set_duty(PWM_CH2  ,  0   );
    runState=STOP;
}

void go_counterclockwise()
{
    SI.aimSpeed = 150;
    SI.preAimSpeed = 150;
    SI.prepreAimSpeed= 150;
    Servo_Turn_Angle(-179);
    system_delay_ms(20);

    Servo_Turn_Angle(-179);
    system_delay_ms(20);

    SI.aimSpeed = 0;
    SI.preAimSpeed = 0;
    SI.prepreAimSpeed= 0;
    pwm_set_duty(PWM_CH1  ,  0   );
    pwm_set_duty(PWM_CH2  ,  0   );
    runState=STOP;

}

void go_stop_one()
{
    if(course_four_read_cnt==0)
    {
        GPS_GET_Current();
        lat_start_course_four=lat_time;
        lon_start_course_four=lon_time;
        course_four_read_cnt++;
    }
    weight=0.5;
    Go_Next(lat_point_four, lon_point_four, 0);
    SI.aimSpeed=200;

    if(get_two_points_distance(lat_time, lon_time,lat_point_four[0],lon_point_four[0])<=2)
    {
        SI.aimSpeed = 0;
        SI.preAimSpeed = 0;
        SI.prepreAimSpeed= 0;
        pwm_set_duty(PWM_CH1  ,  0   );
        pwm_set_duty(PWM_CH2  ,  0   );
        runState=STOP;
    }
}

void go_stop_two()
{
    if(course_four_read_cnt==0)
    {
        GPS_GET_Current();
        lat_start_course_four=lat_time;
        lon_start_course_four=lon_time;
        course_four_read_cnt++;
    }
    weight=0.5;
    Go_Next(lat_point_four, lon_point_four, 1);
    SI.aimSpeed=200;

    if(get_two_points_distance(lat_time, lon_time,lat_point_four[1],lon_point_four[1])<=2)
    {
        SI.aimSpeed = 0;
        SI.preAimSpeed = 0;
        SI.prepreAimSpeed= 0;
        pwm_set_duty(PWM_CH1  ,  0   );
        pwm_set_duty(PWM_CH2  ,  0   );
        runState=STOP;
    }
}

void go_stop_three()
{
    if(course_four_read_cnt==0)
    {
        GPS_GET_Current();
        lat_start_course_four=lat_time;
        lon_start_course_four=lon_time;
        course_four_read_cnt++;
    }
    weight=0.5;
    Go_Next(lat_point_four, lon_point_four, 2);
    SI.aimSpeed=200;

    if(get_two_points_distance(lat_time, lon_time,lat_point_four[2],lon_point_four[2])<=2)
    {
        SI.aimSpeed = 0;
        SI.preAimSpeed = 0;
        SI.prepreAimSpeed= 0;
        pwm_set_duty(PWM_CH1  ,  0   );
        pwm_set_duty(PWM_CH2  ,  0   );
        runState=STOP;
    }
}




