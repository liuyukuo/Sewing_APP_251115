/*****************************************************************************
* Copyright 2020 浙江
* All right reserved
*
*文件名称：BoardCtrl.c
*
*文件标识：
*摘    要：spi初始化
*
*
*当前版本：1.0
*作   者：Liu
*日   期：2020-11-01
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/
#include "fsmc.h"
#include "main.h"
#include "bsp.h"
#include "powerstep_target.h"
#include "ToeTechnology.h"
#include "CanWork.h"
/*********************************函数定义*************************************
*函数名称：void FSMC_SRAM_GPIO_Init(void)
*输入参数：空
*输出参数：空
*功能：数据总线相关IO初始化
*作者：By Liu
*日期：2020-11-01
******************************************************************************/
void FSMC_SRAM_GPIO_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOF | RCC_APB2Periph_GPIOG | RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE, ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);

	/*地址总线IO口初始化*/
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin =  FSMC_Addr_PinD;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);  // 2022.05.11
    GPIO_InitStructure.GPIO_Pin =  FSMC_Addr_PinE;
	GPIO_Init(GPIOE, &GPIO_InitStructure);  //2022.05.11


	/*数据总线IO初始化*/
	GPIO_InitStructure.GPIO_Pin =  FSMC_Data_PinE;
	GPIO_Init(GPIOE, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin =  FSMC_Data_PinD;
	GPIO_Init(GPIOD, &GPIO_InitStructure);

	/*NWE,NOE,NE相关IO初始化*/
	GPIO_InitStructure.GPIO_Pin =  FSMC_NE_Pin | FSMC_NWE_Pin | FSMC_NOE_Pin;
	GPIO_Init(GPIOD, &GPIO_InitStructure);

	/*MCO口时钟输出初始化*/
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin =  FSMC_MCO_Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/*将时钟输出模式配置成TLL*/
	RCC_MCOConfig (RCC_MCO_PLLCLK_Div2);
	/*!< NBL0, NBL1 配置 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_Init(GPIOE, &GPIO_InitStructure);


}

void EncRst_GPIO_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE); //编码器复位引脚线
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_9 | GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

	GPIO_Init(GPIOC, &GPIO_InitStructure);//PC8、PC9
	GPIO_Init(GPIOB, &GPIO_InitStructure);//PB8、PB9

	GPIO_SetBits(GPIOB, GPIO_Pin_9);
	GPIO_SetBits(GPIOB, GPIO_Pin_8);
	GPIO_SetBits(GPIOC, GPIO_Pin_9);
	GPIO_SetBits(GPIOC, GPIO_Pin_8);

}
/*********************************函数定义*************************************
*函数名称：void FSMC_SRAM_GPIO_Init(void)
*输入参数：空
*输出参数：空
*功能：数据总线配置
*作者：By Liu
*日期：2020-11-01
******************************************************************************/
void FSMC_SRAM_Init(void)
{
	FSMC_SRAM_GPIO_Init();

	FSMC_NORSRAMInitTypeDef  FSMC_NORSRAMInitStructure;
	FSMC_NORSRAMTimingInitTypeDef  readWriteTiming;
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);

	readWriteTiming.FSMC_AccessMode = FSMC_AccessMode_A;
	readWriteTiming.FSMC_AddressHoldTime = 5;
	readWriteTiming.FSMC_AddressSetupTime = 5;
	readWriteTiming.FSMC_BusTurnAroundDuration = 0;
	readWriteTiming.FSMC_CLKDivision = 0;
	readWriteTiming.FSMC_DataLatency = 0;
	readWriteTiming.FSMC_DataSetupTime = 5;

	/*下列配置不重要*/
	FSMC_NORSRAMInitStructure.FSMC_AsynchronousWait       = FSMC_AsynchronousWait_Disable;
	FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode        = FSMC_BurstAccessMode_Disable;
	FSMC_NORSRAMInitStructure.FSMC_DataAddressMux         = FSMC_DataAddressMux_Disable;
	FSMC_NORSRAMInitStructure.FSMC_ExtendedMode           = FSMC_ExtendedMode_Disable;
	FSMC_NORSRAMInitStructure.FSMC_WaitSignal             = FSMC_WaitSignal_Disable;
	FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive       = FSMC_WaitSignalActive_BeforeWaitState;
	FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity     = FSMC_WaitSignalPolarity_Low;
	FSMC_NORSRAMInitStructure.FSMC_WrapMode               = FSMC_WrapMode_Disable;
	FSMC_NORSRAMInitStructure.FSMC_WriteBurst             = FSMC_WriteBurst_Disable;

	FSMC_NORSRAMInitStructure.FSMC_Bank                   = FSMC_Bank1_NORSRAM1;            /*块1的SRAM1*/
	FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth        = FSMC_MemoryDataWidth_8b;       /*数据格式16位*/
	FSMC_NORSRAMInitStructure.FSMC_MemoryType             = FSMC_MemoryType_SRAM;           /*存储器类型*/
	FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct  = &readWriteTiming;
	FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct      = &readWriteTiming;
	FSMC_NORSRAMInitStructure.FSMC_WriteOperation         = FSMC_WriteOperation_Enable;
	FSMC_NORSRAMInit(&FSMC_NORSRAMInitStructure);

	FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM1, ENABLE); //使能

	memcpy(SignalStandard.clongdata, InitSignalState, 8); //初始化信号的状态

}
/*********************************函数定义*************************************
*函数名称：void FSMC_SRAM_WriteBuffer(u16* pTBuffer,u32 WriteAddr,u32 n)
*输入参数：u16* pTBuffer，,u32 WriteAddr,u32 n
*输出参数：空
*功能：写入多个数据到总线
*作者：By Liu
*日期：2020-11-01
******************************************************************************/
void FSMC_SRAM_WriteBuffer(u8 *pTBuffer, u32 WriteAddr, u32 WriteByteSize)
{
	for (; WriteByteSize != 0; WriteByteSize--)
	{
		*(vu8 *)(Bank1_SRAM1_ADDR + WriteAddr) = *pTBuffer;
		WriteAddr += 0x10000;
		pTBuffer++;
	}
}
/*********************************函数定义*************************************
*函数名称：void FSMC_SRAM_ReadBuffer(u16* pRBuffer,u32 ReadAddr,u32 n)
*输入参数：u16* pRBuffer，,u32 ReadAddr,u32 n
*输出参数：空
*功能：从设备读取多个数据
*作者：By Liu
*日期：2020-11-01
******************************************************************************/
void  FSMC_SRAM_ReadBuffer(u8 *pRBuffer, u32 ReadAddr, u32 ReadByteSize)
{
	for (; ReadByteSize != 0; ReadByteSize--)
	{
		*pRBuffer++ = *(vu8 *)(Bank1_SRAM1_ADDR + ReadAddr);
		ReadAddr += 0x10000;
	}
}
/*********************************函数定义*************************************
*函数名称：void fsmc_sram_test_write(u16 data,u32 addr)
*输入参数：u16 data,u32 addr
*输出参数：空
*功能：从设备读取单个数据
*作者：By Liu
*日期：2020-11-01
******************************************************************************/
void fsmc_sram_test_write(u8 data, u32 WriteAddr)
{
	FSMC_SRAM_WriteBuffer(&data, WriteAddr, 1);
}
/*********************************函数定义*************************************
*函数名称：u16 fsmc_sram_test_read(u32 addr)
*输入参数：u32 addr
*输出参数：u16 data
*功能：从设备读取单个数据
*作者：By Liu
*日期：2020-11-01
******************************************************************************/
u8 fsmc_sram_test_read(u32 ReadAddr)
{
	u8 data;
	FSMC_SRAM_ReadBuffer(&data, ReadAddr, 1);
	return data;
}
/*********************************函数定义*************************************
*函数名称：u16 fsmc_sram_test_read(u32 addr)
*输入参数：u32 addr
*输出参数：u16 data
*功能：从设备读取单个数据，伺服电机速度函数，参数为伺服电机的速度，转每分
*作者：By Liu
*日期：2020-11-01
******************************************************************************/
//void Speed_Dir_Send(int real_speed,Serve_Dir d)
//{
//  FSMC_SRAM_GPIO_Init();   //FSMC的GPIO初始化
//  FSMC_SRAM_Init();        //FSMC的外设初始化
//
//  u16  speed_h,speed_l; //分频数高八位 第八位  分频数越高 速度越低
//  u16 division_number;  //分频数  传递给CPLD   将CPLD的4.5M频率脉冲再进行分频；分频数小于36时，默认为36；36分频数对应的速度为375转每分
//                                         //36分频数实际是72分频，36个低电平+36个高电平=72个上升沿信号
//  division_number=13500/real_speed;       //速度公式    f=4500000.0*60.0/10000.0/real_speed/2.0; 速度单位是转/分钟
//
//  speed_l=division_number&0x00ff;
//  fsmc_sram_test_write(speed_l,Serve2_Speed_Low_Addr);    //写（数据,地址）     速度 写低位
//  speed_h=division_number>>8;
//  fsmc_sram_test_write(speed_h,Serve3_Speed_High_Addr);   //写（数据,地址）      速度 写高位

