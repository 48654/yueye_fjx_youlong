/*
 * drift.c
 *
 *  Created on: 2025年6月27日
 *      Author: fengjinxu
 */

#include "drift.h"


// 初始化漂移状态变量
DriftState driftState = DRIFT_IDLE;
float driftStartYaw = 0.0f;
float driftTargetAngle = 0.0f;
uint32_t driftEntryTime = 0;
int32_t originalAimSpeed = 0;
uint8 drift_state=0;
int32_t driftSpeed_max = 20;  // 漂移时的电机目标速度
int32_t system_delay_time = 20;  // 漂移持续时间

volatile uint32_t system_time = 0;  // 系统时间变量
// 漂移控制函数
void drift(float drift_angle) {

   // BEEP_on();
    if (driftState != DRIFT_IDLE) return;  // 确保不在漂移中

    driftState = DRIFT_ENTRY;
    driftStartYaw = imuangle.Yaw;
    driftTargetAngle = drift_angle;
    driftEntryTime = system_time;
    originalAimSpeed = SI.aimSpeed;  // 保存原始速度

    // 设置漂移方向对应的舵机角度
    // 正角度顺时针漂移，负角度逆时针漂移
    float servoAngle = drift_angle ;
    Servo_Turn_Angle(servoAngle);

    // 设置漂移速度
    SI.aimSpeed = driftSpeed_max;
    SI.preAimSpeed =driftSpeed_max;
    SI.prepreAimSpeed = driftSpeed_max;

    system_delay_ms(system_delay_time);
}

//// 漂移状态更新函数（在中断中调用）
//void update_drift_state() {
//    if (driftState == DRIFT_IDLE) return;
//
//    float currentYaw = imuangle.Yaw;
//    float angleDiff = currentYaw - driftStartYaw;
//
//
//
//    switch (driftState) {
//        case DRIFT_ENTRY:
//            // 等待200ms让车辆进入漂移状态
//
//                driftState = DRIFT_HOLD;
//
//            break;
//
//        case DRIFT_HOLD:
//            // 检查是否达到目标角度
//            if (fabs(angleDiff)<10.0f ) {
//                driftState = DRIFT_EXIT;
////                // 反打方向准备退出漂移
////                float exitAngle = (driftTargetAngle > 0) ? -15.0f : 15.0f;
////                Servo_Conotrol_Angle(exitAngle);
//            }
//            break;
//
//            // 恢复原始速度
//            SI.aimSpeed = originalAimSpeed;
//
//
//        case DRIFT_EXIT:            // 当车辆稳定后结束漂移
//            if (fabs(angleDiff - driftTargetAngle) < 5.0f) {
//                driftState = DRIFT_IDLE;
//                // 舵机回正
//                Servo_Turn_Angle(0.0f);
//            }
//            break;
//
//        default:
//            break;
//    }
//}
