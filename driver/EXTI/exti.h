/*****************************************************************************
* Copyright 2020 浙江
* All right reserved
*
*文件名称：BoardCtrl.c
*
*文件标识：
*摘    要：spi初始化
*
*
*当前版本：1.0
*作   者：Liu
*日   期：2020-10-17
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/


#ifndef __EXTI_H
#define __EXTI_H
#include "sys.h"

//#define LED2    PFout(10)
//#define LED3    PFout(11)
#define EXIT_DIR_CS_PIN    GPIO_Pin_3
#define EXIT_NEED_CS_PIN   GPIO_Pin_3

#define KEY_DOWN_PIN   GPIO_Pin_1   //



void Exti_GPIO_Init(void);
void Exti_CIR_Need_Init(void);

void Exti_Init(void);

//外部紧急中断
void Exti_HardStop(void);
//外部中断恢复
void Exti_StopRun(void);

#endif
