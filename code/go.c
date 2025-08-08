/*
 * go.c
 *
 *  Created on: 2025年5月22日
 *      Author: fengjinxu
 */
#include "go.h"
#include "servo_control.h"

//===================================================变量声明===================================================
uint16 cnt_run = 1;
double d_cone = 2;//锥桶间距
double d_turn_2 = 1;//靠近锥桶时判断是否转弯的距离
double turn_angle_2 = 45;//靠近锥桶要转弯时的角度

extern double Turn_imu;
extern double target_angle;
//extern float Daty_z;


double GPS_point_extern_lon[20]={0.0};
double GPS_point_extern_lat[20]={0.0};

//目标经纬度
double aim_lon;
double aim_lat;
//通过imu计算的转角
double imu_target;


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define TURNANGLE   90
#define BIASANGLE   -20

double circle_angle=-179.0f;   //掉头漂移角
//===================================================函数实现===================================================
void go_first()
{

//    GPS_InitAngle(lat_point_one, lon_point_one,GPS_cnt_one);
//    imuangle.Yaw-=InitAngle;
    lon_point_start = lon_point_one[0];
    lat_point_start = lat_point_one[0];
    cnt_run=1;
    judge_GPS_point(task);

    //GPS_InitAngle(lon_dcs_point_one, lat_dcs_point_one,GPS_cnt_one); 方案一时采用
    while(cnt_run<=GPS_cnt_one)
    {

        //对目标经纬度进行实时更新
        aim_lon=lon_point_one[cnt_run];
        aim_lat=lat_point_one[cnt_run];
        //实时点位获取
        GPS_GET_Current();

        if(get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon) >180)
        {
            tft180_show_float(0, 16*9, get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon) -360, 3, 1);
        }
        else tft180_show_float(0, 16*9, get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon), 3, 1);

        //速度处理
        if(cnt_run<=(GPS_cnt_one-1))
        {
            SI.aimSpeed=getAimSpeed_one(cnt_run);
        }
        else if(cnt_run==GPS_cnt_one)
        {
            SI.aimSpeed = 0;
            SI.preAimSpeed = 0;
            SI.prepreAimSpeed= 0;
            pwm_set_duty(PWM_CH1  ,  0   );
            pwm_set_duty(PWM_CH2  ,  0   );
            runState=STOP;
            break;
        }

        if(cnt_run != (GPS_cnt_one+1) / 2 )
        {
            weight = 0.8 ;
            Go_Next(lat_point_one, lon_point_one, cnt_run);
        }
        else
        {
            driftSpeed_max = 0;  // 漂移时的电机目标速度
            system_delay_time = 20;  // 漂移持续时间
            // 启动顺时针90度漂移
            drift(circle_angle);

//            // 启动逆时针45度漂移
//            drift(-45.0f);
//            weight = 0.2;
//            Go_Next(lat_point_one, lon_point_one, cnt_run);
        }

        if(get_two_points_distance(lat_time, lon_time,lat_point_one[cnt_run],lon_point_one[cnt_run])<=2)
        {
            BEEP_on();
            system_delay_ms(200);
            BEEP_off();
            cnt_run++;
        }
    }

}