//}
/*********************************函数定义*************************************
*函数名称：u16 Get_Encoder(void)
*输入参数：u32 addr
*输出参数：u16 data
*功能：从设备读取编码器
*作者：By Liu
*日期：2020-11-01
******************************************************************************/
u16 Get_Encoder(u8 MotorId)
{
	u32  EncAddrFL = 0;
	u32  EncAddrFH = 0;
	u8 cDataLow = 0 ;
	u8 cDataHigh = 0;
	u16 iEncodervalue = 0;  //编码器值

	switch (MotorId)
	{
		case 2:
			EncAddrFL = TubeUDAddrFL;//TubeUDAddrFL  袜筒升降
			EncAddrFH = TubeUDAddrFH;//TubeUDAddrFH
			break;
		case 4:
			EncAddrFL = PlateLRAddrFL;  //PlateLRAddrFL  摆臂左右
			EncAddrFH = PlateLRAddrFH;  //PlateLRAddrFH
			break;
		case 5:
			EncAddrFL = PlateUDAddrFL;  //摆臂上下
			EncAddrFH = PlateUDAddrFH;
			break;
		case 7:
			EncAddrFL = SewPlateAddrFL;  //缝齿电机
			EncAddrFH = SewPlateAddrFH;
			break;
	}
	cDataHigh = fsmc_sram_test_read(EncAddrFH); //第一个编码器的高低地址
	cDataLow = fsmc_sram_test_read(EncAddrFL);

	iEncodervalue = (int16_t)(((u16)(cDataHigh)) << 8 | cDataLow);//拼成有符号的数值

	return iEncodervalue;

}
//2023.1.4
void  Set_Encoder(u8 MotorId,u16 iEncodervalue)
{
	u32  EncAddrFL = 0;
	u32  EncAddrFH = 0;
	u8 cDataLow = 0 ;
	u8 cDataHigh = 0;
//	u16 iEncodervalue = 0;  //编码器值

	switch (MotorId)
	{
		case 2:
			EncAddrFL = TubeUDAddrFL;//TubeUDAddrFL  袜筒升降
			EncAddrFH = TubeUDAddrFH;//TubeUDAddrFH
			break;
		case 4:
			EncAddrFL = PlateLRAddrFL;  //PlateLRAddrFL  摆臂左右
			EncAddrFH = PlateLRAddrFH;  //PlateLRAddrFH
			break;
		case 5:
			EncAddrFL = PlateUDAddrFL;  //摆臂上下
			EncAddrFH = PlateUDAddrFH;
			break;
		case 7:
			EncAddrFL = SewPlateAddrFL;  //缝齿电机
			EncAddrFH = SewPlateAddrFH;
			break;
	}
    cDataLow=iEncodervalue&0xff;
    cDataHigh=((iEncodervalue&0xff00)>>8);
    fsmc_sram_test_write(cDataLow,EncAddrFL);
    fsmc_sram_test_write(cDataHigh,EncAddrFH);    
 //fsmc_sram_test_read(EncAddrFH); //第一个编码器的高低地址
	//cDataLow = fsmc_sram_test_read(EncAddrFL);

	//iEncodervalue = (int16_t)(((u16)(cDataHigh)) << 8 | cDataLow);
    
    if(MotorId==7)  //2024.2.21  最后一个在送
    {  
        fsmc_sram_test_write(0x00,EncRstAddr);
 		Delayms(1);       
       fsmc_sram_test_write(0xff,EncRstAddr);
	//return iEncodervalue;
    }   

}

