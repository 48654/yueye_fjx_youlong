/*
 * lcd_menu.c
 *
 *  Created on: 2023年3月10日
 *      Author: 98758
 */

#define PAGE_DISP_NUM 7
#include "lcd_menu.h"

uint32 visualScope_enable = 0;
uint32 aimSpeed_visualScope = 300;
uint32 addspeed = 10;

volatile int16 task=4; //判断科目

double lon_point_start = 0;//起始点经纬度
double lat_point_start = 0;

//需要调试的参数避免奇数个uint8
//扇区是一页一页编程的 8位的变量如果是奇数个就可能会造成存下一个16位变量的时候 这一页
//只能塞一半的尴尬情况 就会卡住 所以要不就干脆全用32位的 8位的调参范围就到255也有点小

//----------------------------------   主菜单参数   -------------------------------

uint32 *EEPROM_DATA[] =
{
        //for Menu_RunMode
        (uint32 *)&runState,
        (uint32 *)&runSpeedMode,

//        //for servoPID
//        (uint32 *)&PID_core_Structure_w.kp,
//        (uint32 *)&PID_core_Structure_w.kd_in,
//        (uint32 *)&SERVO_PWM_MID,
//        (uint32 *)&aimazimuth,

        //for motorPID
        (uint32 *)&Motor_duty,

        //for Menu_SpeedPara
        (uint32 *)&SP.constantSpeed,
        (uint32 *)&SP.maxSpeed,
        (uint32 *)&SP.minSpeed,
        (uint32 *)&SP.curveSpeed,
        (uint32 *)&SP.normalSpeed,
        (uint32 *)&SP.strightSpeedCut,
        (uint32 *)&SP.switchSpeedTop,
        (uint32 *)&SP.speedK,
        (uint32 *)&SP.speedK2,
        (uint32 *)&SP.annulusSpeedK2,
        (uint32 *)&SP.brakeEdge_normal,
        (uint32 *)&SP.brakeEdge_curve,
        (uint32 *)&SP.brakeEdge_min,
        (uint32 *)&SP.grassSpeed,
        (uint32 *)&SP.outUCrossSpeed,
        (uint32 *)&SP.annulusSpeed,
        (uint32 *)&SP.rampUpSpeed[0],
        (uint32 *)&SP.joltSpeed,
        (uint32 *)&SP.holeSpeed,
        (uint32 *)&SP.garageSpeed,

        //for Menu_Motor_PID
        (uint32 *)&zjutPIDParam.kp,
        (uint32 *)&zjutPIDParam.ki,
        (uint32 *)&zjutPIDParam.kd,
        (uint32 *)&zjutPIDParam.change_ki,
        (uint32 *)&zjutPIDParam.change_kib,

        //GPS
//        (uint32 *)&GPS_num_show,
        (uint32 *)&GPS_cnt_all,

};


//----------------------------------   主菜单列表   -------------------------------
// 一级菜单


MENU_PRMT MainMenu_Prmt;

MENU_TABLE MainMenu_Table[] =
{
        {(uint8 *)"1.Servo         ", Menu_Servo, NULL},
        {(uint8 *)"2.Motor         ", Menu_Motor, NULL},
        {(uint8 *)"3.SpeedPara    ", Menu_SpeedPara, NULL},      //  速度参数
        {(uint8 *)"4.DistancePara ", Menu_DistancePara, NULL},
        {(uint8 *)"5.DistancePara3 ", Menu_DistancePara_Three, NULL},
        {(uint8 *)"6.GPS           ", Menu_GPS, NULL},
        {(uint8 *)"7.Path          ", Menu_Path, NULL},
//        {(uint8 *)"9.WriteFlash   ", Menu_WriteFlash, NULL}, //  读FLASH
//        {(uint8 *)"10.ReadFlash   ", Menu_ReadFlash, NULL},  //  读FLASH

};

MENU_PRMT Servo_Prmt;

MENU_TABLE Servo_MenuTable[] =
{
        {(uint8 *)"1.Servo_test  ", Menu_Servotest, NULL},//用来调整速度
};

void Menu_Servo(void)
{
    tft180_clear();

    uint8 menuNum;

    menuNum = sizeof(Servo_MenuTable) / sizeof(Servo_MenuTable[0]); // 菜单项数

    Menu_Process((uint8 *)"   -= Servo =-   ", &Servo_Prmt, Servo_MenuTable, menuNum);
}

MENU_PRMT Servotest_Prmt;

MENU_TABLE Servotest_MenuTable[] =
{
        {(uint8 *)"1.Turn_Angle  ", Menu_Turn_Angle, NULL},
        {(uint8 *)"1.Turn_imuAngle  ", Menu_Turn_imuAngle, NULL},//用来调整速度
};

void Menu_Servotest(void)
{
    tft180_clear();

    uint8 menuNum;

    menuNum = sizeof(Servo_MenuTable) / sizeof(Servo_MenuTable[0]); // 菜单项数

    Menu_Process((uint8 *)"  -= Servotext =- ", &Servotest_Prmt, Servotest_MenuTable, menuNum);
}

void Menu_Turn_Angle(void)
{
    double angle = 0;
    tft180_show_string(0, 32, "angle: ");
    tft180_show_float(80, 32, angle, 3, 1);
    do
    {
        KeySan();
        switch (keymsg.key)
        {
            case KEY_U:
                angle += 10;

                break;

            case KEY_D:
                angle -= 10;
                break;

            case KEY_L:

                break;

            case KEY_R:
                break;
            default:
                break;
        }
        tft180_show_string(0, 32, "angle: ");
        tft180_show_float(80, 32, angle, 3, 1);
        Servo_Turn_Angle(angle);
    } while (keymsg.key != KEY_B);
}

void Menu_Turn_imuAngle(void)
{
    double angle = 0;
    tft180_show_string(0, 32, "angle: ");
    tft180_show_float(80, 32, angle, 3, 1);
    do
    {
        KeySan();
        switch (keymsg.key)
        {
            case KEY_U:
                angle += 10;

                break;

            case KEY_D:
                angle -= 10;
                break;

            case KEY_L:

                break;

            case KEY_R:
                break;
            default:
                break;
        }
        Servo_Turn_imuAngle(angle);
    } while (keymsg.key != KEY_B);
}

