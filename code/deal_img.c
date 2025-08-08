/*
 * deal_img.c
 *
 *  Created on: 2022年7月27日
 *      Author: Samurai
 */

#include "deal_img.h"
//灰度图,二值化图
uint8 imgGray[MT9V03X_H][MT9V03X_W];
uint8 imgBinary[MT9V03X_H][MT9V03X_W];
//压缩图
uint8 allmap[YM][XM];


//大津法阈值
uint8 OSTU_THRESHOLD;
//大津法阈值限幅
uint8 OSTU_MIN = 0;
uint8 OSTU_MAX = 255;

//边界线相关定义
uint8_t Left_Line[MT9V03X_H]; // eg. Left_Line[5] = 72 第五行左边的边界列数为72
uint8_t Right_Line[MT9V03X_H];
uint8_t White_Column[MT9V03X_W];   // 用于存储每一列的白点数量
uint8_t Left_Line_Lost[MT9V03X_H]; // 左丢线数组，丢线置1，不丢线置0
uint8_t Right_Line_Lost[MT9V03X_H];
uint8_t Left_Line_Lost_Count;
uint8_t Right_Line_Lost_Count;
uint8_t Both_Lost_Times;

uint8_t Left_Boundry_Start;  // 第一个非丢线点,常规边界起始点
uint8_t Right_Boundry_Start; // 第一个非丢线点,常规边界起始点
uint8_t Search_Stop_Line;

void binaryAlgorithm()
{
    OSTU_THRESHOLD = getOstuThreshold(imgGray[0],CAMERA_W,0,YM,(uint8)OSTU_MAX,(uint8)OSTU_MIN);
    imgBinarize(imgGray[0], imgBinary[0],OSTU_THRESHOLD);
    horizonCompress(allmap[0], imgBinary[0]);
    uint8 tmp;
    for(uint8 j = 0;j < YM/2;j++)
    {
        for(uint8 i=0;i<XM;i++)
        {
            tmp = allmap[j][i];
            allmap[j][i] = allmap[YY-j][i];
            allmap[YY-j][i] = tmp;
        }
    }
}
//pixel:像素
//col:图像的宽度
//startRows，endRows：图像的起始和终止索引行
//GrayScale_Max，GrayScale_Min：阈值上下限
uint8 getOstuThreshold(uint8 *image, uint32 col, uint32 startRows,uint32 endRows,uint8 GrayScale_Max,uint8 GrayScale_Min)
{
#define GrayScale 256
    uint32 width = col;
    uint32 pixelCount[GrayScale];
    float pixelPro[GrayScale];
    uint32 i, j, pixelSum = width * (endRows-startRows);
    uint8 threshold = 0;
    uint8* data = image;  //指向像素数据的指针
    for (i = 0; i < GrayScale; i++)
    {
        pixelCount[i] = 0;
        pixelPro[i] = 0;
    }

    uint32 gray_sum=0;
    //统计灰度级中每个像素在整幅图像中的个数   //即获得直方图隔行获得
    for (i = startRows; i < endRows; i+=1)
        for (j = 0; j < width; j+=1)
        {
            pixelCount[(uint32)data[i * width + j]]++;   //将当前的点的像素值作为计数数组的下标
            gray_sum+=(uint32)data[i * width + j];       //灰度值总和
        }

    //计算每个像素值的点在整幅图像中的比例
    for (i = 0; i < GrayScale; i++)
        pixelPro[i] = (float)pixelCount[i] / pixelSum;

//    遍历灰度级[0,255]
    //    w0:背景像素比例（当前阈值以下像素的累计概率
    //    w1:前景像素比例（1-w0）
    //    u0tmp：背景像素的灰度加权和（未归一化）。
    //    u1tmp：前景像素的灰度加权和（未归一化）。
    //    u0：背景平均灰度（u0 = u0tmp / w0）。
    //    u1：前景平均灰度（u1 = u1tmp / w1）。
    //    u：全局平均灰度（u = u0tmp + u1tmp）。
    //    deltaTmp：当前阈值对应的类间方差。
    //    deltaMax：最大类间方差（用于确定最佳阈值）。
    float w0, w1, u0tmp, u1tmp, u0, u1, u, deltaTmp, deltaMax = 0;

    w0 = u0tmp = u0 = u1 = u = deltaTmp = 0;
    for (j = GrayScale_Min; j < GrayScale_Max; j++)
    {
        w0 += pixelPro[j];         //背景部分每个灰度值的像素点所占比例之和   即背景部分的比例
        u0tmp += j * pixelPro[j];  //背景部分 每个灰度值的点的比例 *灰度值
        w1=1-w0;
        u1tmp=gray_sum/pixelSum-u0tmp;
        u0 = u0tmp / w0;              //背景平均灰度
        u1 = u1tmp / w1;              //前景平均灰度
        u = u0tmp + u1tmp;            //全局平均灰度
        deltaTmp = w0 * (u0 - u) * (u0-u) + w1 * (u1-u)*(u1-u);    //块一丢丢
        if (deltaTmp > deltaMax)
        {

            deltaMax = deltaTmp;
            threshold = (uint8)j;

        }
        if (deltaTmp < deltaMax)
            break;
    }
    if (threshold<OSTU_MIN) threshold=OSTU_MIN;
    if (threshold>OSTU_MAX) threshold=OSTU_MAX;

    return threshold;
}
/*************************************************
Function: myNewOstuThreshold(uint8 *image, uint32 col,
            uint32 startRows,uint32 endRows,
            uint8 GrayScale_Max,uint8 GrayScale_Min)
Description: BOOM5的大津法阈值获取
Input: 图像数组指针，图像宽度，起始行，终点行，阈值计算的始末
Output: null
Return: null
Others: 用于BOOM5的二值化算法，感觉GrayScale_Max和GrayScale_Min没啥必要
Author: BOOM5 HLZ
 *************************************************/
