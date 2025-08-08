/*
 * deal_img.h
 *
 *  Created on: 2022年7月27日
 *      Author: Samurai
 */

#ifndef CODE_DEAL_IMG_H_
#define CODE_DEAL_IMG_H_

#include "zf_common_headfile.h"
#define CAMERA_H MT9V03X_H
#define CAMERA_W MT9V03X_W

#define XM 40
#define YM 47
//最大列，行索引
#define XX 39
#define YY 46

//横向压缩比例
#define HORIZON_TIMES 4
//黑和白的像素值，避免大伙分不清这里宏定义一下
#define PIXEL_WHITE 255
#define PIXEL_BLACK 0
#define goLeft 1
#define goRight 2

void binaryAlgorithm(void);
uint8 getOstuThreshold(uint8 *image, uint32 col, uint32 startRows,uint32 endRows,uint8 GrayScale_Max,uint8 GrayScale_Min);
uint8 myNewOstuThreshold(uint8 *image, uint32 col, uint32 startRows,uint32 endRows,uint8 GrayScale_Max,uint8 GrayScale_Min);
void imgBinarize(unsigned char* org_in, unsigned char* ostu_out,unsigned char th_ostu);
void horizonCompress(uint8 tempimgbuff[], uint8 img[]);
void setImageTwoValue(uint8_t value);
void compressImage(void);

/////边界线
void longestWhiteColumnSearchLines();
void showside(void);

/////转角控制
float cameraErrorSum(void);
int PD_Camera(float error);
void camera_control(void);

extern uint8 imgGray[MT9V03X_H][MT9V03X_W];
extern uint8 imgBinary[MT9V03X_H][MT9V03X_W];
extern uint8 allmap[YM][XM];

extern uint8 OSTU_MIN;
extern uint8 OSTU_MAX;

//边界线相关信息
extern uint8_t Left_Line[MT9V03X_H]; // eg. Left_Line[5] = 72 第五行左边的边界列数为72
extern uint8_t Right_Line[MT9V03X_H];
extern uint8_t Left_Line_Lost[MT9V03X_H]; // 左丢线数组，丢线置1，不丢线置0
extern uint8_t Right_Line_Lost[MT9V03X_H];
extern uint8_t Left_Line_Lost_Count;
extern uint8_t Right_Line_Lost_Count;
extern uint8_t Both_Lost_Times;

extern uint8_t Left_Boundry_Start;  // 第一个非丢线点,常规边界起始点
extern uint8_t Right_Boundry_Start; // 第一个非丢线点,常规边界起始点
extern uint8_t Search_Stop_Line;

#endif /* CODE_DEAL_IMG_H_ */