//void go_second(void)//ORRN
//{
//    lon_point_start = lon_point_two[0];
//    lat_point_start = lat_point_two[0];
//
//    judge_GPS_point(task);
//    cnt_run = 1;
//    double elementDis = getAimDistance_two(cnt_run);
//    double current_distance;
//    double min_distance = 1000;
////    SI.aimSpeed=(getAimSpeed_two(cnt_run));
//    while(cnt_run <= GPS_cnt_two)
//    {
////        //对目标经纬度进行实时更新
////        aim_lon=lon_point_two[cnt_run];
////        aim_lat=lat_point_two[cnt_run];
//        //实时点位获取
//        GPS_GET_Current();
/////////////////////////////////////////////////////
//        tft180_show_float(0, 16*1, cnt_run,  3, 5);              //tft180_show_string(6*10,16*1, "cnt");
//        tft180_show_float(0, 16*2, servoPIDCal.target, 3, 1);   //tft180_show_string(6*10,16*2, "target");
//        tft180_show_float(0, 16*3, imuangle.Yaw, 3, 1);   //tft180_show_string(6*10,16*3, "Yaw");
//
//        tft180_show_float(0, 16*6, imu_target, 3, 1);              //tft180_show_string(6,16*6, "imutarget");
//
//        if(get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon) >180)
//        {
//            tft180_show_float(0, 16*7, get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon) -360, 3, 1);
//        }
//        else tft180_show_float(0, 16*7, get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon), 3, 1);
////        tft180_show_string(6*10,16*7, "azimuth");
//        tft180_show_float(0, 16*9,current_distance, 3, 3);
//        tft180_show_float(0, 16*8,elementDis, 3, 3);
////        tft180_show_float(0, 16*9, get_two_points_distance(lat_time, lon_time,lat_point_two[cnt_run],lon_point_two[cnt_run]), 3, 3);
////        tft180_show_string(6*10,16*9, "distance");current_distance
/////////////////////////////////////////////////////
//
//        //速度处理
//        if(cnt_run <= (GPS_cnt_two-1))
//        {
//            SI.aimSpeed=getAimSpeed_two(cnt_run);
//        }
//        else if(cnt_run==GPS_cnt_two)
//        {//停车
//            SI.aimSpeed = 0;
//            SI.preAimSpeed = 0;
//            SI.prepreAimSpeed= 0;
//            pwm_set_duty(PWM_CH1  ,  0   );
//            pwm_set_duty(PWM_CH2  ,  0   );
//            runState=STOP;
//            break;
//        }
////
//        if(cnt_run != (GPS_cnt_two+1) / 2 )
//        {
//            weight =0.7 ;
//            Go_Next(lat_point_two, lon_point_two, cnt_run);
//        }
//        else//转弯
//        {
//            weight = 0;
//            Go_Next(lat_point_two, lon_point_two, cnt_run);
//        }
//
//        current_distance = get_two_points_distance(lat_time, lon_time,lat_point_two[cnt_run],lon_point_two[cnt_run]);
//        if(current_distance < min_distance)
//        {
//            min_distance = current_distance;
//        }
//
////        if(current_distance <= elementDis || (current_distance > min_distance && min_distance - elementDis <= 0.25) )
//        if(current_distance <= elementDis)
//        {
//            BEEP(60);
//            cnt_run++;
//            aim_lon=lon_point_two[cnt_run];
//            aim_lat=lat_point_two[cnt_run];
//            if(cnt_run != (GPS_cnt_two+1) / 2 )
//            {
//                weight =0.7 ;
//                Go_Next(lat_point_two, lon_point_two, cnt_run);
//            }
//            else//转弯
//            {
//                weight = 0;
//                Go_Next(lat_point_two, lon_point_two, cnt_run);
//            }
//         //   if(current_distance > min_distance  && min_distance - elementDis <= 0.25)
//              //  BEEP(120);
//        }
//elementDis = getAimDistance_two(cnt_run);
//    }
//
//    servo_setduty(SERVO_PWM_MID);
//    pwm_set_duty(PWM_CH1  ,  0   );
//    pwm_set_duty(PWM_CH2  ,  0   );
//}