uint8 myNewOstuThreshold(uint8 *image, uint32 col, uint32 startRows,uint32 endRows,uint8 GrayScale_Max,uint8 GrayScale_Min)
{
#define GrayScale 256
    uint32 width = col;
    uint32 pixelCount[GrayScale];
    float pixelPro[GrayScale];
    uint32 i, j, pixelSum = width * (endRows-startRows);
    uint8 threshold = 0;
    uint8* data = image;  //指向像素数据的指针
    for (i = 0; i < GrayScale; i++)
    {
        pixelCount[i] = 0;
        pixelPro[i] = 0;
    }

    uint32 gray_sum=0;
    //统计灰度级中每个像素在整幅图像中的个数   //即获得直方图隔行获得
    for (i = startRows; i < endRows; i+=1)
        for (j = 0; j < width; j+=1)
        {
            pixelCount[(uint32)data[i * width + j]]++;   //将当前的点的像素值作为计数数组的下标
            gray_sum+=(uint32)data[i * width + j];       //灰度值总和
        }

    //计算每个像素值的点在整幅图像中的比例

    for (i = 0; i < GrayScale; i++)
        pixelPro[i] = (float)pixelCount[i] / pixelSum;

    //遍历灰度级[0,255]
    float w0, w1, u0tmp, u1tmp, u0, u1, u, deltaTmp, deltaMax = 0;

    w0 = u0tmp = u0 = u1 = u = deltaTmp = 0;
    for (j = GrayScale_Min; j < GrayScale_Max; j++)
    {
        w0 += pixelPro[j];         //背景部分每个灰度值的像素点所占比例之和   即背景部分的比例
        u0tmp += j * pixelPro[j];  //背景部分 每个灰度值的点的比例 *灰度值
        w1=1-w0;
        u1tmp=gray_sum/pixelSum-u0tmp;
        u0 = u0tmp / w0;              //背景平均灰度
        u1 = u1tmp / w1;              //前景平均灰度
        u = u0tmp + u1tmp;            //全局平均灰度
        deltaTmp = w0 * (u0 - u) * (u0-u) + w1 * (u1-u)*(u1-u);    //块一丢丢
        if (deltaTmp > deltaMax)
        {
            deltaMax = deltaTmp;
            threshold = (uint8)j;
        }
        if (deltaTmp < deltaMax)    break;
    }
    if (threshold<OSTU_MIN) threshold=OSTU_MIN;
    if (threshold>OSTU_MAX) threshold=OSTU_MAX;
    return threshold;
}
#define MAX_COLS CAMERA_W    /*图像水平分辨率*/
#define MAX_ROWS CAMERA_H    /*图像竖直分辨率*/