u16 Get_Encoder_Single(u8 MotorId)
{
  	u32  EncAddrFL = 0;
	u32  EncAddrFH = 0;
	u8 cDataLow = 0 ;
	u8 cDataHigh = 0 ;
	u16 iLastEncoder = 0;  //上次的编码器值
	u16 iNewRncoder = 0;   //这次的新值


	iLastEncoder = s_Encoder[MotorId];//将上次的值备份

	switch (MotorId)
	{
		case 2:
			EncAddrFL = TubeUDAddrFL;
			EncAddrFH = TubeUDAddrFH;
			break;
		case 4:
			EncAddrFL = PlateLRAddrFL;
			EncAddrFH = PlateLRAddrFH;
			break;
		case 5:
			EncAddrFL = PlateUDAddrFL;
			EncAddrFH = PlateUDAddrFH;
			break;
		case 7:
			EncAddrFL = SewPlateAddrFL;
			EncAddrFH = SewPlateAddrFH;
			break;
	}

	cDataHigh = fsmc_sram_test_read(EncAddrFH); //第一个编码器的高低地址
	cDataLow = fsmc_sram_test_read(EncAddrFL);

	s_Encoder[MotorId] = (u16)(((u16)(cDataHigh)) << 8 | cDataLow); //这次的值

	iNewRncoder = s_Encoder[MotorId] - iLastEncoder;//新值=这次的 - 上次的

	return iNewRncoder;
}

