#ifndef _BEEP_h_
#define _BEEP_h_

#include "zf_common_headfile.h"
//对管脚进行声明
#define BEEP_ENABLE P33_8

//对函数进行声明
extern void BEEP_init(void);
extern void BEEP_on(void);
extern void BEEP_off(void);

//对变量进行声明
extern int16 buzzerTime;


//将蜂鸣器发声封装成宏
#define BEEP(i) do { \
    BEEP_on(); \
    buzzerTime = i; \
} while(0)


#endif
