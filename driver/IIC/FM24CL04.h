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
#ifndef __FM24_H
#define __FM24_H
#include "stm32f10x.h"
#include "iic.h"

WriteReadState FM24_WriteOneByte(u8 addr, u8 data,u8 block);

WriteReadState FM24_ReadOneByte(u8 addr, u8 *DataFromFm24, u16 Size,u8 block);

 
WriteReadState FM24_WriteMultByte(u8 WriteAddr,u8 *WriteData,u8 WriteDataSize,u8 block);
 
 WriteReadState FM24_ReadMultByte(u8 ReadAddr,u8 *ReadData,u16 ReadDataSize,u8 block);
  
//掉电数据存储
 void PowerDownSave(void);
//掉电数据恢复
 void PowerDownRecover(void);


#endif
