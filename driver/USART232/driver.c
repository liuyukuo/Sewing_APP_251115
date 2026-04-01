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
#include "driver.h"
#include "fsmc.h"
#include "timer.h"
#include "powerstep.h"
#include "motorcontrol.h"
//static u16 b;
//static u16 a[5];

DriverParamDef Stepper;
/*********************************函数定义*************************************
* 函数名称： void  Driver_Run(u16 device,u16 dir,u16 spd,u32 nmb)
* 输入参数： u16 device,u16 dir,u16 spd,u32 nmb
**输出参数：空
*函数功能：控制电机的方向速度和圈数
******************************************************************************/
void  Driver_Run(u16 device,u16 dir,u16 spd,u32 nmb)
{
    u16 DriverParam = 0;
    DriverParam = ((u16)(device << 5) | ( dir << 4));
    fsmc_sram_test_write(DriverParam,0x00000);
// b=fsmc_sram_test_read(0x00000);
    TIM_CtrlPWMOutputs(TIM8,ENABLE);
    TIM8_Init();
}
/*********************************函数定义*************************************
*函数名称： void GetStateOfDevice(void)
*输入参数：空
*输出参数：空
*函数功能：获取外部输入信号状态
******************************************************************************/
void GetStateOfDevice(void)
{

    //a[0]=fsmc_sram_test_read(0x080000);
    //a[1]=fsmc_sram_test_read(0x100000);
    //a[2]=fsmc_sram_test_read(0x800000);
   //a[3]=fsmc_sram_test_read(0x880000);   //2022.03.19
    //a[4]=fsmc_sram_test_read(0x900000);//插针上的IO检测
}


void m8818_param(u16 device,u16 dir,u16 spd,u32 nmb) //8818电机参数设置
{
    Stepper.device=device;
    Stepper.dir=dir;
    Stepper.nmb=nmb;
    Stepper.spd=spd;
    Driver_Move(&Stepper);
}



void m8818_device(u8 device)
{
    Stepper.device=device;
    Driver_Move(&Stepper);
}
void m8818_dir(u16 dir)
{
    Stepper.dir=dir;
    Driver_Move(&Stepper);
}
void m8818_spd(u16 spd)
{
    Stepper.spd=spd;
    Driver_Move(&Stepper);
}
void m8818_nmb(u32 nmb)
{
    Stepper.nmb=nmb;
    Driver_Move(&Stepper);
}

//void  Driver_Move(DriverParamDef *motor)
//{
//    u16 DriverParam = 0;
//    DriverParam = ((u16)(motor->device << 5) | (motor->dir << 4));  //CPLD控制设备和方向
//    fsmc_sram_test_write(DriverParam,Stepper_Addr);
//    switch(motor->device)
//    {
//    case  1 :
//        TIM8_OutputCompare_CH2(motor->spd,motor->nmb,motor->dir);   //电机转动函数函数
//        break;
//    case  2 :
//        TIM8_OutputCompare_CH3(motor->spd,motor->nmb,motor->dir);
//        break;
//    case  3 :
//        TIM8_OutputCompare_CH4(motor->spd,motor->nmb,motor->dir);
//        break;
//    case  4 :
//        TIM4_OutputCompare_CH3(motor->spd,motor->nmb,motor->dir);
//        break;
//    case  5 :
//        TIM4_OutputCompare_CH4(motor->spd,motor->nmb,motor->dir);
//        break;
//    }
//}