//2级菜单2 Motor

MENU_PRMT Motor_Prmt;

MENU_TABLE Motor_MenuTable[] =
{
        {(uint8 *)"0.visualScope  ", Menu_visualScope, NULL},//用来调整速度
        {(uint8 *)"2.param        ", Menu_motorParam, NULL},
        {(uint8 *)"2.driver_test  ", motor_test, NULL},

};

void Menu_Motor()
{
    tft180_clear();

    uint8 menuNum;

    menuNum = sizeof(Motor_MenuTable) / sizeof(Motor_MenuTable[0]); // 菜单项数

    Menu_Process((uint8 *)"   -= Motor =-   ", &Motor_Prmt, Motor_MenuTable, menuNum);
}

MENU_PRMT visualScope_Prmt;

MENU_TABLE visualScope_MenuTable[] =
{
        {(uint8 *)"0.scopeEnable  ", Menu_Null, (uint32 *)&visualScope_enable},
        {(uint8 *)"1.aimSpeed+300", Menu_CHANGE_AIMSPEED, (uint32 *)&aimSpeed_visualScope},

        {(uint8 *)"2.addspeed     ", Menu_Null, (uint32 *)&addspeed},
};

void Menu_visualScope()
{
    tft180_clear();

    uint8 menuNum;

    menuNum = sizeof(visualScope_MenuTable) / sizeof(visualScope_MenuTable[0]); // 菜单项数

    Menu_Process((uint8 *)"   -= Motor =-   ", &visualScope_Prmt, visualScope_MenuTable, menuNum);
}

void Menu_CHANGE_AIMSPEED()
{
    Site_t site;
    site.x = 120;
    site.y = (1 + visualScope_Prmt.Cursor) * 16;
    tft180_set_color(RED, WHITE);
    tft180_show_int(site.x, site.y,(int)(aimSpeed_visualScope), 4);

    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                aimSpeed_visualScope += addspeed;
                tft180_set_color(RED, WHITE);
                tft180_show_int(site.x, site.y,(int)(aimSpeed_visualScope), 4);
                break;

            case KEY_D:
                aimSpeed_visualScope -= addspeed;
                tft180_set_color(RED, WHITE);
                tft180_show_int(site.x, site.y,(int)(aimSpeed_visualScope), 4);
                break;

            case KEY_L:
                aimSpeed_visualScope -= addspeed;
                tft180_set_color(RED, WHITE);
                tft180_show_int(site.x, site.y,(int)(aimSpeed_visualScope), 4);
                break;

            case KEY_R:
                aimSpeed_visualScope += addspeed;
                tft180_set_color(RED, WHITE);
                tft180_show_int(site.x, site.y,(int)(aimSpeed_visualScope), 4);
                break;

            default:
                break;
        }
        tft180_show_string(0, 7 * 16, "var:");
        tft180_show_int(50, 7 * 16, SI.var[0], 4);
    } while (keymsg.key != KEY_B);
    tft180_set_color(RED, WHITE);
    tft180_show_int(site.x, site.y, (int)(aimSpeed_visualScope), 4);

}

MENU_PRMT motorParam_ZjutPID_Prmt;

MENU_TABLE motorParam_ZjutPID_MenuTable[] =
{
        {(uint8 *)"0.p            ", Menu_Null, (uint32 *)&zjutPIDParam.kp},
        {(uint8 *)"1.i            ", Menu_Null, (uint32 *)&zjutPIDParam.ki},
        {(uint8 *)"2.d            ", Menu_Null, (uint32 *)&zjutPIDParam.kd},
        {(uint8 *)"3.change_ki    ", Menu_Null, (uint32 *)&zjutPIDParam.change_ki},
        {(uint8 *)"4.change_kib   ", Menu_Null, (uint32 *)&zjutPIDParam.change_kib},
};

MENU_PRMT Camera_Prmt;

void Menu_motorParam()
{
    tft180_clear();

    uint8 menuNum;
    menuNum = sizeof(motorParam_ZjutPID_MenuTable) / sizeof(motorParam_ZjutPID_MenuTable[0]); // 菜单项数
    Menu_Process((uint8 *)"    -=  ZjutPID  =-     ", &motorParam_ZjutPID_Prmt, motorParam_ZjutPID_MenuTable, menuNum);


}


// 二级菜单  速度参数
MENU_PRMT SpeedPara_Prmt;

MENU_TABLE SpeedPara_MenuTable_Constant[] =
{
        {(uint8 *)"0.constant     ", Menu_Null, (uint32 *)&SP.constantSpeed},
        {(uint8 *)"1.annulus      ", Menu_Null, (uint32 *)&SP.annulusSpeed},
        {(uint8 *)"2.grassSpeed    ", Menu_Null, (uint32 *)&SP.grassSpeed},
        {(uint8 *)"4.outUCROSp  ", Menu_Null, (uint32 *)&SP.outUCrossSpeed},
        {(uint8 *)"5.rampSp   ", Menu_Null, (uint32 *)&SP.rampUpSpeed[0]},
        {(uint8 *)"6.joltSpeed  ", Menu_Null, (uint32 *)&SP.joltSpeed},
        {(uint8 *)"7.holeSpeed ", Menu_Null, (uint32 *)&SP.holeSpeed },
        {(uint8 *)"7.garageSpeed ", Menu_Null, (uint32 *)&SP.garageSpeed },
};

void Menu_SpeedPara()
{
    tft180_clear();

    uint8 menuNum;
     menuNum = sizeof(SpeedPara_MenuTable_Constant) / sizeof(SpeedPara_MenuTable_Constant[0]); // 菜单项数
     Menu_Process((uint8 *)"  -= Constant =-   ", &SpeedPara_Prmt, SpeedPara_MenuTable_Constant, menuNum);

}


// 二级菜单  距离参数
MENU_PRMT DistancePara_Prmt;

MENU_TABLE DistancePara_MenuTable_Constant[] =
{
        {(uint8 *)"1.straight     ", adjustDisParam, NULL},
        {(uint8 *)"2.outUCross_Pre      ", adjustDisParam, NULL},
        {(uint8 *)"3.outUCross_After    ", adjustDisParam, NULL},
        {(uint8 *)"4.garage  ", adjustDisParam, NULL},
        {(uint8 *)"5.coneTank   ", adjustDisParam, NULL},


};

