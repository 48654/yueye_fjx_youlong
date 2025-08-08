/*
 * lcd_menu.h
 *
 *  Created on: 2023年3月10日
 *      Author: 98758
 */

#ifndef CODE_LCD_MENU_C_
#define CODE_LCD_MENU_C_

#include "zf_common_headfile.h"


/******************************* 菜单结构体定义 *******************************/
typedef struct{

    uint8 ExitMark;     // 退出菜单(0-不退出，1-退出)

    uint8 Cursor;       // 光标值(当前光标位置)

    uint8 PageNo;       // 菜单页(显示开始项)

    uint8 Index;        // 菜单索引(当前选择的菜单项)

    uint8 DispNum;      // 显示项数(每页可以现在菜单项)

    uint8 MaxPage;      // 最大页数(最大有多少种显示页)

}MENU_PRMT;      // 菜单参数

typedef struct{

    uint8 *MenuName;      // 菜单项目名称

    void(*ItemHook)(void);  // 要运行的菜单函数

    uint16 *DebugParam;     // 要调试的参数

}MENU_TABLE;     // 菜单执行

typedef struct{

    uint8 x;
    uint8 y;

}Site_t;

//函数
void MainMenu_Set(void);
void Menu_Process(uint8 *menuName, MENU_PRMT *prmt, MENU_TABLE *table, uint8 num);
void Menu_PrmtInit(MENU_PRMT *prmt, uint8 num, uint8 page);
void Menu_Display(MENU_TABLE *menuTable, uint8 pageNo, uint8 dispNum, uint8 cursor);
KEY_e KeySan(void);
uint8 Menu_Move(MENU_PRMT *prmt, KEY_e key);
void adjustParam(Site_t site, uint16 *param, uint8 max_param_bit, uint16 Color, uint16 bkColor);
void adjustDisParam();
void Menu_Null(void);

void Write_EEPROM(void);
void Read_EEPROM(void);

//void Menu_Servo(void);
//void Menu_Servo_Kp1(void);
//void Menu_Servo_Kd1(void);
//void Menu_Servo_Kp2(void);
//void Menu_Servo_Kd2(void);
//void Menu_Servo_PWMmid(void);

void Menu_Motor();
void Menu_visualScope();
void Menu_CHANGE_AIMSPEED(void);
void Menu_motorParam();

void Menu_SpeedPara();


void Menu_DistancePara();

extern float outCross_distance;
extern uint8 cnt_distance_change;
void Menu_DistancePara_Three();
void Distance_change_adjust(void);
void Distance_change_adjust_dis(void);

void Menu_GPS(void);
void switch_task();
void Menu_GPS_Read();
void Menu_flash_Write();
void Menu_flash_read();
void test_draw_path(void);
void GPS_Set_Startpoint(void);//设置起始点

void Menu_GPS_Write_all();

void Menu_GPS_Read_one(void);
void Menu_GPS_Read_two(void);
void Menu_GPS_Read_three(void);
//void Menu_GPS_Point_Show();

void Menu_Path(void); //校准路线
void adjust_circle_angle(void);
void Menu_Path_latlon(void);
void Menu_Path_adjust_2(void);
void Menu_Path_adjust(void);
void adjust_menu_path_yaw(void);
void Menu_Path_circle(void);

void Menu_Servotest(void);
void Menu_Servo(void);
void Menu_Turn_Angle(void);
void Menu_Turn_imuAngle(void);

extern volatile int16 task; //判断科目
extern volatile int16 judge_GPS_finish;

extern int16 GPS_cnt_all;
extern volatile int16 GPS_cnt_one;
extern double lon_point_one[50];
extern double lat_point_one[50];


extern volatile int16 GPS_cnt_two;
extern double lon_point_two[50];
extern double lat_point_two[50];
//extern GPS_FLAGS judge_GPS_Point_two[15];


extern volatile int16 GPS_cnt_three;
extern double lon_point_three[50];
extern double lat_point_three[50];
//extern GPS_FLAGS judge_GPS_Point_three[15];


extern uint32 aimSpeed_visualScope;
extern uint32 visualScope_enable;
extern volatile uint8 ExitMenu_flag;

extern double lon_point_start;//起始点经纬度
extern double lat_point_start;


//extern static uint8_t direction_line_drawn;
#endif /* CODE_LCD_MENU_C_ */

