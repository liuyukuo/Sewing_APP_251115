/*****************************************************************************
* Copyright 2020 浙江
* All right reserved
*
*文件名称：BoardCtrl.h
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
#include "iic.h"
#include "delay.h"

/*********************************函数定义*************************************
*函数名称：void IIC_GPIO_Init(void)
*输入参数：空
*输出参数：空
*功能：IIC相关IO配置
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
void  IIC_GPIO_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Mode  =GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Pin   =I2C_SCL_PIN|I2C_SDA_PIN;
    GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
    GPIO_Init(GPIOB,&GPIO_InitStruct);
}

/*********************************函数定义*************************************
*函数名称：IIC_Start_Signal(void)
*输入参数：空
*输出参数：空
*功能：发送起始信号
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//先将SDA设置成输出模式
//把SDA、SCL拉高为发送起始信号做准备
//稍微延时
//把SDA拉低，SCL不变
//稍微延时，把SCL拉低。为发送数据做准备
void IIC_Start_Signal(void)
{
    SDA_OutMode();
    SDA=1;
    SCL=1;
    delay_us(4);
    SDA=0;
    delay_us(4);
}
/*********************************函数定义*************************************
*函数名称：IIC_Stop_Signal(void)
*输入参数：空
*输出参数：空
*功能：产生停止位
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//先将SDA设置成输出模式
//把SDA、SCL拉高为发送起始信号做准备
//稍微延时
//把SDA拉低，SCL不变
//稍微延时，把SCL拉低。为发送数据做准备
void IIC_Stop_Signal(void)
{
    SDA_OutMode();
    SDA=0;
    SCL=0;
    delay_us(4);
    SCL=1;
    delay_us(2);  
    SDA=1;
}
/*********************************函数定义*************************************
*函数名称：void IIC_Ack_Signal(void)
*输入参数：空
*输出参数：空
*功能：产生应答信号
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//在SCL的一个脉冲内让SDA保持 低
void IIC_Ack_Signal(void)
{
    SCL=0;
    SDA_OutMode();
    SDA=0;
    delay_us(1);
    SCL=1;
    delay_us(1);
    SCL=0;
}
/*********************************函数定义*************************************
*函数名称：void IIC_NAck_Signal(void)
*输入参数：空
*输出参数：空
*功能：产生非应答信号
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//在SCL的一个脉冲内让SDA保持 高
void IIC_NAck_Signal(void)
{
    SCL=0;
    SDA_OutMode();
    SDA=1;
    delay_us(1);
    SCL=1;
    delay_us(1);
    SCL=0;
}
/*********************************函数定义*************************************
*函数名称：AckState IIC_Wait_Ack(void)
*输入参数：空
*输出参数：AckState
*功能：等待应答信号
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
AckState IIC_Wait_Ack(void)
{
    int WaitCount=0;
    SDA_InMode();
    SCL=1;
    delay_us(1);
 //   SDA=1;
    delay_us(1);
    while(SDA_Ready)
    {
        WaitCount++;
        if(WaitCount>255)
        {
            IIC_Stop_Signal();  //记满255个数后未收到应答信号，停止退出并返回fail
            return Ack_Fail;
        }
    }
    SCL=0;
    return Ack_Success;
}
/*********************************函数定义*************************************
*函数名称：void IIC_Write_Byte(u8 data)
*输入参数：u8 data
*输出参数：空
*功能：写字节时序
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
void IIC_Write_Byte(u8 data)
{
    u8 t,temprdata;
    SDA_OutMode();
    SCL=0;
  //  SDA=0;
    for(t=0; t<8; t++)
    {
        temprdata = 0x80 & data << t;
        if( temprdata == 0x80)
        {
            SDA=1;
            delay_us(2);
            SCL=1;
            delay_us(2);   //此处的三个延时函数必须要加，而且保证在SDA保持稳定时  SCL再发脉冲
            SCL=0;
            delay_us(2);
        }
        else
        {
            SDA=0;
            delay_us(2);
            SCL=1;
            delay_us(2);
            SCL=0;
            delay_us(2);
        }
    }
}
/*********************************函数定义*************************************
*函数名称：void IIC_Read_Byte(u8 data)
*输入参数：u8 data
*输出参数：空
*功能：读字节时序
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
u8 IIC_Read_Byte(u8 addr)
{
    u8 receive=0;
    u8 t;
    SDA_InMode();
    delay_us(2);  
    for(t=0; t<8; t++ )
    {
        SCL=0;
        delay_us(2);
        SCL=1;
        receive<<=1;
        if(SDA_Ready)
            receive++;
        delay_us(1);
    }
    return receive;
}
/*********************************函数定义*************************************
*函数名称：void SDA_OutMode(void)
*输入参数：空
*输出参数：空
*功能：配置成输出模式
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//配置相关寄存器GPIO->CRH以调整IO模式
void SDA_OutMode(void)
{
    GPIOB->CRH&=0XFFFF0FFF;
    GPIOB->CRH|=3<<12;

}
/*********************************函数定义*************************************
*函数名称：void SDA_InMode(void)
*输入参数：空
*输出参数：空
*功能：配置成输入模式
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//配置相关寄存器GPIO->CRH以调整IO模式
void SDA_InMode(void)
{
    GPIOB->CRH&=0XFFFF0FFF;
    GPIOB->CRH|=8<<12;

}