void Menu_DistancePara()
{
    tft180_clear();
    uint8 menuNum;
     menuNum = sizeof(DistancePara_MenuTable_Constant) / sizeof(DistancePara_MenuTable_Constant[0]); // 菜单项数
     Menu_Process((uint8 *)"  -= Constant =-   ", &DistancePara_Prmt, DistancePara_MenuTable_Constant, menuNum);
}

float outCross_distance=2.4;
uint8 cnt_distance_change=0;
// 二级菜单  科三距离参数
MENU_PRMT DistancePara_three_Prmt;

MENU_TABLE DistanceParaThr_MenuTable_Constant[] =
{

        {(uint8 *)"1.Distance_change_cnt", Distance_change_adjust, NULL},
        {(uint8 *)"2.Distance_change", Distance_change_adjust_dis, NULL},

};

void Menu_DistancePara_Three()
{
    tft180_clear();
    uint8 menuNum;
     menuNum = sizeof(DistanceParaThr_MenuTable_Constant) / sizeof(DistanceParaThr_MenuTable_Constant[0]); // 菜单项数
     Menu_Process((uint8 *)"  -= Constant =-   ", &DistancePara_three_Prmt, DistanceParaThr_MenuTable_Constant, menuNum);
}
void Distance_change_adjust(){


    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                cnt_distance_change++;
                if(cnt_distance_change>10)
                    cnt_distance_change=10;
                else if(cnt_distance_change<0)
                    cnt_distance_change=0;

                tft180_show_string(0,16*4,aim_point_distance[cnt_distance_change]);
                tft180_show_float(0, 16*5, change_aim_point_distance[cnt_distance_change],2,1);
                break;

            case KEY_D:
                cnt_distance_change--;

                if(cnt_distance_change>10)
                    cnt_distance_change=10;
                else if(cnt_distance_change<0)
                    cnt_distance_change=0;
                tft180_show_string(0,16*4,aim_point_distance[cnt_distance_change]);
                tft180_show_float(0, 16*5, change_aim_point_distance[cnt_distance_change],2,1);

                break;

            case KEY_L:
                cnt_distance_change-=2;
                if(cnt_distance_change>10)
                    cnt_distance_change=10;
                else if(cnt_distance_change<0)
                    cnt_distance_change=0;
                tft180_show_string(0,16*4,aim_point_distance[cnt_distance_change]);
                tft180_show_float(0, 16*5, change_aim_point_distance[cnt_distance_change],2,1);

                break;

            case KEY_R:
                cnt_distance_change+=2;

                if(cnt_distance_change>10)
                    cnt_distance_change=10;
                else if(cnt_distance_change<0)
                    cnt_distance_change=0;
                tft180_show_string(0,16*4,aim_point_distance[cnt_distance_change]);
                tft180_show_float(0, 16*5, change_aim_point_distance[cnt_distance_change],2,1);

                break;

            default:
                break;
        }
    } while (keymsg.key != KEY_B);
}

void Distance_change_adjust_dis(){


    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                outCross_distance+=0.1;

                tft180_show_string(0,16*4,aim_point_distance[cnt_distance_change]);
                tft180_show_float(0, 16*5, change_aim_point_distance[cnt_distance_change],2,1);
                break;

            case KEY_D:
                outCross_distance-=0.1;

                tft180_show_string(0,16*4,aim_point_distance[cnt_distance_change]);
                tft180_show_float(0, 16*5, change_aim_point_distance[cnt_distance_change],2,1);
                break;

            case KEY_L:
                change_aim_point_distance[cnt_distance_change]-=0.1;
                tft180_show_string(0,16*4,aim_point_distance[cnt_distance_change]);
                tft180_show_float(0, 16*5, change_aim_point_distance[cnt_distance_change],2,1);
                break;

            case KEY_R:
                change_aim_point_distance[cnt_distance_change]+=0.1;
                tft180_show_string(0,16*4,aim_point_distance[cnt_distance_change]);
                tft180_show_float(0, 16*5, change_aim_point_distance[cnt_distance_change],2,1);
                break;

            default:
                break;
        }
    } while (keymsg.key != KEY_B);
}
MENU_PRMT GPS_Prmt;

MENU_TABLE GPS_MenuTable[] =
{
        {(uint8 *)"1.switch_task     ", switch_task, NULL},
        {(uint8 *)"1.GPS_data_Read     ", Menu_GPS_Read, NULL},
        {(uint8 *)"1.GPS_flash_Write     ", Menu_flash_Write, NULL},
        {(uint8 *)"1.GPS_flash_Read     ",Menu_flash_read, NULL},
        {(uint8 *)"5.Test_Draw_Path     ", test_draw_path, NULL},
       // {(uint8 *)"2.GPS_Show_run    ", Menu_GPS_Point_Show, NULL},


};

void Menu_GPS(void)
{
    tft180_full(WHITE);
    uint8 menuNum;
    menuNum = sizeof(GPS_MenuTable) / sizeof(GPS_MenuTable[0]); // 菜单项数
    Menu_Process((uint8 *)" -=    GPS      =- ", &GPS_Prmt, GPS_MenuTable, menuNum);
}

void switch_task()
{
    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                task=0;
                tft180_show_string(0,0,"course:");
                tft180_show_int_colour(60, 0, RED, WHITE, task, 1);
                break;

            case KEY_D:
                task=1;
                tft180_show_string(0,0,"course:");
                tft180_show_int_colour(60, 0, RED, WHITE, task, 1);
                break;

            case KEY_R:
                task=2;
                tft180_show_string(0,0,"course:");
                tft180_show_int_colour(60, 0, RED, WHITE, task, 1);
                break;

            case KEY_L:
                task=3;
                tft180_show_string(0,0,"course:");
                tft180_show_int_colour(60, 0, RED, WHITE, task, 1);
                break;
            default:
                break;
        }
    } while (keymsg.key != KEY_B);
}

