/*
 * drift.h
 *
 *  Created on: 2025年6月27日
 *      Author: fengjinxu
 */

#ifndef CODE_DRIFT_H_
#define CODE_DRIFT_H_
#include "zf_common_headfile.h"
extern volatile uint32_t system_time;  // 系统时间变量
extern uint8 drift_state;

// 漂移状态机
typedef enum {
    DRIFT_IDLE,     // 空闲状态
    DRIFT_ENTRY,    // 进入漂移状态
    DRIFT_HOLD,     // 维持漂移状态
    DRIFT_EXIT,      // 退出漂移状态
} DriftState;
extern void drift(float drift_angle);

extern DriftState driftState;          // 当前漂移状态
extern float driftStartYaw;            // 漂移起始Yaw角度
extern float driftTargetAngle;         // 目标漂移角度
extern uint32_t driftEntryTime;        // 漂移进入时间
extern int32_t originalAimSpeed;       // 原始目标速度
extern int32_t driftSpeed_max;  // 漂移时的电机目标速度
extern int32_t system_delay_time;  // 漂移持续时间
#endif /* CODE_DRIFT_H_ */
