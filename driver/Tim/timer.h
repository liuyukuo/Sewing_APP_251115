/*****************************************************************************
* Copyright 2020 浙江
* All right reserved
*
*文件名称：FM24CL04.c
*
*文件标识：
*摘    要：spi初始化
*
*
*当前版本：1.0
*作   者：Liu
*日   期：2020-11-17
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/
#ifndef  __TIMER_H
#define  __TIMER_H

#include "sys.h"

///定时器定义预分频系数
#define  TIMER_PRESCALER       (71)

extern float speed_sifu;

void TIM8_Init(void);
void TIM8_OutputCompare_CH2(u16 freq,u16 pulse_num,u16 direction);
void TIM8_OutputCompare_CH3(u16 freq,u16 pulse_num,u16 direction);
void TIM8_OutputCompare_CH4(u16 freq,u16 pulse_num,u16 direction);

void TIM4_Init(u16 arr,u16 psc);
void TIM4_OutputCompare_CH3(u16 freq,u16 pulse_num,u16 direction);
void TIM4_OutputCompare_CH4(u16 freq,u16 pulse_num,u16 direction);


void Motor_8818_Run(u8 MotorId,u16 pulse_num,u16 direction);


void TIM6_Init(void);
void TIM3_Int_Init(u16 arr,u16 psc);
void All_Tim_init(void);

void TIM5_Init(u16 arr, u16 psc);

#endif