//上是存点，下是退出存点
void Menu_GPS_Read()
{
    path_drawer_init(&path_drawer);
    path_drawer.scale = 1.0; // 设置合适的缩放比例
    do
    {
        KeySan();
        switch (keymsg.key)
        {
            case KEY_U:
                if(task==course_one)
                {
                    GPS_Get_One();

                    tft180_show_string(0,0,"cnt_one:");
                    tft180_show_int_colour(60, 0, RED, WHITE, GPS_cnt_one, 2);
                }
                if(task==course_two)
                {
                    GPS_Get_Two();

                    tft180_show_string(0,0,"cnt_two:");
                    tft180_show_int_colour(60, 0, RED, WHITE, GPS_cnt_two, 2);
                }
                if(task==course_three)
                {
                    GPS_Get_Three();

                    tft180_show_string(0,0,"cnt_three:");
                    tft180_show_int_colour(60, 0, RED, WHITE, GPS_cnt_three, 2);
                }
                if(task==course_four)
                {
                    GPS_Get_four();

                    tft180_show_string(0,0,"cnt_three:");
                    tft180_show_int_colour(60, 0, RED, WHITE, GPS_cnt_three, 2);
                }
                break;
            case KEY_R:
                judge_GPS_finish=1;

                if(task==course_one)
                {
                   lon_point_start = lon_point_one[0];
                   lat_point_start = lat_point_one[0];
                }
                if(task==course_two)
                {
                   lon_point_start = lon_point_two[0];
                   lat_point_start = lat_point_two[0];
                }
                if(task==course_three)
                {
                   lon_point_start = lon_point_three[0];
                   lat_point_start = lat_point_three[0];
                }
                if(task==course_four)
                {
                   lon_point_start = lon_point_four[0];
                   lat_point_start = lat_point_four[0];
                }
                tft180_show_string(0,100,"finish");
                tft180_show_string(0,80,"cnt_all");
                tft180_show_int_colour(60, 80, RED, WHITE, GPS_cnt_all, 1);

                break;
            default:
                break;
        }
    }while(judge_GPS_finish!=1);
//    tft180_show_string(0,60,"finish");
//    system_delay_ms(500);
//    tft180_show_string(0,80,"cnt_all");
//    tft180_show_int_colour(60, 80, RED, WHITE, GPS_cnt_all, 1);
}

void Menu_flash_Write()
{
    tft180_show_string(0,80,"Write");
    Menu_GPS_Write_all();

}

void Menu_flash_read()
{
    tft180_show_string(0,80,"Read");
    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                task=course_one;
                Menu_GPS_Read_one();
                tft180_show_string(0,0,"course:");
                tft180_show_int_colour(60, 0, RED, WHITE, task, 1);


                break;

            case KEY_D:
                task=course_two;
                Menu_GPS_Read_two();
                tft180_show_string(0,0,"course:");
                tft180_show_int_colour(60, 0, RED, WHITE, task, 1);

                break;

            case KEY_R:
                task=course_three;
                Menu_GPS_Read_three();
                tft180_show_string(0,0,"course:");
                tft180_show_int_colour(60, 0, RED, WHITE, task, 1);

                break;
            default:
                break;
        }
    } while (keymsg.key != KEY_B);
}


// 新增测试路径绘制函数
void test_draw_path(void)
{
    PathDrawer drawer;

    // 测试路径数据 (示例经纬度)
    double test_lon[] = {
        0,    // 起点 (中心)
        20,   // 东20米
        0,    // 返回中心
        -20,  // 西20米
        0,    // 返回中心
        0,    // 保持
        0,    // 保持
        0     // 终点
    };

    double test_lat[] = {
        0,    // 起点
        0,    // 保持
        0,    // 保持
        0,    // 保持
        0,    // 保持
        20,   // 北20米
        0,    // 返回中心
        -20   // 南20米
    };
    uint16_t num_points = sizeof(test_lon)/sizeof(test_lon[0]);



    // 绘制测试路径
    draw_gps_path(&drawer, test_lon, test_lat, num_points);

    // 显示完成信息
    tft180_show_string(0, 16*7, "Path Drawn!");
    system_delay_ms(5000);
}

//设置起始点
void GPS_Set_Startpoint(void)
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
                lon_point_start=gnss.longitude;
                lat_point_start=gnss.latitude;
                i++;
                tft180_show_int_colour(0, 16, RED, WHITE, i,1);
                tft180_show_string(0, 32, " Write is OK!");
            }
        }
    }
}
//----------------------------------   主菜单函数   -------------------------------

/******************************************************************************
 * FunctionName   : MainMenu_Set()
 * Description    : 常规设置
 * EntryParameter : None
 * ReturnValue    : None
 *******************************************************************************/
void MainMenu_Set(void)
{
    if (GET_SWITCH1())
    {
        Read_EEPROM();
//        Menu_GPS_Read();
//        Menu_Point_Read();
    }

    tft180_full(WHITE);
    ExitMenu_flag = 0;
    tft180_full(WHITE);
    uint8 menuNum = sizeof(MainMenu_Table) / sizeof(MainMenu_Table[0]); // 菜单项数
    Menu_Process((uint8 *)" -= 1.Setting   =- ", &MainMenu_Prmt, MainMenu_Table, menuNum);

    Write_EEPROM();
//    Menu_GPS_Write();
//    Menu_Point_Write();
    tft180_full(WHITE);
}

/******************************************************************************
 * FunctionName   : Menu_Process()
 * Description    : 处理菜单项
 * EntryParameter : menuName - 菜单名称，prmt - 菜单参数，table - 菜单表项, num - 菜单项数
 * ReturnValue    : None
 ******************************************************************************/