//获取外部信号信息
void Get_ExitSignal(u8 *pRBuffer)
{
	u8 i;

	FSMC_SRAM_ReadBuffer(pRBuffer, ExSgnAddrA, 6);
	for (i = 0 ; i < 6 ; i++)
	{
		pRBuffer[i] = ~pRBuffer[i];
	}
	pRBuffer[5] &= 0x1F; //高6位没有用到，避免对结果造成影响，故置零
}


//判断马达归零
uint16_t Check_MotorZore(void)
{
	u8  cTemp[16] = {0};
	u16 iOutDate = 0x0000 ;

	//读取所有外部信号，放入临时数组
	Get_ExitSignal(cTemp);

	//查验缝头电机零位信号
	if ( (cTemp[1] & 0x04 ) == 0x04) //11-0
	{
		iOutDate |= 0x0001;
	}
	//查验倾斜电机零位信号
	if ((cTemp[2] & 0x04 ) == 0x04) //19-1
	{
		iOutDate |= 0x0002;
	}
	//查验袜筒上下电机零位信号
	if ((cTemp[3] & 0x04 ) == 0x04) //27-2
	{
		iOutDate |= 0x0004;
	}
	//查验抓手上下电机零位信号   //39-3
	if ((cTemp[4] & 0x40 ) == 0x40)
	{
		iOutDate |= 0x0008;
	}
	//查验摆臂左右电机零位信号
	if ((cTemp[2] & 0x02 ) == 0x02) //18-4
	{
		iOutDate |= 0x0010;
	}
	//查验摆臂上下电机零位信号
	if ((cTemp[2] & 0x01 ) == 0x01) // 17-5
	{
		iOutDate |= 0x0020;
	}
	/*     //查验缝头风门电机零位信号
	if((Temp[1] & 0x01 )== 0x01)  //
	{

	}
	*/
	//查验缝齿电机零位信号
	if ((cTemp[2] & 0x10 ) == 0x10) // 21-7
	{
		iOutDate |= 0x0080;
	}
	//查验翻盖电机零位信号
	if ((cTemp[1] & 0x20 ) == 0x20) // 14-8
	{
		iOutDate |= 0x0100;
	}
	return iOutDate;
}

