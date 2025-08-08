/*
 * camera_setting.h
 *
 *  Created on: 2022年7月25日
 *      Author: Samurai
 */

#ifndef CODE_CAMERA_SETTING_H_
#define CODE_CAMERA_SETTING_H_

#include "zf_common_headfile.h"

typedef struct{
    uint32 AUTO_EXP;
    uint32 EXP_TIME;
    uint32 FPS;
    uint32 GAIN;
    uint32 LR_OFFSET;    //左右偏移
    uint32 UD_OFFSET;    //向下偏移
}CAMERA_DEBUG_VAR;

void cameraDebugVarInit();
void cameraVarInitFromEeprom();

void image_show_gray(void);
void image_show_binary(void);
void image_show_allmap(void);
void image_show_draw_line(void);
extern CAMERA_DEBUG_VAR cameraDebugVar;
#endif /* CODE_CAMERA_SETTING_H_ */