void Menu_Process(uint8 *menuName, MENU_PRMT *prmt, MENU_TABLE *table, uint8 num)
{
    KEY_e key;
    Site_t site;

    uint8 page; //显示菜单需要的页数

    if (num - PAGE_DISP_NUM <= 0)
        page = 1;
    else
    {
        page = num - PAGE_DISP_NUM + 1;
        num = PAGE_DISP_NUM;
    }

    // 显示项数和页数设置
    Menu_PrmtInit(prmt, num, page);

    do
    {
        tft180_show_string_colour((uint16)0, (uint16)0, RED, WHITE, (const int8 *)menuName); //显示菜单标题
        // 显示菜单项
        Menu_Display(table, prmt->PageNo, prmt->DispNum, prmt->Cursor);
        key = KeySan(); //获取按键

        if (Menu_Move(prmt, key) == 0) //菜单移动 按下确认键
        {
            // 判断此菜单项有无需要调节的参数 有则进入参数调节
            if (table[prmt->Index].DebugParam != NULL && table[prmt->Index].ItemHook == Menu_Null)
            {
                site.x = 16*6;
                site.y = (1 + prmt->Cursor) * 16;

                tft180_show_uint_colour(site.x, site.y, WHITE, RED, *(table[prmt->Index].DebugParam),4);
                adjustParam(site, table[prmt->Index].DebugParam, 4, WHITE, RED);
            }
            // 不是参数调节的话就执行菜单函数
            else
            {
                table[prmt->Index].ItemHook(); // 执行相应项
            }
        }
    } while (prmt->ExitMark == 0 && ExitMenu_flag == 0);

    tft180_full(WHITE);
}

/******************************************************************************
 * FunctionName   : Menu_PrmtInit()
 * Description    : 初始化菜单参数
 * EntryParameter : prmt - 菜单参数, num - 每页显示项数, page - 最大显示页数
 * ReturnValue    : None
 *******************************************************************************/
void Menu_PrmtInit(MENU_PRMT *prmt, uint8 num, uint8 page)
{
    prmt->ExitMark = 0; //清除退出菜单标志

    prmt->Cursor = 0;    //光标清零
    prmt->PageNo = 0;    //页清零
    prmt->Index = 0;     //索引清零
    prmt->DispNum = num; //页最多显示项目数

    prmt->MaxPage = page; //最多页数
}

/******************************************************************************
 * FunctionName   : Menu_Display()
 * Description    : 显示菜单项
 * EntryParameter : page - 显示页，dispNum - 每一页的显示项，cursor - 光标位置
 * ReturnValue    : None
 *******************************************************************************/
void Menu_Display(MENU_TABLE *menuTable, uint8 pageNo, uint8 dispNum, uint8 cursor)
{
    uint8 i;
    Site_t site;

    for (i = 0; i < dispNum; i++)
    {
        if (cursor == i)
        {
            /* 反白显示当前光标选中菜单项 */
            site.x = 0;
            site.y = (i + 1) * 16;
            tft180_show_string_colour(site.x, site.y, WHITE, BLUE, (const int8 *)menuTable[pageNo + i].MenuName);
            /* 若此菜单项有需要调的参数，则显示该参数 */
            if (menuTable[pageNo + i].DebugParam != NULL)
            {
                site.x = 120;

                uint16 num_t = (*(menuTable[pageNo + i].DebugParam));
                tft180_show_uint_colour(site.x, site.y, RED, WHITE, num_t,4);
            }
        }
        else
        {
            /* 正常显示其余菜单项 */
            site.x = 0;
            site.y = (i + 1) * 16;
            tft180_show_string_colour(site.x, site.y, BLUE, WHITE, (const int8 *)menuTable[pageNo + i].MenuName);
            /* 若此菜单项有需要调的参数，则显示该参数 */
            if (menuTable[pageNo + i].DebugParam != NULL)
            {
                site.x = 120;

                uint16 num_t = (*(menuTable[pageNo + i].DebugParam));

                tft180_show_uint_colour(site.x, site.y, RED, WHITE, num_t,4);
            }
            /*else if (showDirFlag && pageNo + i == 0)
                        {
                            showDir();
                        }*/
        }
    }
}

/******************************************************************************
 * FunctionName   : KeySan()
 * Description    : 按键获取
 * EntryParameter : None
 * ReturnValue    : 按键值
 *******************************************************************************/
KEY_e KeySan(void)
{
    while (keymsg.status == KEY_UP && !ExitMenu_flag)
    {
        system_delay_ms(5);
    }
    keymsg.status = KEY_UP;
    return keymsg.key;
}

/******************************************************************************
 * FunctionName   : Menu_Move()
 * Description    : 菜单移动
 * EntryParameter :  prmt - 菜单参数, key - 按键值
 * ReturnValue    : 有确认返回0，否则返回1
 ******************************************************************************/
uint8 Menu_Move(MENU_PRMT *prmt, KEY_e key)
{
    uint8 rValue = 1;

    switch (key)
    {
        case KEY_U: // 向上
        {
            if (prmt->Cursor != 0) // 光标不在顶端
            {
                prmt->Cursor--; // 光标上移
            }
            else // 光标在顶端
            {
                if (prmt->PageNo != 0) // 页面没有到最小
                {
                    prmt->PageNo--; // 向上翻
                }
                else
                {
                    prmt->Cursor = prmt->DispNum - 1; // 光标到底
                    prmt->PageNo = prmt->MaxPage - 1; // 最后页
                }
            }
            break;
        }

        case KEY_D: // 向下
        {
            if (prmt->Cursor < prmt->DispNum - 1) // 光标没有到底，移动光标
            {
                prmt->Cursor++; // 光标向下移动
            }
            else // 光标到底
            {
                if (prmt->PageNo < prmt->MaxPage - 1) // 页面没有到底，页面移动
                {
                    prmt->PageNo++; // 下翻一页
                }
                else // 页面和光标都到底，返回开始页
                {
                    prmt->Cursor = 0;
                    prmt->PageNo = 0;
                }
            }
            break;
        }
        case KEY_B: // 确认
        {
            prmt->Index = prmt->Cursor + prmt->PageNo; //计算执行项的索引
            rValue = 0;

            break;
        }
        case KEY_L: // 左键返回上级菜单
        {
            //prmt->Cursor = 0;
            //prmt->PageNo = 0;
            prmt->ExitMark = 1;

            break;
        }
        case KEY_R: // 右键跳到底部
        {
            prmt->Cursor = prmt->DispNum - 1; // 光标到底
            prmt->PageNo = prmt->MaxPage - 1; // 最后页

            break;
        }

        default:
            break;
    }
    return rValue; // 返回执行索引
}

