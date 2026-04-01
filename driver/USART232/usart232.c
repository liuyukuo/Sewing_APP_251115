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
#include "usart232.h"
#include "fsmc.h"
//static u16   usart232_Frame_Distance=4;
static u8    usart232_RX_BUFF[2048];//接收缓冲区
static u16   usart232_RX_CNT=0;//接收计数器
//static u8    usart232_FrameFlag=0;//
//u8 RS485_TX_BUFF[8]={0x01,0x03,0x02,0x00,0x00,0x02,0xc5,0xb3};//
//static u16   usart232_TX_CNT=0;//发送计数器
/*********************************函数定义*************************************
*函数名称：void usart232_Init(u32 bound)
*输入参数：u32 bound
*输出参数：空
*功能：串口初始化配置
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
void usart232_Init(u32 bound)//232初始化
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);

    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_9;	        //TX-232
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_10;	//RX-232
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStructure);

    USART_DeInit(USART1);//复位串口2
    USART_InitStructure.USART_BaudRate = bound;//通讯波特率
    USART_InitStructure.USART_WordLength = USART_WordLength_8b; //8位数据格式
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No; //无校验
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	 //收发模式
    USART_Init(USART1, &USART_InitStructure);

    USART_Cmd(USART1, ENABLE);    //使能串口1

    USART_ClearFlag(USART1, USART_FLAG_TC);
    USART_ClearITPendingBit(USART1,USART_IT_RXNE); //清除中断标志位

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE); //开启接收中断

    //中断配置
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority =3;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}
/*********************************函数定义*************************************
*函数名称：void usart232_SendData(u8 *buff,u8 len)
*输入参数：u8 *buff,u8 len
*输出参数：空
*功能：串口发送数据
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
//发送n个字节数据
//buff:发送区首地址
//len：发送的字节数
void usart232_SendData(u8 *buff,u8 len)
{
    while(len--)
    {
        while(USART_GetFlagStatus(USART1,USART_FLAG_TXE)==RESET);//等待发送区为空
        USART_SendData(USART1,*(buff++));
    }
    while(USART_GetFlagStatus(USART1,USART_FLAG_TC)==RESET);//等待发送完成
}
/*********************************函数定义*************************************
*函数名称：void usart232_SendData(u8 *buff,u8 len)
*输入参数：u8 *buff,u8 len
*输出参数：空
*功能：Usart1中断服务处理 ，接受数据
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
void USART1_IRQHandler(void)///进入接受中断 接收数据
{
    u32 addrcs;
    u16 Outdata;
    if(USART_GetITStatus(USART1, USART_IT_RXNE))
    {
        usart232_RX_BUFF[usart232_RX_CNT]=USART_ReceiveData(USART1);
        if(usart232_RX_CNT==1)
        {
            addrcs=Addr_Cs(usart232_RX_BUFF[0]);
            Outdata=usart232_RX_BUFF[1];
            fsmc_sram_test_write(Outdata,addrcs);
            usart232_RX_CNT=0;
        }
        else if(usart232_RX_CNT==0)
        {
            usart232_RX_CNT++;
        }
        else
        {
            usart232_RX_CNT=0;
        }
//                if(RS485_RX_BUFF[RS485_RX_CNT]==0)
//                {
//                  i=RS485_RX_CNT+1;
//                fsmc_sram_test_write( RS485_RX_BUFF[i],0x980000);
//                }
//                else if(RS485_RX_BUFF[RS485_RX_CNT]==1)
//                {
//                  i=RS485_RX_CNT+1;
//                  fsmc_sram_test_write( RS485_RX_BUFF[i],0xA00000);
//                }
//                else if(RS485_RX_BUFF[RS485_RX_CNT]==2)
//                {
//                 i=RS485_RX_CNT+1;
//                  fsmc_sram_test_write( RS485_RX_BUFF[i],0xA80000);
//                }
    }
    USART_ClearITPendingBit(USART1,USART_IT_RXNE);
}
/*********************************函数定义*************************************
*函数名称：u32 Addr_Cs (u8 a)
*输入参数：u8 a
*输出参数：空
*功能：地址选择
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
u32 Addr_Cs (u8 a)
{
    if(a==0)
    {
        return 0x980000;
    }
    else if(a==1)
    {
        return 0xA00000;
    }
    else if(a==2)
    {
        return 0xA80000;
    }
    return 0;
}
