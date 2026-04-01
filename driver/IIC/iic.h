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
#ifndef  __IIC_H
#define  __IIC_H

#include "stm32f10x.h"
#include "sys.h"

#define I2C_SCL_PIN               (GPIO_Pin_10)
#define I2C_SDA_PIN               (GPIO_Pin_11)
#define SDA                       PBout(11)
#define SCL                       PBout(10)
#define SDA_Ready                GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11) // PBin(11)

//GPIO_ReadInputDataBit
typedef  enum
{
    Ack_Fail  =  1,
    Ack_Success  =0
} AckState;
typedef  enum
{
    WriteRead_Fail  =  -1,
    WriteRead_Success  =0
} WriteReadState;

void       IIC_GPIO_Init(void);
void       IIC_Start_Signal(void);   //开始信号发出
void       IIC_Stop_Signal(void);    //停止信号发出
void       IIC_Ack_Signal(void);     //产生应答信号
void       IIC_NAck_Signal(void);    //产生非应答信号
AckState   IIC_Wait_Ack(void);       //等待应答
void       IIC_Write_Byte(u8 data);  //写字节
u8         IIC_Read_Byte(u8 addr);   //读字节

void       SDA_OutMode(void);    //SDA输出模式
void       SDA_InMode(void);     //SDA输入模式

#endif