void adjustParam(Site_t site, uint16 *param, uint8 max_param_bit, uint16 Color, uint16 bkColor)
{
    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                if (*param <= 65534)
                    (*param)++;
                break;

            case KEY_D:
                if (*param >= 1)
                    (*param)--;
                break;

            case KEY_L:
                if (*param >= 10)
                    (*param) -= 10;
                break;

            case KEY_R:
                if (*param <= 65525)
                    (*param) += 10;
                break;

            default:
                break;
        }
        tft180_show_uint_colour(site.x, site.y, Color, bkColor, *param,6);
    } while (keymsg.key != KEY_B);
}
//////////////////////////
void adjustDisParam()
{
    tft180_clear();
    double *p;
    switch(DistancePara_Prmt.Cursor)
    {
        case(0):
            p = &elementDistance.straight;break;
        case(1):
            p = &elementDistance.outUCross_Pre;break;
        case(2):
            p = &elementDistance.outUCross_After;break;
        case(3):
            p = &elementDistance.garage;break;
        case(4):
                p = &elementDistance.coneTank;break;
        case(5):
                p = &elementDistance.ramp;break;
        case(6):
                p = &elementDistance.grass;break;
        case(7):
                p = &elementDistance.jolt;break;
        case(8):
                p = &elementDistance.hole;break;
        default:
            break;
    }

    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                    (*p) += 0.01;
                break;

            case KEY_D:
                    (*p) -= 0.01;
                break;

            case KEY_L:
                    (*p) -= 0.1;
                break;

            case KEY_R:
                    (*p) += 0.1;
                break;

            default:
                break;
        }
        tft180_show_float(0, 0,*p,2,2);
    } while (keymsg.key != KEY_B);
}
////////////////////////////
void Menu_Null()
{
    //DELAY_MS(100);
}


void Write_EEPROM(void)
{
    uint16 EEPROM_DATA_NUM = sizeof(EEPROM_DATA) / sizeof(EEPROM_DATA[0]);
    uint32 pageNum = 0;
    uint32 sectorNum = 0;
    if(flash_check(sectorNum, pageNum))                      // 判断是否有数据
        flash_erase_page(sectorNum, pageNum);
    flash_buffer_clear();
    for (uint16 i = 0; i < EEPROM_DATA_NUM; ++i)
    {
        tft180_show_uint_colour(0, 32, RED, WHITE, i,6);
        flash_union_buffer[i].uint32_type=*EEPROM_DATA[i];
    }
    flash_write_page_from_buffer(sectorNum,pageNum);
    flash_buffer_clear();
    tft180_show_string(0, 0, "WRITE IS OK!");
}

void Read_EEPROM(void)
{
    uint16 EEPROM_DATA_NUM = sizeof(EEPROM_DATA) / sizeof(EEPROM_DATA[0]);
    uint32 pageNum = 0;
    uint32 sectorNum = 0;
    flash_buffer_clear();
    tft180_show_string_colour(0, 0, RED, WHITE, "reading...");
    tft180_show_int_colour(0, 16, RED, WHITE, EEPROM_DATA_NUM,6);
    flash_read_page_to_buffer(sectorNum, pageNum);
    for (uint16 i = 0; i < EEPROM_DATA_NUM; ++i)
    {
        *EEPROM_DATA[i]= flash_union_buffer[i].uint32_type;
    }
    flash_buffer_clear();
}

void Menu_GPS_Write_all()
{
    uint32 pageNum = 1;
    uint32 sectorNum = 0;
    if(flash_check(sectorNum, pageNum))                      // 判断是否有数据
        flash_erase_page(sectorNum, pageNum);
    flash_buffer_clear();

    //存第一个科目
    for(uint16 i=0;i<9;i++)
    {
        flash_union_buffer[i*2].float_type=lon_point_one[i];
        flash_union_buffer[i*2+1].float_type=lat_point_one[i];
    }
    flash_union_buffer[9*2].int16_type=GPS_cnt_all;
    flash_union_buffer[9*2+1].int16_type=GPS_cnt_one;

    //存第二个科目
    for(uint16 i=10;i<29;i++)
    {
        flash_union_buffer[i*2].float_type=lon_point_two[i-10];
        flash_union_buffer[i*2+1].float_type=lat_point_two[i-10];
    }
    flash_union_buffer[29*2].int16_type=GPS_cnt_all;
    flash_union_buffer[29*2+1].int16_type=GPS_cnt_two;

    //存第三个科目
    for(uint16 i=30;i<59;i++)
    {
        flash_union_buffer[i*2].float_type=lon_point_three[i-30];
        flash_union_buffer[i*2+1].float_type=lat_point_three[i-30];
    }
    flash_union_buffer[59*2].int16_type=GPS_cnt_all;
    flash_union_buffer[59*2+1].int16_type=GPS_cnt_three;

    flash_write_page_from_buffer(sectorNum,pageNum);
    flash_buffer_clear();
    tft180_show_string_colour(0,16, RED, WHITE, "GPS WRITE is Ok");
}



void Menu_GPS_Read_one(void)
{
    uint32 pageNum = 1;
    uint32 sectorNum = 0;
    flash_buffer_clear();
    tft180_show_string_colour(0, 32, RED, WHITE, "reading_gps");
    tft180_show_int_colour(0, 48, RED, WHITE, 50,6);
    flash_read_page_to_buffer(sectorNum, pageNum);

    GPS_cnt_all=flash_union_buffer[9*2].int16_type;
    GPS_cnt_one=flash_union_buffer[9*2+1].int16_type;

    for(uint16 i=0;i<GPS_cnt_one;i++)
    {
        lon_point_one[i]=flash_union_buffer[i*2].float_type;
        lat_point_one[i]=flash_union_buffer[i*2+1].float_type;

    }

    flash_buffer_clear();
    tft180_show_string_colour(0,80, RED, WHITE, "GPS_cnt_one:");
    tft180_show_uint(80,80,GPS_cnt_one,3);

}
void Menu_GPS_Read_two(void)
{
    uint32 pageNum = 1;
    uint32 sectorNum = 0;
    flash_buffer_clear();
    tft180_show_string_colour(0, 32, RED, WHITE, "reading_gps");
    tft180_show_int_colour(0, 48, RED, WHITE, 50,6);
    flash_read_page_to_buffer(sectorNum, pageNum);

    GPS_cnt_all=flash_union_buffer[29*2].int16_type;
    GPS_cnt_two=flash_union_buffer[29*2+1].int16_type;

    for(uint16 i=0;i<GPS_cnt_two;i++)
    {
        lon_point_two[i]=flash_union_buffer[(i+10)*2].float_type;
        lat_point_two[i]=flash_union_buffer[(i+10)*2+1].float_type;

    }
    flash_buffer_clear();
    tft180_show_string_colour(0,80, RED, WHITE, "GPS_cnt_two:");
    tft180_show_uint(80,80,GPS_cnt_two,3);

}
void Menu_GPS_Read_three(void)
{
    uint32 pageNum = 1;
    uint32 sectorNum = 0;
    flash_buffer_clear();
    tft180_show_string_colour(0, 32, RED, WHITE, "reading_gps");
    tft180_show_int_colour(0, 48, RED, WHITE, 50,6);
    flash_read_page_to_buffer(sectorNum, pageNum);

    GPS_cnt_all=flash_union_buffer[59*2].int16_type;
    GPS_cnt_three=flash_union_buffer[59*2+1].int16_type;

    for(uint16 i=0;i<GPS_cnt_three;i++)
    {
        lon_point_three[i]=flash_union_buffer[(i+30)*2].float_type;
        lat_point_three[i]=flash_union_buffer[(i+30)*2+1].float_type;

    }
    flash_buffer_clear();
    tft180_show_string_colour(0,80, RED, WHITE, "GPS_cnt_three:");
    tft180_show_uint(80,80,GPS_cnt_three,3);
}

