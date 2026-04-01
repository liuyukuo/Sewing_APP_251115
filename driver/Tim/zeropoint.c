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
#include "timer.h"
#include "zeropoint.h"
#include "stm32f10x.h"
#include "driver.h"


PositionRunData Recorder;

/*********************************函数定义*************************************
*函数名称： void StepMotor_Enable(void)
*输入参数：空
*输出参数：空
*函数功能：步进电机使能引脚初始化

******************************************************************************/
void StepMotor_Enable(void)  //使能引脚初始化
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Mode      =GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin       =GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed     = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC,&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin       =GPIO_Pin_0;        //伺服的霍尔传感器引脚
    GPIO_Init(GPIOB,&GPIO_InitStructure);

    GPIO_SetBits(GPIOC,GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5);  //使能引脚
}
//步进上电复位
void StepMotorReset()
{
    TIM8_OutputCompare_CH2(1000,400,0);
    TIM8_OutputCompare_CH3(1000,400,0);
    TIM8_OutputCompare_CH4(1000,400,0);
    TIM4_OutputCompare_CH4(1000,400,0);
    TIM4_OutputCompare_CH3(1000,400,0);
}



/*上电回到原点*/
u8 ResetHomePoint(u8 id)
{
    Stepper.device=id;
    Stepper.spd=1000;
    if(ZeroDir==Forward)
    {
        Recorder.dir = Forward;
        Stepper.dir=Forward;
        Stepper.nmb=0;
    }
    else
    {
        Recorder.dir = Backward;
        Stepper.dir=Backward;
        Stepper.nmb=0;
    }
    Driver_Move(&Stepper);


    while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0)==1 );

    TIM_CCxCmd(TIM8,TIM_Channel_1,TIM_CCx_Enable);
    Recorder.run_steps=HomePosition;

    return 0;
}

/*步进电机中途回原点*/
void GoHomePoint(u8 motorid)
{
    if(Recorder.run_steps> 0)
    {
        Recorder.dir =Forward ;
        Stepper.dir=Forward;
    }
    else
    {
        Recorder.dir = Backward;
        Stepper.dir=Backward;
    }
    Stepper.device = motorid ;
    Stepper.nmb=Recorder.run_steps;
    Driver_Move(&Stepper);
    Recorder.run_steps=0;
}




