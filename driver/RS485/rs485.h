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
#ifndef __RS485_H
#define __RS485_H
#include "sys.h"

//模式控制
#define RS485_TX_EN		PDout(7)	//485模式控制.0接收 1发送.
#define READ_Reg	0X03
#define WRITE_Reg	0X06

#define READ_Coil  0X01
#define WRITE_Coil 0X05

void RS485_Init(u32 bound);
void Send_Data(u8 *buf,u8 len);

u8 UartRead(u8 *buf, u8 len);
void UartDriver(void);
void UartRxMonitor(u8 ms); 		 //检测串口数据接收

void RS485_RW_Reg(u8 ucAddr,u8 ucCmd,u16 ucReg,u16 uiDate);
void RS485_RW_Coil(u8 ucAddr,u8 ucCmd,u16 ucCoil,u16 uiDate);

#endif