void imgBinarize(unsigned char* org_in, unsigned char* ostu_out,unsigned char th_ostu)
{
    unsigned int i, col;
    unsigned int start_pixel, end_pixel;
    col = 0;
    start_pixel = 0;
    end_pixel =MAX_ROWS * MAX_COLS;

    unsigned int dealMax=end_pixel;
    for (i = start_pixel; i < dealMax; i++)
    {
        col ++;
        if(org_in[i] >= th_ostu) /*等号是否需要根据小车情况进行处理，区别不大*/
            ostu_out[i-start_pixel] = PIXEL_WHITE;    /*置白*/
        else
            ostu_out[i-start_pixel] = PIXEL_BLACK;      /*置黑*/
    }
}
#undef MAX_COLS
#undef MAX_ROWS
//BOOM9图像压缩
void horizonCompress(uint8 tempimgbuff[], uint8 img[])
{
    int dealMax = CAMERA_H*CAMERA_W/HORIZON_TIMES;
    for(int i = 0;i < dealMax;i++)
    {
        uint8 blackNumCnt=0;
        for(int index=0;index<HORIZON_TIMES;index++)
            if( (*(img+i*HORIZON_TIMES+index))<255 )
                blackNumCnt++;
        if(blackNumCnt >=2) tempimgbuff[i]=PIXEL_BLACK;         //2个黑点置黑色
        else tempimgbuff[i]=PIXEL_WHITE;
    }
}

/**
 * @brief    将图像压缩成另外一个大小(一般是变小),压缩的是二值化图
 * @param    none
 * @retval   none
 * @note     建议压缩的大小为图像原长宽的倍数大小，浮点不好处理
 * @note     要压缩的话修改宏定义HORIZON_TIMES
 * @note     两个黑点及以上为黑色，否则为白色
 */
void compressImage(void)
{

    int i, j,k,l;
    for (i = 0; i < YM; i++)
    {
        int8 index=0;
        for (j = 0; j < XM; j++)
        {
            for(k=0;k<HORIZON_TIMES;k++)
            {
                for(l=0;l<HORIZON_TIMES;l++)
                {
                    if(imgBinary[i*HORIZON_TIMES+k][j*HORIZON_TIMES+l]<255)
                        index++;
                }
            }
            if(index>=8)
                allmap[i][j]=PIXEL_BLACK;
            else
                allmap[i][j]=PIXEL_WHITE;

            index=0;
        }
    }
}

/**
 * @brief    将灰度图用固定阈值转化成二值化黑白图
 * @param    value ----对应的二值化阈值
 * @retval   none
 * @note     最后的结果已经保存到imgBinary里面
 */
void setImageTwoValue(uint8_t value)
{
    uint8_t temp_valude;                    // 暂存灰度值
    for (uint8_t i = 0; i < MT9V03X_H; i++) // 高
    {
        for (uint8_t j = 0; j < MT9V03X_W; j++) // 宽
        {
            temp_valude = mt9v03x_image[i][j];
            if (temp_valude < value)
            {
                imgBinary[i][j] = PIXEL_BLACK; // 黑
            }
            else
            {
                imgBinary[i][j] = PIXEL_WHITE; // 白
            }
        }
    }
}

//-------------------------------图像边界提取的相关代码-----------------------------------
/**
 * @brief    双最长白线列巡线
 * @param    none
 * @retval   none
 * Sample    longestWhiteColumnSearchLines(); 最后得到Line_Info的边界信息
 * @note     startColumn和endColumn是用来约束白线出现的范围的,避免一些极端情况
 **/