MENU_PRMT Path_Prmt;

MENU_TABLE Path_MenuTable[]=
{
    {(uint8 *)"1.Path_lat&lon ", Menu_Path_latlon, NULL},
    {(uint8 *)"2.Path_adjus_2 ", Menu_Path_adjust_2, NULL},
    {(uint8 *)"3.Path_adjust1&3 ", Menu_Path_adjust, NULL},
    {(uint8 *)"4.adjust_menu_path_yaw ", adjust_menu_path_yaw, NULL},
    {(uint8 *)"5.adjust_circle_angle ",adjust_circle_angle, NULL},
    {(uint8 *)"6.Menu_Path_circle ",Menu_Path_circle, NULL},
};

void Menu_Path(void)
{
    tft180_clear();
    tft180_full(WHITE);
    uint8 menuNum;
    menuNum = sizeof(Path_MenuTable) / sizeof(Path_MenuTable[0]); // 菜单项数
    Menu_Process((uint8 *)"-= Adjust Path =-", &Path_Prmt, Path_MenuTable, menuNum);
}

static uint8 cnt_adjust=0;
static float menu_path_yaw = 0.0f;
void adjust_menu_path_yaw(void)
{
    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                menu_path_yaw+=2.0;

                break;

            case KEY_D:
                menu_path_yaw-=2.0;
                break;

            case KEY_L:
                menu_path_yaw+=1.0;
                break;

            case KEY_R:
                menu_path_yaw-=1.0;
                break;
            default:
                break;
        }
        tft180_show_string(0,16*8,"path:");
        tft180_show_float(50,16*8,menu_path_yaw,3,1);
    } while (keymsg.key != KEY_B);
}

//调整转弯半径
void Menu_Path_circle(void)
{

    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                driftSpeed_max+=1.0;

                break;

            case KEY_D:
                driftSpeed_max-=1.0;
                break;

            case KEY_L:
                system_delay_time+=1.0;
                break;

            case KEY_R:
                system_delay_time-=1.0;
                break;
            default:
                break;
        }
        tft180_show_string(0,16*8,"driftSpeed:");
        tft180_show_float(50,16*8,driftSpeed_max,3,1);

        tft180_show_string(0,16*7,"time:");
        tft180_show_float(50,16*7,system_delay_time,3,1);
    } while (keymsg.key != KEY_B);
}

void adjust_circle_angle(void)
{
    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                circle_angle=-179.0f;

                break;

            case KEY_D:
                circle_angle=179.0f;
                break;

            case KEY_L:
                circle_angle+=1.0;
                break;

            case KEY_R:
                circle_angle-=1.0;
                break;
            default:
                break;
        }
        tft180_show_string(0,16*8,"circle_angle:");
        tft180_show_float(70,16*8,circle_angle,3,1);
    } while (keymsg.key != KEY_B);
}

// 全局变量保存调用菜单时的 Yaw 值


void Menu_Path_adjust(void)
{
    uint8 index = 0;
    int16 p_cnt = 0;

    double *p_lat, *p_lon;
    switch(task)
    {
        case 0:
            p_lat = lat_point_one;
            p_lon = lon_point_one;
            p_cnt = GPS_cnt_one;
            break;
        case 1:
            p_lat = lat_point_two;
            p_lon = lon_point_two;
            p_cnt = GPS_cnt_two;
            break;
        case 2:
            p_lat = lat_point_three;
            p_lon = lon_point_three;
            p_cnt = GPS_cnt_three;
            break;
    }
    draw_direction_line(menu_path_yaw);

    draw_gps_path(&path_drawer,
                p_lon,
                p_lat,
                p_cnt);
    if(cnt_adjust==0)
    {
        menu_path_yaw = imuangle.Yaw;

        cnt_adjust++;
    }


    // 自动修正路径为矩形
    if (task == course_one || task == course_three) {

        auto_adjust_path_to_rectangle(p_lat, p_lon, p_cnt, menu_path_yaw );
        draw_direction_line(menu_path_yaw);
        draw_gps_path(&path_drawer,
                        p_lon,
                        p_lat,
                        p_cnt);

    }
    Select_Point(&path_drawer, p_lon[index], p_lat[index]);
    tft180_show_float(0,16*6,menu_path_yaw,3,2);

}