//获取马达归零状态
uint16_t Get_MotorZore(void)
{
	u8  cTemp[16] = {0};
	u16 iOutDate = 0x0000 ;

	Get_ExitSignal(cTemp); //读取所有外部信号，放入临时数组

	//查验缝头电机零位信号
	if ( (cTemp[1] & 0x04 ) == 0x04) //11-0
	{
		iOutDate |= 0x0001;
	}
	//查验倾斜电机零位信号
	if ((cTemp[2] & 0x04 ) == 0x04) //19-1
	{
		iOutDate |= 0x0002;
	}
	//查验袜筒上下电机零位信号
	if ((cTemp[3] & 0x04 ) == 0x04) //27-2
	{
		iOutDate |= 0x0004;
	}
	//查验抓手上下电机零位信号   //39-3 0x40  38-3 2022.4.14
	if ((cTemp[4] & 0x20 ) == 0x40)
	{
		iOutDate |= 0x0008;
	}
	//查验摆臂左右电机零位信号
	if ((cTemp[2] & 0x02 ) == 0x02) //18-4
	{
		iOutDate |= 0x0010;
	}
	//查验摆臂上下电机零位信号
	if ((cTemp[2] & 0x01 ) == 0x01) // 17-5
	{
		iOutDate |= 0x0020;
	}
	//查验翻盖电机零位信号
	if ((cTemp[1] & 0x20 ) == 0x20) // 14-8  2022.4.15
	{
		iOutDate |= 0x0040;
	}

	//查验缝齿电机零位信号
	if ((cTemp[2] & 0x10 ) == 0x10) // 21-7
	{
		iOutDate |= 0x0080;
	}

	/*//查验缝头风门电机零位信号
	if((Temp[1] & 0x01 )== 0x01)  //
	{
	 iOutDate |= 0x0100
	}
	*/
	return iOutDate;
}
//编码器值处理
int8_t Encoder_CHeck(u8 MotorId, int16_t Pos)
{
	//u16 TargetVal;//目标值 ,
	u16 TargetPos;//目标位置
	u16  RealPos, RealVal; // 编码器返回的实际位置,实际值
	u16 PosDevi;//位置偏差
    int  RealValComp; //2023.4.19

		//判断是否时如下电机（含有编码器）
		if ((MotorId == TubeUDMotor) || (MotorId == PlateLRMotor) || (MotorId == PlateUDMotor) || (MotorId == SewPlateMotor))
		{
			//取绝对值
			if (Pos < 0)
			{
				TargetPos = -Pos;
			}
			if (Pos >= 0)
			{
				TargetPos =  Pos;
			}
			RealVal = Get_Encoder(MotorId); // + EncMendValue[MotorId];  //实际值
            
        //2023.4.18   零位附近有负数  如  65532  是-1
         	if (RealVal > 0x8000)   
            { //为负数
            
              RealValComp=-(0xffff-RealVal);
            }  
            else
            {
               RealValComp=RealVal;
            
             }  

			//TargetVal = TargetPos * 1000 / 400;  //目标值2022.2.9
            if(MotorId == SewPlateMotor)
            {
               RealValComp = RealValComp * SewCLK / 1000; // 400 / 1000; //实际位置  可能是400 800
            }
            else
            {   
			   RealValComp = RealValComp * 10 / 25; // 400 / 1000; //实际位置
            }
            if (RealValComp <= TargetPos) //如果实际位置大于目标位置=走过了
			{
				PosDevi = TargetPos - RealValComp;
			}
			else//实际位置小于目标位置=没走到
			{
				PosDevi = RealValComp - TargetPos;
			}
			switch (MotorId)
			{
				case TubeUDMotor:
					if (PosDevi >= 50) //如果误差超过0.25圈报错  //2022.4.15 半圈报警 60  2023.12.11  
					{

                      return -1;

					}

					break;

				case PlateLRMotor:
                  
                  
				case PlateUDMotor:
 					if (PosDevi >= 10) //如果误差超过0.025圈报错
					{
                        return -1;
					}

					break;                 
				case SewPlateMotor:
					if (PosDevi >= 20) //如果误差超过0.025圈报错
					{
                        return -1;
					}

					break;
				default:
					break;
			}
		}

	return 0;
}
//编码器值处理
u16 Encoder_Handler(u8 MotorId, int16_t Pos)
{
	//u16 TargetVal;//目标值 ,
	u16 TargetPos;//目标位置
	u16   RealVal; // 编码器返回的实际位置,实际值  RealPos,
	u16 PosDevi;//位置偏差
    int  RealValComp;

	if (WorkInfo.cEmageStop == 0) 
	{
		//判断是否时如下电机（含有编码器）
		if ((MotorId == TubeUDMotor) || (MotorId == PlateLRMotor) || (MotorId == PlateUDMotor) || (MotorId == SewPlateMotor))
		{
			//取绝对值
			if (Pos < 0)
			{
				TargetPos = -Pos;
			}
			if (Pos >= 0)
			{
				TargetPos =  Pos;
			}
			RealVal = Get_Encoder(MotorId); // + EncMendValue[MotorId];  //实际值
            
            StepMotoRunInfo[MotorId].iMotorBMQ=RealVal; //2024.9.13
            
        //2023.4.18   零位附近有负数  如  65532  是-1
         	if (RealVal > 0x8000)   
            { //为负数
            
              RealValComp=-(0xffff-RealVal);
            }  
            else
            {
               RealValComp=RealVal;
            
             }  

			//TargetVal = TargetPos * 1000 / 400;  //目标值2022.2.9
            if(MotorId == SewPlateMotor)
            {
               RealValComp = RealValComp * SewCLK / 1000; // 400 / 1000; //实际位置  可能是400 800
            }
            else
            {   
			   RealValComp = RealValComp * 10 / 25; // 400 / 1000; //实际位置
            }
			if (RealValComp <= TargetPos) //如果实际位置大于目标位置=走过了
			{
				PosDevi = TargetPos - RealValComp;
			}
			else//实际位置小于目标位置=没走到
			{
				PosDevi = RealValComp - TargetPos;
			}
			switch (MotorId)
			{
				case TubeUDMotor:
					if (PosDevi >= 50) //如果误差超过0.25圈报错  //2022.4.15 半圈报警 60  2023.12.11
					{

#ifndef   TESTMODE
						PRINTF("%d号电机 实际%d 编码器%d", MotorId, TargetPos, RealValComp);
						//EncoderErrorHandle(MOTOR_ERRORFLAG | MotorId | ((SewingStep - 1) << 4)); //编码器错误报错
						s_SewWorkState = 3;
						s_MotorFaultFlag = 1;  //电机故障 
						Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
						s_StepTecMode = NoTeching;           //将模式置非工艺状态
						s_ExtiStopState = 0;  //清除急停标志位
						s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
						s_EncoderErrFlag = 1; //编码器报警标志位
                        
                        BackLedLevel(s_LedLevelArr[1]);    //灯亮
#endif

					}
					else
					{
						if (s_EncoderErrFlag == 1)
						{
							s_EncoderErrFlag = 0;//电机编码器报警消除
						}
					}
					break;

				case PlateLRMotor:
				case PlateUDMotor:
				case SewPlateMotor:
					if (PosDevi >= 20) //如果误差超过0.025圈报错
					{

#ifndef   TESTMODE
						PRINTF("%d号电机 实际%d 编码器%d", MotorId, TargetPos, RealValComp);
						//EncoderErrorHandle(MOTOR_ERRORFLAG | MotorId | ((SewingStep - 1) << 4)); //编码器错误报错
						s_SewWorkState = 3;
						s_MotorFaultFlag = 1;  //电机故障
						Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
						s_StepTecMode = NoTeching;           //将模式置非工艺状态
						s_ExtiStopState = 0;  //清除急停标志位
						s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
						s_EncoderErrFlag = 1; //编码器报警标志位
                        
                        BackLedLevel(s_LedLevelArr[1]);    //灯亮
#endif

					}
					else
					{
						if (s_EncoderErrFlag == 0x01)
						{
							s_EncoderErrFlag = 0x00;//电机编码器报警消除
						}
					}
					break;
				default:
					break;
			}
		}
	}
	return 0;
}