void longestWhiteColumnSearchLines()
{
    // Pre:相关变量
    int Start_Column = 20; // 最长白列的搜索区间
    int End_Column = MT9V03X_W - 20;
    // clear之前的数据
    Left_Boundry_Start = 0;
    Right_Boundry_Start = 0;
    Left_Line_Lost_Count = 0;
    Right_Line_Lost_Count = 0;
    Both_Lost_Times = 0;
    memset(Left_Line, 0, MT9V03X_H);
    memset(Right_Line, 0, MT9V03X_H);
    memset(Left_Line_Lost, 0, MT9V03X_H);
    memset(Left_Line_Lost, 0, MT9V03X_H);
    memset(White_Column, 0, MT9V03X_W);

    uint8_t Longest_White_Column_Left[2] = {0};  // [0]表示最长长度,[1]表示在第几列
    uint8_t Longest_White_Column_Right[2] = {0}; // [0]表示最长长度,[1]表示在第几列

    //统计每列从下到上到第一个黑点前有几个白点
    // 一:从左往右，从下往上寻找白点计数，遇到黑点就停止
    for (int j = Start_Column; j <= End_Column; j++)
    {
        for (int i = MT9V03X_H - 1; i >= 0; i--)
        {
            if (imgBinary[i][j] == PIXEL_BLACK)
                break;
            else
                White_Column[j]++;
        }
    }



    // 二、随后，从左到右寻找白点数量最多的一列；同样的，从右到左也寻找白点数最多的一列
    for (int j = Start_Column; j <= End_Column; j++)
    {
        if (White_Column[j] > Longest_White_Column_Left[0])
        {
            Longest_White_Column_Left[0] = White_Column[j];
            Longest_White_Column_Left[1] = j;
        }
    }
    for (int j = End_Column; j >= Start_Column; j--)
    {
        if (White_Column[j] > Longest_White_Column_Right[0])
        {
            Longest_White_Column_Right[0] = White_Column[j];
            Longest_White_Column_Right[1] = j;
        }
    }
    //这个还没看懂是做什么的
    Search_Stop_Line = Longest_White_Column_Left[0];
    /*三、从左最长白列向左找，找到"黑黑白"，即白点为左边界；
          从右最长白列向右找，找到“白黑黑”，即白点为右边界*/
    for (uint8_t i = MT9V03X_H - 1; i > MT9V03X_H - Search_Stop_Line; i--)
    { // 左边找线
        for (uint8_t j = Longest_White_Column_Left[1]; j >= 0 + 2; j--)
        {
            if (imgBinary[i][j] == PIXEL_WHITE &&
                    imgBinary[i][j - 1] == PIXEL_BLACK &&
                    imgBinary[i][j - 2] == PIXEL_BLACK)
            {
                Left_Line[i] = j;
                Left_Line_Lost[i] = 0;
                break;
            }
            else if (j == 2)
            { // 左边丢线
                Left_Line[i] = j;
                Left_Line_Lost[i] = 1;
                Left_Line_Lost_Count++;
                break;
            }
        }
        // 右边找线
        for (int j = Longest_White_Column_Right[1]; j <= MT9V03X_W - 1 - 2; j++)
        {
            if (imgBinary[i][j] == PIXEL_WHITE &&
                    imgBinary[i][j + 1] == PIXEL_BLACK &&
                    imgBinary[i][j + 2] == PIXEL_BLACK)
            {
                Right_Line[i] = j;
                Right_Line_Lost[i] = 0;
                break;
            }
            else if (j == MT9V03X_W - 1 - 2)
            {
                Right_Line[i] = j;
                Right_Line_Lost[i] = 1;
                Right_Line_Lost_Count++;
                break;
            }
        }
    }
    for (int i = MT9V03X_H - 1; i >= MT9V03X_H - Search_Stop_Line; i--)
    {
        if (Left_Line_Lost[i] != 1 && Left_Boundry_Start == 0)
        {
            Left_Boundry_Start = i;
        }
        if (Right_Line_Lost[i] != 1 && Right_Boundry_Start == 0)
        {
            Right_Boundry_Start = i;
        }
        if (Left_Line_Lost[i] == 1 && Right_Line_Lost[i] == 1)
        {
            Both_Lost_Times++;
        }
    }
//    // tft180专用debug语句
//    for(int i = MT9V03X_H - 1; i >= MT9V03X_H - Search_Stop_Line; i --) {
//        tft180_draw_point (i/2, Left_Line[i]/2, RGB565_RED);
//        tft180_draw_point (i/2, Right_Line[i]/2, RGB565_BLUE);
//    }

}