void go_second(void)//ORRN
{
    lon_point_start = lon_point_two[0];
    lat_point_start = lat_point_two[0];

    judge_GPS_point(task);
    cnt_run = 1;
    double elementDis = getAimDistance_two(cnt_run);
    double current_distance;
    double min_distance = 1000;
//    SI.aimSpeed=(getAimSpeed_two(cnt_run));
    while(cnt_run <= GPS_cnt_two)
    {
//        //对目标经纬度进行实时更新
//        aim_lon=lon_point_two[cnt_run];
//        aim_lat=lat_point_two[cnt_run];
        //实时点位获取
        GPS_GET_Current();
///////////////////////////////////////////////////
        tft180_show_float(0, 16*1, cnt_run,  3, 5);              //tft180_show_string(6*10,16*1, "cnt");
        tft180_show_float(0, 16*2, servoPIDCal.target, 3, 1);   //tft180_show_string(6*10,16*2, "target");
        tft180_show_float(0, 16*3, imuangle.Yaw, 3, 1);   //tft180_show_string(6*10,16*3, "Yaw");

        tft180_show_float(0, 16*6, imu_target, 3, 1);              //tft180_show_string(6,16*6, "imutarget");

        if(get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon) >180)
        {
            tft180_show_float(0, 16*7, get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon) -360, 3, 1);
        }
        else tft180_show_float(0, 16*7, get_two_points_azimuth(lat_time, lon_time, aim_lat, aim_lon), 3, 1);
//        tft180_show_string(6*10,16*7, "azimuth");
        tft180_show_float(0, 16*9,current_distance, 3, 3);
        tft180_show_float(0, 16*8,elementDis, 3, 3);
//        tft180_show_float(0, 16*9, get_two_points_distance(lat_time, lon_time,lat_point_two[cnt_run],lon_point_two[cnt_run]), 3, 3);
//        tft180_show_string(6*10,16*9, "distance");current_distance
///////////////////////////////////////////////////

        //速度处理
        if(cnt_run <= (GPS_cnt_two-1))
        {
            SI.aimSpeed=getAimSpeed_two(cnt_run);
        }
        else if(cnt_run==GPS_cnt_two)
        {//停车
            SI.aimSpeed = 0;
            SI.preAimSpeed = 0;
            SI.prepreAimSpeed= 0;
            pwm_set_duty(PWM_CH1  ,  0   );
            pwm_set_duty(PWM_CH2  ,  0   );
            runState=STOP;
            break;
        }
//
        if(cnt_run != (GPS_cnt_two+1) / 2 )
        {
            weight =0.7 ;
            Go_Next(lat_point_two, lon_point_two, cnt_run);
        }
        else//转弯
        {
            weight = 0;
            Go_Next(lat_point_two, lon_point_two, cnt_run);
        }

        current_distance = get_two_points_distance(lat_time, lon_time,lat_point_two[cnt_run],lon_point_two[cnt_run]);
        if(current_distance < min_distance)
        {
            min_distance = current_distance;
        }

//        if(current_distance <= elementDis || (current_distance > min_distance && min_distance - elementDis <= 0.25) )
        if(current_distance <= elementDis)
        {
            BEEP(60);
            cnt_run++;
            aim_lon=lon_point_two[cnt_run];
            aim_lat=lat_point_two[cnt_run];
            if(cnt_run != (GPS_cnt_two+1) / 2 )
            {
                weight =0.7 ;
                Go_Next(lat_point_two, lon_point_two, cnt_run);
            }
            else//转弯
            {
                weight = 0;
                Go_Next(lat_point_two, lon_point_two, cnt_run);
            }
         //   if(current_distance > min_distance  && min_distance - elementDis <= 0.25)
              //  BEEP(120);
        }
elementDis = getAimDistance_two(cnt_run);
    }

    servo_setduty(SERVO_PWM_MID);
    pwm_set_duty(PWM_CH1  ,  0   );
    pwm_set_duty(PWM_CH2  ,  0   );
}

//该代码需要保证imu初始化的方向和桥洞的方向平行

