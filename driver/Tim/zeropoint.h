/*****************************************************************************
* Copyright 2020 浙江
* All right reserved
*
*文件名称：FM24CL04.h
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
#ifndef  __ZEROPOINT_H
#define  __ZEROPOINT_H

#include "sys.h"

void StepMotorReset();

typedef struct
{
    __IO uint8_t   run_state;
    __IO int8_t    dir ;
    __IO uint32_t  run_steps;
} PositionRunData; //


extern PositionRunData Recorder;  //电机运行数据结构体

#define Forward     0
#define Backward    1

#define ZeroDir  Backward
#define HomePosition  0

void StepMotor_Enable(void);

u8 ResetHomePoint(u8 id);
void GoHomePoint(u8 motorid);

#endif