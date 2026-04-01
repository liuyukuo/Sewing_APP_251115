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
#ifndef __usart232_H
#define __usart232_H

#include "SysTick.h"

void usart232_Init(u32 bound);
void usart232_SendData(u8 *buff,u8 len);

u32 Addr_Cs (u8 a);
#endif