char aim_point_distance[12][21]={"ramp_1","ramp_2","jolt_1","jolt_2","outCross_1","outCross_2","hole_1","hole_2","grass_1","grass_2","endLine"};
float change_aim_point_distance[11]={3.0,3.0,3.0,3.0,3.0,3.0,3.0,3.0,3.0,3.0,3.0};
void go_third()
{

//    GPS_InitAngle(lat_point_one, lon_point_one,GPS_cnt_one);
//    imuangle.Yaw-=InitAngle;
    lon_point_start = lon_point_three[0];
    lat_point_start = lat_point_three[0];
    cnt_run=1;
    judge_GPS_point(task);

    //GPS_InitAngle(lon_dcs_point_one, lat_dcs_point_one,GPS_cnt_one); 方案一时采用
    while(cnt_run<=GPS_cnt_three)
    {

        //对目标经纬度进行实时更新
        aim_lon=lon_point_three[cnt_run];
        aim_lat=lat_point_three[cnt_run];
        //实时点位获取
        GPS_GET_Current();
        GPS_GET_Current_2();
        double diff_distance=get_two_points_distance(lat_time, lon_time,lat_time_2, lon_time_2);


        //速度处理
        if(cnt_run<=(GPS_cnt_three-1))
        {
            SI.aimSpeed=getAimSpeed_three(cnt_run);
        }
        else if(cnt_run==GPS_cnt_three)
        {
            SI.aimSpeed = 0;
            SI.preAimSpeed = 0;
            SI.prepreAimSpeed= 0;
            pwm_set_duty(PWM_CH1  ,  0   );
            pwm_set_duty(PWM_CH2  ,  0   );
            runState=STOP;
            break;
        }

        if(cnt_run != (GPS_cnt_three+1) / 2 )
        {
            weight = 0.7 ;
            Go_Next(lat_point_three, lon_point_three, cnt_run);
        }
        else
        {
            // 启动顺时针90度漂移
            drift(circle_angle);

//            // 启动逆时针45度漂移
//            weight = 0.2;
//            Go_Next(lat_point_one, lon_point_one, cnt_run);
        }

//        //不加两点间的距离
//        if(get_two_points_distance(lat_time, lon_time,lat_point_three[cnt_run],lon_point_three[cnt_run])<=change_aim_point_distance[cnt_run-1])
//        {
//
//            BEEP_on();
//            system_delay_ms(200);
//            BEEP_off();
//            cnt_run++;
//        }

        //加两点间的距离
        if(get_two_points_distance(lat_time, lon_time,lat_point_three[cnt_run],lon_point_three[cnt_run])<=(change_aim_point_distance[cnt_run-1]+diff_distance))
        {

            BEEP_on();
            system_delay_ms(200);
            BEEP_off();
            cnt_run++;
        }

        tft180_show_float(0,16*4,get_two_points_distance(lat_time, lon_time,lat_point_three[cnt_run],lon_point_three[cnt_run]),3,2);
        tft180_show_uint(0,16*5,cnt_run,2);
    }

}

//在两点之间生成直线，均分20份
void GPS_extern_straight_line(double lon1,double lat1,double lon2,double lat2)
{
    GPS_point_extern_lon[0]=lon1;
    GPS_point_extern_lat[0]=lat1;
    GPS_point_extern_lon[19]=lon2;
    GPS_point_extern_lat[19]=lat2;

    double err_lon=(lon2-lon1)/19.0;
    double err_lat=(lat2-lat1)/19.0;
    for(uint8 i=1;i<19;i++)
    {
        GPS_point_extern_lon[i]=(lon1+err_lon*i);
        GPS_point_extern_lat[i]=(lat1+err_lat*i);
    }

}




void Go_Next(double Task_Point_lat[], double Task_Point_lon[], uint16 cnt_run)
{
    GPS_go = 1;
    imu_go = 1;

    double go_angle = get_two_points_azimuth(Task_Point_lat[cnt_run - 1], Task_Point_lon[cnt_run - 1], Task_Point_lat[cnt_run], Task_Point_lon[cnt_run]);//目标点与起始点的角度


    if(go_angle > 180) go_angle-=360;

    imu_target = go_angle;

}