void EncoderRst(u8 MotorId)
{
	switch (MotorId)
	{
		case   TubeUDMotor :     //袜筒升降
			GPIO_ResetBits(GPIOB, GPIO_Pin_8);
			DelayMS(50);
			GPIO_SetBits(GPIOB, GPIO_Pin_8);
			break;
		case   PlateLRMotor :
			GPIO_ResetBits(GPIOB, GPIO_Pin_9);
			DelayMS(50);
			GPIO_SetBits(GPIOB, GPIO_Pin_9);

			break;
		case  PlateUDMotor  :
			GPIO_ResetBits(GPIOC, GPIO_Pin_8);
			DelayMS(50);
			GPIO_SetBits(GPIOC, GPIO_Pin_8);

			break;
		case  SewPlateMotor :
			GPIO_ResetBits(GPIOC, GPIO_Pin_9);
			DelayMS(50);
			GPIO_SetBits(GPIOC, GPIO_Pin_9);

			break;
	}
}

//信号互锁检查
void SigInterlock(u8 State, u8 SigID)
{
	long long a = 0x0000000000000001;
	u8 InterID ;//互锁ID

	if ((SigID == 1) || (SigID == 6) || (SigID == 28) || (SigID == 30) || (SigID == 32) || (SigID == 34) || (SigID == 39))
	{
		InterID = SigID + 1;//如果是以上id，互锁ID = 信号ID - 1
	}
	if ((SigID == 2) || (SigID == 7) || (SigID == 29) || (SigID == 31) || (SigID == 33) || (SigID == 35) || (SigID == 40))
	{
		InterID = SigID - 1;//如果是以上id，互锁ID = 信号ID + 1
	}

	if ( State == 1 ) //信号状态1  互锁id的状态是0
	{
		SignalStandard.longdata &= (~ ( a << InterID)  );//互锁气阀目标状态发生改变
	}
	else  //信号状态0  互锁id的状太时1
	{
		SignalStandard.longdata |= (  a << InterID);   //气阀目标状态发生改变
	}
}

//风门电机的方向发送
void FSMC_MotorDir(u8 MotorDir)
{
	if (MotorDir == 0) //2022.6.25  ==1
	{
		fsmc_sram_test_write(0X03 , WindDirFAddr);
	}
	else
	{
		fsmc_sram_test_write(0X00 , WindDirFAddr);
	}
}

//风门电机使能
void FSMC_MotorEna(MotorEnableState state)
{
	if (state == MOTORENA)
	{
		fsmc_sram_test_write(0X00 , WindDisAddr);
	}
	else
	{
		fsmc_sram_test_write(0X03 , WindDisAddr);
	}
}

