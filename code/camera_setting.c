/*
 * camera_setting.c
 *
 *  Created on: 2022年7月25日
 *      Author: Samurai
 */

#include "camera_setting.h"
extern int16 mt9v03x_set_confing_buffer[MT9V03X_CONFIG_FINISH][2];
CAMERA_DEBUG_VAR cameraDebugVar;

void cameraDebugVarInit()
{
    cameraDebugVar.AUTO_EXP=48;
    cameraDebugVar.EXP_TIME=120;
    cameraDebugVar.FPS=120;
    cameraDebugVar.GAIN=20;
    cameraDebugVar.LR_OFFSET=0;
    cameraDebugVar.UD_OFFSET=0;
}


void cameraVarInitFromEeprom()
{
    //自动曝光设置      范围1-63 0为关闭 如果自动曝光开启  EXP_TIME命令设置的数据将会变为最大曝光时间，也就是自动曝光时间的上限
    //一般情况是不需要开启这个功能，因为比赛场地光线一般都比较均匀，如果遇到光线非常不均匀的情况可以尝试设置该值，增加图像稳定性
    mt9v03x_set_confing_buffer[0][1]=(int16)cameraDebugVar.AUTO_EXP;

    //曝光时间   摄像头收到后会自动计算出最大曝光时间，如果设置过大则设置为计算出来的最大曝光值
    mt9v03x_set_confing_buffer[1][1]=(int16)cameraDebugVar.EXP_TIME;

    //图像帧率          摄像头收到后会自动计算出最大FPS，如果过大则设置为计算出来的最大FPS
    mt9v03x_set_confing_buffer[2][1]=(int16)cameraDebugVar.FPS;

    //图像左右偏移量    正值 右偏移   负值 左偏移  列为188 376 752时无法设置偏移
    mt9v03x_set_confing_buffer[5][1]=(int16)cameraDebugVar.LR_OFFSET;

    //图像上下偏移量    正值 上偏移   负值 下偏移  行为120 240 480时无法设置偏移
    mt9v03x_set_confing_buffer[6][1]=(int16)cameraDebugVar.UD_OFFSET;

    //图像增益          范围16-64     增益可以在曝光时间固定的情况下改变图像亮暗程度
    mt9v03x_set_confing_buffer[7][1]=(int16)cameraDebugVar.GAIN;
}


void image_show_gray(void)
{
    tft180_full(WHITE);
    while(gpio_get_level(P20_6)){
        tft180_show_gray_image(40, 0, mt9v03x_image[0], MT9V03X_W,MT9V03X_H, 80, SCC8660_H,0);
    }
    tft180_full(WHITE);
    system_delay_ms(200);
}

void image_show_binary(void)
{

    int8 threshold;
    threshold = myNewOstuThreshold(mt9v03x_image[0], CAMERA_W,0,YM, (uint8)OSTU_MAX, (uint8)OSTU_MIN);               //获取二值化阈值

    tft180_clear();

    while(gpio_get_level(P20_6))
    {
        setImageTwoValue(threshold);
        tft180_show_gray_image(40, 0, imgBinary[0], MT9V03X_W,MT9V03X_H, 80, SCC8660_H, 0);//修改最后一个参数为二值化阈值，显示二值图
//        tft180_show_int(0, 0, threshold, 3);
    }
    tft180_full(WHITE);
    system_delay_ms(200);
}

void image_show_allmap()
{

    int8 threshold;
    threshold = myNewOstuThreshold(mt9v03x_image[0], CAMERA_W,0,YM, (uint8)OSTU_MAX, (uint8)OSTU_MIN);               //获取二值化阈值

    tft180_clear();
    threshold+=50;
    while(gpio_get_level(P20_6))
    {
        setImageTwoValue(threshold);
        compressImage();
        tft180_show_gray_image(40, 0,allmap[0], XM,YM,XM,YM, 0);//修改最后一个参数为二值化阈值，显示二值图
//        tft180_show_int(0, 0, threshold, 3);
    }
    tft180_full(WHITE);
    system_delay_ms(200);
}

void image_show_draw_line()
{

    int8 threshold;
    threshold = myNewOstuThreshold(mt9v03x_image[0], CAMERA_W,0,YM, (uint8)OSTU_MAX, (uint8)OSTU_MIN);               //获取二值化阈值

    tft180_clear();

    while(gpio_get_level(P20_6))
    {
        setImageTwoValue(threshold);
        longestWhiteColumnSearchLines();
        tft180_show_gray_image(0, 0, imgBinary[0], MT9V03X_W,MT9V03X_H, 94, 60,0);//修改最后一个参数为二值化阈值，显示二值图
        showside();
//        BEEP_on();
//        system_delay_ms(100);
//        BEEP_on();


    }
    tft180_full(WHITE);
    system_delay_ms(200);
}
