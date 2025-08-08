/*
 * vofa.h
 *
 *  Created on: 2025年5月21日
 *      Author: fengjinxu
 */

#ifndef CODE_VOFA_H_
#define CODE_VOFA_H_
#include "zf_common_headfile.h"

#define UART_INDEX (DEBUG_UART_INDEX)
#define UART_BAUDRATE (DEBUG_UART_BAUDRATE)
#define UART_TX_PIN (DEBUG_UART_TX_PIN)
#define UART_RX_PIN (DEBUG_UART_RX_PIN)
//===================================================结构体，枚举声明===================================================




//===================================================变量声明===================================================



//===================================================函数声明===================================================
void Vofa_data(int data1, int data2, int data3, int data4, int data5, int data6);
void vofa_test();
void ReceiveR_Control(void);
#endif /* CODE_VOFA_H_ */