void Menu_Path_latlon(void)
{
    uint8 index = 0;
    int16 p_cnt = 0;
    double *p_lat, *p_lon;
    double anglediff;
    static float length_x = 0;
    static double length_ck = 0;
    switch(task)
    {
        case 0:
            p_lat = lat_point_one;
            p_lon = lon_point_one;
            p_cnt = GPS_cnt_one;
            break;
        case 1:
            p_lat = lat_point_two;
            p_lon = lon_point_two;
            p_cnt = GPS_cnt_two;
            break;
        case 2:
            p_lat = lat_point_three;
            p_lon = lon_point_three;
            p_cnt = GPS_cnt_three;
            break;
    }

//    if(cnt_adjust==0)
//    {
        menu_path_yaw = imuangle.Yaw;

//        cnt_adjust++;
//    }

    draw_gps_path(&path_drawer,
                p_lon,
                p_lat,
                p_cnt);


    draw_direction_line(imuangle.Yaw);


    Select_Point(&path_drawer, p_lon[index], p_lat[index]);
    tft180_show_float(0,16*6,imuangle.Yaw,3,2);
    static int done = 0;
    if(!done)
    {
        for(int i = 0; i < p_cnt / 2; i++)
        {
            length_x+=get_two_points_distance(p_lat[i], p_lon[i], p_lat[p_cnt-1-i], p_lon[p_cnt-1-i]);
        }
        length_x /= (p_cnt/2);
        for(int i = 1; i < (p_cnt -4) / 2; i++)
        {
            length_ck+=get_two_points_distance(p_lat[i], p_lon[i], p_lat[p_cnt-2-i], p_lon[p_cnt-2-i]);
            length_ck+=get_two_points_distance(p_lat[p_cnt-1-i], p_lon[p_cnt-1-i], p_lat[i+1], p_lon[i+1]);
        }
        length_ck/= 2*((p_cnt -4) / 2 - 1);
        done++;
    }

    do
    {
        KeySan();
        if(GET_SWITCH4() == SWITCH_OFF)//手调模式
        {
            tft180_show_string(100,0,"hand");
            if(GET_SWITCH2() == SWITCH_OFF)
            {
                switch (keymsg.key)
                {
                   case KEY_U:
                       index = (index + 1) % p_cnt;
                       break;

                   case KEY_D:
                       index = (index - 1 + p_cnt) % p_cnt;
                       break;

                   case KEY_L:
                       p_lat[index] += 0.000001;
                       break;

                   case KEY_R:
                       p_lat[index] -= 0.000001;
                       break;
                   default:
                       break;
                }
            }
            else
            {
               switch (keymsg.key)
               {
                   case KEY_U:
                       index = (index + 1) % p_cnt;

                       break;

                   case KEY_D:
                       index = (index - 1 + p_cnt) % p_cnt;
                       break;

                   case KEY_L:
                       p_lon[index] += 0.000001;
                       break;

                   case KEY_R:
                       p_lon[index] -= 0.000001;
                       break;
                   default:
                       break;
               }
           }
           draw_gps_path(&path_drawer,
                           p_lon,
                           p_lat,
                           p_cnt);
           Select_Point(&path_drawer, p_lon[index], p_lat[index]);

           if(index > 0 && index < p_cnt-1)
           {
               anglediff = get_two_points_azimuth(p_lat[index - 1], p_lon[index - 1], p_lat[index], p_lon[index]);
               anglediff = anglediff > 180 ? anglediff-360 : anglediff;
               tft180_show_float_colour(0, 16*9, RGB565_PURPLE, RGB565_WHITE, get_two_points_distance(p_lat[index], p_lon[index], p_lat[index - 1], p_lon[index - 1]), 3, 3);
               tft180_show_float_colour(70, 16*9, RGB565_PURPLE, RGB565_GRAY, anglediff, 3, 1);
           }
        }
        else//自动调参
        {
            tft180_show_string(100,0,"auto");

            switch (keymsg.key)
            {
                case KEY_U:
                    length_ck += 0.05;
                    break;

                case KEY_D:
                    length_ck -= 0.05;
                    break;

                case KEY_L:
                    length_x += 0.05;
                    break;

                case KEY_R:
                    length_x -= 0.05;
                    break;
                default:
                    break;
            }

            auto_adjust_Task2(p_lat, p_lon, p_cnt,menu_path_yaw, length_ck, length_x);
            draw_gps_path(&path_drawer,
                        p_lon,
                        p_lat,
                        p_cnt);
            draw_direction_line(imuangle.Yaw);
            tft180_show_float(0,16*4,length_ck,1,2);
            tft180_show_float(0,16*5,length_x,1,2);
        }


    } while (keymsg.key != KEY_B);
}

void Menu_Path_adjust_2(void)
{
    uint8 index = 0;
    int16 p_cnt = 0;
    double *p_lat, *p_lon;
    switch(task)
    {
        case 0:
            p_lat = lat_point_one;
            p_lon = lon_point_one;
            p_cnt = GPS_cnt_one;
            break;
        case 1:
            p_lat = lat_point_two;
            p_lon = lon_point_two;
            p_cnt = GPS_cnt_two;
            break;
        case 2:
            p_lat = lat_point_three;
            p_lon = lon_point_three;
            p_cnt = GPS_cnt_three;
            break;
    }
    draw_gps_path(&path_drawer,
                p_lon,
                p_lat,
                p_cnt);

    Select_Point(&path_drawer, p_lon[index], p_lat[index]);
///////////////////////
    tft180_show_float(0,16*6,imuangle.Yaw,3,2);

    if(cnt_adjust==0)
    {
        menu_path_yaw = imuangle.Yaw;

        cnt_adjust++;
    }
///////////////////////
    if (task == course_two )
    {

        auto_adjust_path_to_rectangle(p_lat, p_lon, p_cnt, menu_path_yaw );
        draw_direction_line(menu_path_yaw);
        draw_gps_path(&path_drawer,
                        p_lon,
                        p_lat,
                        p_cnt);

    }
    else
    {
        tft180_clear();
        tft180_show_string(0,0,"wrong choose");
    }
    Select_Point(&path_drawer, p_lon[index], p_lat[index]);
    tft180_show_float(0,16*6,menu_path_yaw,3,2);
    do
    {
        KeySan();

        switch (keymsg.key)
        {
            case KEY_U:
                index = (index + 1) % p_cnt;

                break;

            case KEY_D:
                index = (index - 1 + p_cnt) % p_cnt;
                break;

            case KEY_L:
                p_lon[index] += 0.000001;
                break;

            case KEY_R:
                p_lon[index] -= 0.000001;
                break;
            default:
                break;
        }
        draw_gps_path(&path_drawer,
                        p_lon,
                        p_lat,
                        p_cnt);
        Select_Point(&path_drawer, p_lon[index], p_lat[index]);
    } while (keymsg.key != KEY_B);
}


