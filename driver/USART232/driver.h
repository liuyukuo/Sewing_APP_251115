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
#ifndef __DRIVER_H
#define __DRIVER_H
#include "stm32f10x.h"

typedef struct
{
    u8 device;
    u8 dir;
    u16 spd;
    u32 nmb;
} DriverParamDef;

extern DriverParamDef Stepper;

void  Driver_Run(u16 device,u16 dir,u16 spd,u32 nmb);
void GetStateOfDevice(void);
void m8818_param(u16 device,u16 dir,u16 spd,u32 nmb);

void m8818_device(u8 device); // 电机的设备号设置
void m8818_dir(u16 dir);//电机的方向设置
void m8818_spd(u16 spd);//电机的速度设置
void m8818_nmb(u32 nmb);//电机的圈数设置

void  Driver_Move(DriverParamDef *motor);

void Powerstep_Spi_Test();
#endif