void showside(){
    for(int i=MT9V03X_H-1;i>=0;i--){
        tft180_draw_point((Left_Line[i]/2),(i/2),RGB565_RED);
        tft180_draw_point((Right_Line[i]/2),(i/2),RGB565_RED);
        tft180_draw_point((Left_Line[i]+Right_Line[i])/4,i/2,RGB565_RED);
    }
//    tft180_clear();
}

//-------------------------------转角控制的相关代码-----------------------------------
float Island_P = 1.46;
float Island_D = 4.5; // 3.7

float P_L = 1.5;
float I_L = 0.5; // 1.6
float P_R = 1.5;
float I_R = 0; // 1.6

static float cameraError;

// 加权控制
const uint8 Weight[MT9V03X_H] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,        // 图像最远端00 ——09 行权重
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,        // 图像最远端10 ——19 行权重
    1, 1, 1, 1, 1, 1, 1, 3, 4, 5,        // 图像最远端20 ——29 行权重
    6, 7, 9, 11, 13, 15, 17, 19, 20, 20, // 图像最远端30 ——39 行权重
    19, 17, 15, 13, 11, 9, 7, 5, 3, 1,   // 图像最远端40 ——49 行权重
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,        // 图像最远端60 ——69 行权重
};
/**
 * @brief   从摄像头得到提供给舵机的中线误差
 * @param    none
 * @retval   none
 * @note     使用pd
 */
float cameraErrorSum(void)
{
    int i;
    float err = 0;
    float weight_count = 0;
    // 常规误差
    for (i = MT9V03X_H - 1; i >= MT9V03X_H - Search_Stop_Line - 1; i--) // 常规误差计算
    {
        err += (MT9V03X_W / 2 - ((Left_Line[i] + Right_Line[i]) >> 1)) * Weight[i]; // 右移1位，等效除2
        weight_count += Weight[i];
    }
    err = err / weight_count;
    cameraError = err;
    return cameraError;
}

/**
 * @brief    通过摄像头pd得到提供给舵机的pwm值
 * @param    cameraErrorSum得到的摄像头误差
 * @return   舵机打角值
 * @note     舵机使用的是位置式pd控制，先用纯pd控制，之后再加新东西。还有我们默认的expectedError应该是0
 * @note     位置pd公式: u(k) = Kp * err[k] + Kd * (err[k]-err[k-1])
 */
int PD_Camera(float error)
{
    volatile static float Current_Error=0, Prev_Error=0;

    volatile float Servo_P = 1.67;
    volatile float Servo_D = 8.25; // 1.632  0.75     8.25

    float ek, ek1; // e(k), e(k-1)

    float u;
    Current_Error = error - 0; // 这里的0是我们想要的expectError，可能以后要改
    ek = Current_Error;
    ek1 = Current_Error - Prev_Error;

    u = Servo_P * ek + Servo_D * ek1;
    // 更新误差
    Prev_Error = Current_Error;
    // 限幅处理
    //    if (u >= Left_Max)
    //        u = Left_Max;
    //    if (u <= Right_Max)
    //        u = Right_Max;
    return (int)u;
}


void camera_control()
{

    int8 threshold;
    threshold = myNewOstuThreshold(mt9v03x_image[0], CAMERA_W,0,YM, (uint8)OSTU_MAX, (uint8)OSTU_MIN);               //获取二值化阈值
    setImageTwoValue(threshold);
    longestWhiteColumnSearchLines();

    int camera_angle;
    float camera_error;
    camera_error=cameraErrorSum();
    camera_angle=PD_Camera(camera_error);
    servo_setduty(camera_angle);



}




