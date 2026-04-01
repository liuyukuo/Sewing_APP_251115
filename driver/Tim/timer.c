/*****************************************************************************
* Copyright 2020 浙江
* All right reserved
*
*文件名称：mypowersep.c
*
*文件标识：
*摘    要：spi初始化
*
*
*当前版本：1.0
*作   者：Liu
*日   期：2020-10-17
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/
#include "timer.h"
#include "exti.h"
/*********************************函数定义*************************************
*函数名称：void Tim_DrvEn_GPIO_Init(void)
*输入参数：空
*输出参数：空
*功能：与电机使能相关的IO配置
*作者：By Liu
*日期：2020-10-17
******************************************************************************/

#include "timer.h"
#include "stm32f10x_gpio.h"
#include "Tim_AccDec.h"
#include "fsmc.h"
#include "rs485.h"
#include "main.h"



/*********************************函数定义*************************************
*函数名称：void TIM8_Init(u16 arr,u16 psc)
*输入参数：arr：自动重装值  psc：时钟预分频数
*输出参数：空
*功能：Usart2中断处理函数
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//arr：自动重装值
//psc：时钟预分频数
void TIM8_Init(void) //PC6 PC7 PC8 PC9  通道1是第一个步进
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_TIM8, ENABLE); //GPIOC时钟 定时器时钟

	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);//PC6


	TIM_TimeBaseStructure.TIM_Period = 0xff; //自动重装载的值
	TIM_TimeBaseStructure.TIM_Prescaler = TIMER_PRESCALER;  //预分频  必须设置为71
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1 ;  //无用
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;	//向上计数
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;//重复计数
	TIM_TimeBaseInit(TIM8, &TIM_TimeBaseStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_Toggle;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Set;//无用
	TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCIdleState_Reset;//无用

	TIM_OCInitStructure.TIM_Pulse = 100;	//输出比较值  100 200 300 400 代表4个通道的相位差
	TIM_OC1PreloadConfig(TIM8, TIM_OCPreload_Disable);//关闭通道1的预装载
	TIM_OC1Init(TIM8, &TIM_OCInitStructure);//PC6

	TIM_ARRPreloadConfig(TIM8, DISABLE);
	TIM_Cmd(TIM8, ENABLE);
	TIM_CtrlPWMOutputs(TIM8, ENABLE);
	TIM_CCxCmd(TIM8, TIM_Channel_1, TIM_CCx_Disable);

	/*定时器中断优先级设置*/
	NVIC_InitStructure.NVIC_IRQChannel = TIM8_CC_IRQn;  //TIM8中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2 ; //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器

	TIM_ClearITPendingBit(TIM8, TIM_IT_CC1 | TIM_IT_CC2 | TIM_IT_CC3 | TIM_IT_CC4); //先清除标志位
	TIM_ITConfig(TIM8, TIM_IT_CC1 | TIM_IT_CC2 | TIM_IT_CC3 | TIM_IT_CC4, DISABLE ); //开启CC1输出比较通道1的中断
}

/*TIM8 CH1的变量*/
extern speedRampData srd;
extern u8 MotionStatus; //电机的状态 0：停止，1：运动
extern u16 iLast_Accel_Delay;  //加速过程中的最后一个C值
extern u16 iNow_Delay;    /*******************此变量原本为静态变量，为了移植中断函数，改为了全局变量，加减速不正确的话可能与这里有关********/

/*TIM8 CH2的变量*/
u32 TIM8_CH2_Pulse_Set  = 0; //设置脉冲的个数
u32 TIM8_CH2_Pulse_Count = 0; //设置脉冲计数的个数
u16 TIM8_CH2_ARR;//函数入口参数是频率 频率转化为周期
u16 TIM8_CCR2;//中断中改变比较值
u8  TIM8_CH2_Flag;   //当定义在函数内部会出现警告 此变量未赋予初始值

/*TIM8 CH3的变量*/
u32 TIM8_CH3_Pulse_Set  = 0; //设置脉冲的个数
u32 TIM8_CH3_Pulse_Count = 0; //设置脉冲计数的个数
u16 TIM8_CH3_ARR;//函数入口参数是频率 频率转化为周期
u16 TIM8_CCR3;//中断中改变比较值
u8  TIM8_CH3_Flag;


/*TIM8 CH3的变量*/
u32 TIM8_CH4_Pulse_Set  = 0; //设置脉冲的个数
u32 TIM8_CH4_Pulse_Count = 0; //设置脉冲计数的个数
u16 TIM8_CH4_ARR;//函数入口参数是频率 频率转化为周期
u16 TIM8_CCR4;//中断中改变比较值
u8  TIM8_CH4_Flag;

/*********************************函数定义*************************************
*函数名称：void TIM8_OutputCompare_CH2(u16 freq,u16 pulse_num,u16 direction)
*输入参数：频率 脉冲数  方向
*输出参数：空
*功能：输出比较翻转方式输出脉冲
*作者：By Liu
*日期：2020-11-17
频率，是单位时间内完成周期性变化的次数。,比如你一秒钟眨眼10次，频率就是10Hz。
再比如晶振振频率1MHZ,它每秒振动就是1M次。所以步进电机速度n=60f/400（转每分）
******************************************************************************/

void TIM8_OutputCompare_CH2(u16 freq, u16 pulse_num, u16 direction)
{
	TIM8_CH2_Pulse_Set = pulse_num; //设置脉冲个数
	TIM8_CH2_Pulse_Count = 0;	 //中断中脉冲计数个数清零
	/*ARR表示需要的计数个数  因为时基频率是2M（时基改变的话公式要改）    周期=1/freq=计数一次的时间*计数个数=（1/2000000）*arr*/
	TIM8_CH2_ARR = 2000000 / freq;      //计数个数  中断中使用
	TIM8_CCR2 = 50 * TIM8_CH2_ARR / 100; //参数  中断中使用  占空比*周期=占空比计数个数
	TIM_SetCounter(TIM8, 0); //清零ARR的值
	TIM_CCxCmd(TIM8, TIM_Channel_2, TIM_CCx_Enable);
	TIM_ITConfig(TIM8, TIM_IT_CC2, ENABLE ); //开启定时器6的更新中断
	//  TIM_Cmd(TIM8, ENABLE);
	fsmc_sram_test_write(direction, 0x00000);   //写方向
	while ((TIM8->CCER & 0x0010) == 0x0010);
}

void TIM8_OutputCompare_CH3(u16 freq, u16 pulse_num, u16 direction)
{
	TIM8_CH3_Pulse_Set = pulse_num; //设置脉冲个数
	TIM8_CH3_Pulse_Count = 0;	 //中断中脉冲计数个数清零
	/*ARR表示需要的计数个数  因为时基频率是2M（时基改变的话公式要改）    周期=1/freq=计数一次的时间*计数个数=（1/2000000）*arr*/
	TIM8_CH3_ARR = 2000000 / freq;           //计数个数  中断中使用
	TIM8_CCR3 = 50 * TIM8_CH3_ARR / 100; //参数  中断中使用  占空比*周期=占空比计数个数
	TIM_SetCounter(TIM8, 0); //清零ARR的值
	TIM_CCxCmd(TIM8, TIM_Channel_3, TIM_CCx_Enable);
	TIM_ITConfig(TIM8, TIM_IT_CC3, ENABLE ); //开启定时器6的更新中断
	// TIM_Cmd(TIM8, ENABLE);
	fsmc_sram_test_write(direction, 0x00000);   //写方向
	while ((TIM8->CCER & 0x0100) == 0x0100);
}

void TIM8_OutputCompare_CH4(u16 freq, u16 pulse_num, u16 direction)
{
	TIM8_CH4_Pulse_Set = pulse_num; //设置脉冲个数
	TIM8_CH4_Pulse_Count = 0;	 //中断中脉冲计数个数清零
	/*ARR表示需要的计数个数  因为时基频率是2M（时基改变的话公式要改）    周期=1/freq=计数一次的时间*计数个数=（1/2000000）*arr*/
	TIM8_CH4_ARR = 2000000 / freq;           //计数个数  中断中使用
	TIM8_CCR4 = 50 * TIM8_CH4_ARR / 100; //参数  中断中使用  占空比*周期=占空比计数个数
	TIM_SetCounter(TIM8, 0); //清零ARR的值
	TIM_CCxCmd(TIM8, TIM_Channel_4, TIM_CCx_Enable);
	TIM_ITConfig(TIM8, TIM_IT_CC4, ENABLE ); //开启定时器6的更新中断
	TIM_Cmd(TIM8, ENABLE);
	fsmc_sram_test_write(direction, 0x00000);   //写方向
	while ((TIM8->CCER & 0x1000) == 0x1000);
}

void TIM8_CC_IRQHandler(void)
{
  	static s32 rest = 0;  //余数
	static u8 a = 0 ;
	static u8 i = 0;
	//static u16 capture = 0;
        
	u16 iNew_Step_Delay; //下一步的C值
	//u32 iStep_Count = 0; //步数计数

	if (TIM_GetITStatus(TIM8, TIM_IT_CC1) != RESET) //TIM8 CH1通道中断
	{
		TIM_ClearITPendingBit(TIM8, TIM_IT_CC1);
		TIM_SetCompare1(TIM8,  srd.step_delay);
		TIM_SetAutoreload(TIM8, srd.step_delay); //把上一次计算的值写进去
		if (srd.run_state)
		{
			if (GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_6))
			{
				GPIO_ResetBits(GPIOC, GPIO_Pin_6);
			}
			else
			{
				GPIO_SetBits(GPIOC, GPIO_Pin_6);
			}
		}       //反转
		i++;   //反转两次即成一个脉冲

		if (i == 2)
		{
			i = 0;
			switch (srd.run_state)
			{
				case STOP :     //当前状态   ：停止
					if (srd.step_delay <= 3500)
					{
						srd.accel_count--;
						iNew_Step_Delay = srd.step_delay + (((2 * (long)srd.step_delay) + rest) / (4 * srd.accel_count + 1));
						rest = ((2 * (long)srd.step_delay) + rest) % (4 * srd.accel_count + 1);
					}
					else
					{
						//iStep_Count = 0; //步数清零
						rest = 0;       //余数清零
						TIM_ITConfig(TIM8, TIM_IT_CC1, DISABLE);
						TIM_CCxCmd(TIM8, TIM_Channel_1, TIM_CCx_Disable);
						// TIM_Cmd(TIM8, DISABLE);  //时钟失能
						MotionStatus = 0;
					}
					// 运动状态置0
					break;
				case ACCEL:   //当前状态   ：加速
					if (srd.step_delay >= 250)
					{
						srd.accel_count++;
						//计算下一次的C值
						// iNew_Step_Delay = srd.step_delay - (((2 * (long)srd.step_delay) + rest)/(4 * srd.accel_count + 1));
						iNew_Step_Delay = (srd.step_delay * 100 - (((2 * (long)srd.step_delay) + rest) * 100 / (4 * srd.accel_count + 1))) / 100;
						//计算下一次的余数
						rest = ((2 * (long)srd.step_delay) + rest) % (4 * srd.accel_count + 1);
						iLast_Accel_Delay = iNew_Step_Delay;
						srd.accel_count++;
						if (iNew_Step_Delay <= srd.min_delay) //下一次的C小于匀速C时，证明超速了
						{
							iLast_Accel_Delay = iNew_Step_Delay;
							iNew_Step_Delay = srd.min_delay;
							rest = 0;
							srd.run_state = RUN;
							MotionStatus = 1;       //  运动
						}
					}
					else if (srd.step_delay >= 200 )
					{
						a++;//重复四次
						iNew_Step_Delay = iLast_Accel_Delay;
						if (a == 2)
						{
							srd.accel_count++;
							a = 0;
							iNew_Step_Delay = (srd.step_delay * 100 - (((2 * (long)srd.step_delay) + rest) * 100 / (4 * srd.accel_count + 1))) / 100;
							//计算下一次的余数
							rest = ((2 * (long)srd.step_delay) + rest) % (4 * srd.accel_count + 1);
							iLast_Accel_Delay = iNew_Step_Delay;

							if (iNew_Step_Delay <= srd.min_delay) //下一次的C小于匀速C时，证明超速了
							{
								iLast_Accel_Delay = iNew_Step_Delay;
								iNew_Step_Delay = srd.min_delay;
								rest = 0;
								srd.run_state = RUN;
								MotionStatus = 1;       //  运动
							}
						}
					}
					else
					{

						a++;//重复四次

						iNew_Step_Delay = iLast_Accel_Delay;
						if (a == 4)
						{
							srd.accel_count++;
							a = 0;
							iNew_Step_Delay = (srd.step_delay * 100 - (((2 * (long)srd.step_delay) + rest) * 100 / (4 * srd.accel_count + 1))) / 100;
							//计算下一次的余数
							rest = ((2 * (long)srd.step_delay) + rest) % (4 * srd.accel_count + 1);
							iLast_Accel_Delay = iNew_Step_Delay;

							if (iNew_Step_Delay <= srd.min_delay) //下一次的C小于匀速C时，证明超速了
							{
								iLast_Accel_Delay = iNew_Step_Delay;
								iNew_Step_Delay = srd.min_delay;
								rest = 0;
								srd.run_state = RUN;
								MotionStatus = 1;       //  运动
							}
						}
					}
					break;
				case DECEL :     //当前状态   ：减速
					srd.accel_count--;
					iNew_Step_Delay = srd.step_delay + (((2 * (long)srd.step_delay) + rest) / (4 * srd.accel_count + 1));
					rest = ((2 * (long)srd.step_delay) + rest) % (4 * srd.accel_count + 1);
					if (iNew_Step_Delay >= srd.min_delay) //下一次的C大于匀速C时，证明超过了目标速度了
					{
						iLast_Accel_Delay = iNew_Step_Delay;
						iNew_Step_Delay = srd.min_delay;
						rest = 0;
						srd.run_state = RUN;
					}
					MotionStatus = 1;       //  运动
					break;

				case RUN :     //当前状态   ：匀速
					iNew_Step_Delay = iLast_Accel_Delay;
					MotionStatus = 1;       //  运动
					break;
			}
			srd.step_delay = iNew_Step_Delay;
			iNow_Delay   =   iNew_Step_Delay;
		}
	}

	/**************************CH2的中断******************************/
	if (TIM_GetITStatus(TIM8, TIM_IT_CC2) != RESET) //TIM8 CH2通道中断
	{
		TIM8_CH2_Flag = !TIM8_CH2_Flag;
		if (TIM8_CH2_Flag == 1)
		{
			TIM_SetCompare2(TIM8, TIM_GetCapture2(TIM8) + TIM8_CCR2); //当前计数器值+占空比
			PCout(7) = 1;	//PC7=1
		}
		else
		{
			TIM_SetCompare2(TIM8, TIM_GetCapture2(TIM8) + TIM8_CH2_ARR - TIM8_CCR2); //当前计数器值+设置的周期计数值-占空比
			PCout(7) = 0; //PC7=0
			if (TIM8_CH2_Pulse_Set != 0)
			{
				TIM8_CH2_Pulse_Count++;//脉冲个数加一
				if (TIM8_CH2_Pulse_Count >= TIM8_CH2_Pulse_Set)
				{
					TIM_ITConfig(TIM8, TIM_IT_CC2, DISABLE ); //开启定时器6的更新中断
					TIM8_CH2_Pulse_Count = 0;
				}
			}
			else
			{
				if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) != 1)
				{
					TIM_ITConfig(TIM8, TIM_IT_CC2, DISABLE ); //开启定时器6的更新中断
				}


			}
		}
		TIM_ClearITPendingBit(TIM8, TIM_IT_CC2);
	}

	/**************************CH3的中断******************************/
	if (TIM_GetITStatus(TIM8, TIM_IT_CC3) != RESET) //TIM8 CH2通道中断
	{
		TIM8_CH3_Flag = !TIM8_CH3_Flag;
		if (TIM8_CH3_Flag == 1)
		{
			TIM_SetCompare3(TIM8, TIM_GetCapture3(TIM8) + TIM8_CCR3); //当前计数器值+占空比
			PCout(8) = 1;	//PC7=1
		}
		else
		{
			TIM_SetCompare3(TIM8, TIM_GetCapture3(TIM8) + TIM8_CH3_ARR - TIM8_CCR3); //当前计数器值+设置的周期计数值-占空比
			PCout(8) = 0; //PC7=0
			if (TIM8_CH3_Pulse_Set != 0)
			{
				TIM8_CH3_Pulse_Count++;//脉冲个数加一
				if (TIM8_CH3_Pulse_Count >= TIM8_CH3_Pulse_Set)
				{
					// TIM_CCxCmd(TIM8,TIM_Channel_3,TIM_CCx_Disable);
					TIM_ITConfig(TIM8, TIM_IT_CC3, DISABLE ); //开启定时器6的更新中断
					TIM8_CH3_Pulse_Count = 0;
				}
			}
			else
			{
				if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) != 1)
				{
					TIM_ITConfig(TIM8, TIM_IT_CC3, DISABLE ); //开启定时器6的更新中断
				}
			}
		}
		TIM_ClearITPendingBit(TIM8, TIM_IT_CC3);
	}

	/**************************CH4的中断******************************/
	if (TIM_GetITStatus(TIM8, TIM_IT_CC4) != RESET) //TIM8 CH2通道中断
	{
		TIM8_CH4_Flag = !TIM8_CH4_Flag;
		if (TIM8_CH4_Flag == 1)
		{
			TIM_SetCompare4(TIM8, TIM_GetCapture4(TIM8) + TIM8_CCR4); //当前计数器值+占空比
			PCout(9) = 1;	//PC7=1
		}
		else
		{
			TIM_SetCompare4(TIM8, TIM_GetCapture4(TIM8) + TIM8_CH4_ARR - TIM8_CCR4); //当前计数器值+设置的周期计数值-占空比
			PCout(9) = 0; //PC7=0
			if (TIM8_CH4_Pulse_Set != 0)
			{
				TIM8_CH4_Pulse_Count++;//脉冲个数加一
				if (TIM8_CH4_Pulse_Count >= TIM8_CH4_Pulse_Set)
				{
					// TIM_CCxCmd(TIM8,TIM_Channel_3,TIM_CCx_Disable);
					TIM_ITConfig(TIM8, TIM_IT_CC4, DISABLE ); //开启定时器6的更新中断
					TIM8_CH4_Pulse_Count = 0;
				}
			}
			else
			{
				if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) != 1)
				{
					TIM_ITConfig(TIM8, TIM_IT_CC4, DISABLE ); //开启定时器6的更新中断
				}
			}
		}
		TIM_ClearITPendingBit(TIM8, TIM_IT_CC4);
	}
}


/*********************************函数定义*************************************
*函数名称：void TIM4_Init(u16 arr,u16 psc)
*输入参数：arr：自动重装值  psc：时钟预分频数
*输出参数：空
*功能：步进电机定时器初始化
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//void TIM4_Init(u16 arr, u16 psc) //PB6  2022.03.03
//{
//	GPIO_InitTypeDef GPIO_InitStruct;
//	TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct;
//	TIM_OCInitTypeDef  TIM_OCInitStructure;
//	NVIC_InitTypeDef NVIC_InitStructure;
//
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
//
//	/*初始化GPIO*/
//	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9; //TIM4_CH3是PB8  TIM4_CH4是PB9
//	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
//	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOB, &GPIO_InitStruct);
//
//	/*初始化定时器基本功能*/
//	TIM_TimeBaseInitStruct.TIM_ClockDivision = 0; //时钟分频：基本定时器无此功能
//	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up; //向上计数
//	TIM_TimeBaseInitStruct.TIM_Period = arr; //定时器周期：设置自动重装载寄存器的值
//	TIM_TimeBaseInitStruct.TIM_Prescaler = psc; //预分频器：时钟（72MHZ）经过预分频器是定时器时钟
//	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStruct);
//
//	/*初始化PWM相关参数*/
//	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_Toggle;
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;
//	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;   //有效电平为高电平
//	TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCPolarity_High;
//	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Set;//无用
//	TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCIdleState_Reset;//无用
//
//
//	TIM_OCInitStructure.TIM_Pulse = 0; //输出比较值  占空比
//	TIM_OC3Init(TIM4, &TIM_OCInitStructure);
//	TIM_OC3PreloadConfig(TIM4, TIM_OCPreload_Disable);//关闭预转载
//
//	TIM_OCInitStructure.TIM_Pulse = 200; //输出比较值  占空比
//	TIM_OC4Init(TIM4, &TIM_OCInitStructure);
//	TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Disable);//关闭预转载
//
//	TIM_CCxCmd(TIM4, TIM_Channel_3, TIM_CCx_Disable);
//	TIM_CCxCmd(TIM4, TIM_Channel_4, TIM_CCx_Disable);
//
//	/*定时器中断优先级设置*/
//	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;  //从优先级3级
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
//	NVIC_Init(&NVIC_InitStructure);  //初
//	TIM_ClearITPendingBit(TIM4, TIM_IT_CC3 | TIM_IT_CC4); //先清除标志位
//	TIM_ITConfig(TIM4, TIM_IT_CC3 | TIM_IT_CC4, DISABLE ); //开启比较中断
//	TIM_Cmd(TIM4, ENABLE);  //初始化不开启定时器
//}

/*TIM4_CH3的变量*/
u8  TIM4_CH3_Flag;
u32 TIM4_CH3_Pulse_Set  = 0; //脉冲设置的个数
u32 TIM4_CH3_Pulse_Count = 0; //脉冲计数的个数
u16 TIM4_CH3_ARR;
u16 TIM4_CCR3;
/*TIM4_CH4的变量*/
u8  TIM4_CH4_Flag;
u32 TIM4_CH4_Pulse_Set  = 0; //脉冲设置的个数
u32 TIM4_CH4_Pulse_Count = 0; //脉冲计数的个数
u16 TIM4_CH4_ARR;
u16 TIM4_CCR4;


void TIM4_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM4, TIM_IT_CC3) != RESET)
	{
		TIM4_CH3_Flag = !TIM4_CH3_Flag;
		if (TIM4_CH3_Flag == 1)
		{
			TIM_SetCompare3(TIM4, TIM_GetCapture3(TIM4) + TIM4_CCR3); //当前计数器值+占空比
			PBout(8) = 1;
		}
		else
		{
			TIM_SetCompare3(TIM4, TIM_GetCapture3(TIM4) + TIM4_CH3_ARR - TIM4_CCR3); //当前计数器值+设置的周期计数值-占空比
			PBout(8) = 0;
			if (TIM4_CH3_Pulse_Set != 0)
			{
				TIM4_CH3_Pulse_Count++;//脉冲个数加一
				if (TIM4_CH3_Pulse_Count >= TIM4_CH3_Pulse_Set)
				{
					TIM_ITConfig(TIM4, TIM_IT_CC3, DISABLE );
					TIM_CCxCmd(TIM4, TIM_Channel_3, TIM_CCx_Disable);
					PBout(8) = 0;
				}
			}
			else
			{
				if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) != 1)
				{
					TIM_ITConfig(TIM4, TIM_IT_CC3, DISABLE ); //开启定时器6的更新中断
					TIM_CCxCmd(TIM4, TIM_Channel_3, TIM_CCx_Disable);
				}
			}
		}
		TIM_ClearITPendingBit(TIM4, TIM_IT_CC3);
	}

	if (TIM_GetITStatus(TIM4, TIM_IT_CC4) != RESET)
	{
		TIM4_CH4_Flag = !TIM4_CH4_Flag;
		if (TIM4_CH4_Flag == 1)
		{
			TIM_SetCompare4(TIM4, TIM_GetCapture4(TIM4) + TIM4_CCR4); //当前计数器值+占空比
			PBout(9) = 1;
		}
		else
		{
			TIM_SetCompare4(TIM4, TIM_GetCapture4(TIM4) + TIM4_CH4_ARR - TIM4_CCR4); //当前计数器值+设置的周期计数值-占空比
			PBout(9) = 0;
			if (TIM4_CH4_Pulse_Set != 0)
			{
				TIM4_CH4_Pulse_Count++;//脉冲个数加一
				if (TIM4_CH4_Pulse_Count >= TIM4_CH4_Pulse_Set)
				{
					TIM_ITConfig(TIM4, TIM_IT_CC4, DISABLE );
					TIM_CCxCmd(TIM4, TIM_Channel_4, TIM_CCx_Disable);
					TIM4_CH4_Pulse_Count = 0;
				}
			}
			else
			{
				if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) != 1)
				{
					TIM_ITConfig(TIM4, TIM_IT_CC4, DISABLE ); //开启定时器6的更新中断
					TIM_CCxCmd(TIM4, TIM_Channel_4, TIM_CCx_Disable);
				}
			}
		}
		TIM_ClearITPendingBit(TIM4, TIM_IT_CC4);
	}

}

void TIM4_OutputCompare_CH3(u16 freq, u16 pulse_num, u16 direction)
{
	TIM4_CH3_Pulse_Set = pulse_num; //设置脉冲个数
	TIM4_CH3_Pulse_Count = 0;	 //中断中脉冲计数个数清零
	TIM4_CH3_ARR = 2000000 / freq;; //计数个数  中断中使用
	TIM4_CCR3 = 50 * TIM4_CH3_ARR / 100; //参数  中断中使用  占空比*周期=占空比计数个数
	TIM_SetCounter(TIM4, 0); //清零ARR的值
	TIM_CCxCmd(TIM4, TIM_Channel_3, TIM_CCx_Enable);
	TIM_ITConfig(TIM4, TIM_IT_CC3, ENABLE );
	fsmc_sram_test_write(direction, 0x00000);
	while ((TIM4->CCER & 0x0100) == 0x0100); //判断定时器4的通道3是否关闭 关闭的话此寄存器为0 跳出此句程序
}

/*方向上电都是1,所以上电复位方向应该为0
void TIM4_OutputCompare_CH3(u16 freq,u16 pulse_num,u16 diection)
{
    u16 cycle;
    TIM4_CH3_Pulse_Set=pulse_num; //设置脉冲个数
    TIM4_CH3_Pulse_Count=0;	  //中断中脉冲计数个数清零
    TIM4_CH3_ARR=2000000/freq;;//计数个数  中断中使用
    TIM4_CCR3=50*TIM4_CH3_ARR/100;   //参数  中断中使用  占空比*周期=占空比计数个数
    TIM_SetCounter(TIM4, 0); //清零ARR的值
    TIM_CCxCmd(TIM4,TIM_Channel_3,TIM_CCx_Enable);
    TIM_Cmd(TIM4, ENABLE);

    fsmc_sram_test_write(diection,0x00000);  diection为16位，只需要用最低位即可
    当direction=1即0x0001  当direction=0即0x0000  所以cpld中只需要取出DATA（0）

    while((TIM4->CCER & 0x0100)==0x0100);//判断定时器4的通道3是否关闭 关闭的话此寄存器为0 跳出此句程序
}

fsmc_sram_test_write(0x00,0x00000);
STEP_MOTOR_DIR_1_F<=DATA(0);
STEP_MOTOR_DIR_2_F<=DATA(0);
STEP_MOTOR_DIR_3_F<=DATA(0);
STEP_MOTOR_DIR_4_F<=DATA(0);
STEP_MOTOR_DIR_5_F<=DATA(0);
STEP_MOTOR_DIR_6_F<=DATA(0);
*/
void TIM4_OutputCompare_CH4(u16 freq, u16 pulse_num, u16 direction)
{

	TIM4_CH4_Pulse_Set = pulse_num; //设置脉冲个数
	TIM4_CH4_Pulse_Count = 0;	 //中断中脉冲计数个数清零
	TIM4_CH4_ARR = 2000000 / freq;; //计数个数  中断中使用
	TIM4_CCR4 = 50 * TIM4_CH4_ARR / 100; //参数  中断中使用  占空比*周期=占空比计数个数
	TIM_SetCounter(TIM4, 0); //清零ARR的值
	TIM_CCxCmd(TIM4, TIM_Channel_4, TIM_CCx_Enable);
	TIM_ITConfig(TIM4, TIM_IT_CC4, ENABLE );
	fsmc_sram_test_write(direction, 0x00000);
	while ((TIM4->CCER & 0x1000) == 0x1000);
}


/*********************************函数定义*************************************
*函数名称：void TIM6_Init(u16 arr,u16 psc)
*输入参数：无
*输出参数：空
*功能：伺服测速定时器
*作者：By Liu
*日期：2020-11-17
******************************************************************************/

void TIM6_Init(void)  //测速定时器 1ms
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE); //时钟使能

	TIM_TimeBaseStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_Period = 9999; //计数10000个   10ms
	TIM_TimeBaseStructure.TIM_Prescaler = 71; //72/72=1MHZ
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM6, &TIM_TimeBaseStructure);//定时器每1ms进一次中断
	TIM_Cmd(TIM6, ENABLE);

	/*定时器中断优先级设置*/
	NVIC_InitStructure.NVIC_IRQChannel = TIM6_IRQn;  //TIM6中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0; //从优先级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器

	TIM_ClearITPendingBit(TIM6, TIM_IT_Update);//先清除标志位
	TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE ); //开启定时器6的更新中断
}


static u16 iNum_pluse = 0;

void TIM6_IRQHandler(void)
{
	static u8 cnt;
	float speed_sifu;
	if (TIM_GetITStatus(TIM6, TIM_IT_Update) != RESET)  //10ms进入一次中断
	{
		cnt++;
		if (cnt == 50) //每500ms进入一次
		{
			cnt = 0;
			speed_sifu = iNum_pluse * 120.0 / 156.0;
			MotorFollow(100, 100, speed_sifu);
			iNum_pluse = 0;
		}
		TIM_ClearITPendingBit(TIM6, TIM_IT_Update  );  //清除TIMx更新中断标志
	}

}
void All_Tim_init(void)
{
	TIM8_Init();
	TIM4_Init(65535, 35);
	TIM6_Init();
	TIM3_Int_Init(9, 7199);
}

void TIM3_Int_Init(u16 arr, u16 psc)
{
	/*定时器初始化*/
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1; //时钟分频：基本定时器无此功能
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up; //向上计数
	TIM_TimeBaseInitStruct.TIM_Period = arr; //定时器周期：设置自动重装载寄存器的值499
	TIM_TimeBaseInitStruct.TIM_Prescaler = psc; //预分频器：时钟（72MHZ）经过预分频器是定时器时钟7199
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStruct);

	/*定时器使能*/
	TIM_Cmd(TIM3, ENABLE); //定时器3 通用定时器


	/*使能定时器中断*/
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);

	/*定时器中断优先级设置*/
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;  //TIM3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器

}

/*定时器中断优先于串口中断*/

void TIM3_IRQHandler(void)  //TIM3_Int_Init(9,7199)，设置每1ms进入一次中断
{
	if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET) //----------------检查中断源是否为TIM3
	{
		TIM_ClearITPendingBit(TIM3, TIM_IT_Update);//------------------清除TIM3中断

		UartRxMonitor(1); //监视串口 帧与帧之间的数据传输>=3.5个字符时间将From_flag标志位置1，表示传输完成
	}
}


//void Controler_StepClock_Init(void)  //此定时器等板子改完换成其他定时器   步进时钟模式的初始化函数
//{
//    GPIO_InitTypeDef GPIO_InitStruct;
//    TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct;
//    TIM_OCInitTypeDef TIM_OCInitStruct;
//
//    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
//
//    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6; //TIM_CH1是PB6 TIM4_CH3是PB8  TIM4_CH4是PB9
//    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
//    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
//    GPIO_Init(GPIOB,&GPIO_InitStruct);
//
//    TIM_TimeBaseInitStruct.TIM_ClockDivision         =    TIM_CKD_DIV1;
//    TIM_TimeBaseInitStruct.TIM_Period                =    0;                     /*ARR的值为0*/
//    TIM_TimeBaseInitStruct.TIM_CounterMode           =    TIM_CounterMode_Up;    /*向上计数模式*/
//    TIM_TimeBaseInitStruct.TIM_Prescaler             =    71;                    /*PSC为64*/
//    TIM_TimeBaseInitStruct.TIM_RepetitionCounter     =    0;                     /*重复计数为0*/
//    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStruct);
//
//
//
//    TIM_OCInitStruct.TIM_OCIdleState       =    TIM_OCNIdleState_Set ;    /*空闲时间为高*/
//    TIM_OCInitStruct.TIM_OCMode            =    TIM_OCMode_PWM1;          /*PWM1模式*/
//    TIM_OCInitStruct.TIM_OCNIdleState      =    TIM_OCNIdleState_Reset;   /*互补输出空闲时为低*/
//    TIM_OCInitStruct.TIM_OCNPolarity       =    TIM_OCPolarity_High;      /*将有效电平设置为高*/
//    TIM_OCInitStruct.TIM_OCPolarity        =    TIM_OCPolarity_High;      /*将有效电平设置为高*/
//    TIM_OCInitStruct.TIM_OutputNState      =    TIM_OutputNState_Disable;   /*互不输出使能*/
//    TIM_OCInitStruct.TIM_OutputState       =    TIM_OutputState_Enable;     /*输出使能*/
//    TIM_OCInitStruct.TIM_Pulse             =    0;                        /*占空比设置*/
//
//    TIM_OC1Init(TIM4, &TIM_OCInitStruct);
//
//    TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable);
//    TIM_Cmd(TIM4,ENABLE);
//}
void TIM5_Init(u16 arr, u16 psc)
{
  

	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA , ENABLE);

        TIM_DeInit(TIM5);
        
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	RCC_APB1PeriphClockCmd( RCC_APB1Periph_TIM5, ENABLE);

	TIM_TimeBaseInitStruct.TIM_ClockDivision     =  0 ;
	TIM_TimeBaseInitStruct.TIM_Prescaler         =  psc;
	TIM_TimeBaseInitStruct.TIM_Period            =  arr;
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter =  0 ;
	TIM_TimeBaseInit(TIM5, &TIM_TimeBaseInitStruct);

	TIM_OCInitStructure.TIM_OCIdleState   = TIM_OCIdleState_Reset;
	TIM_OCInitStructure.TIM_OCNIdleState  = TIM_OCNIdleState_Reset;
	TIM_OCInitStructure.TIM_OCMode        = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity    = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OCNPolarity   = TIM_OCNPolarity_High;
	TIM_OCInitStructure.TIM_OutputNState  = TIM_OutputNState_Disable;
	TIM_OCInitStructure.TIM_OutputState   = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse         = arr / 2;
	TIM_OC2Init(TIM5, &TIM_OCInitStructure);

	TIM_OC2PreloadConfig(TIM5, TIM_OCPreload_Enable);
	TIM_Cmd(TIM5, DISABLE);    //配置完成时，不让输出波形
        
	TIM_ITConfig(TIM5, TIM_IT_Update, DISABLE); //更新中断失能

	NVIC_InitTypeDef  NVIC_InitStructure;

	NVIC_InitStructure.NVIC_IRQChannel = TIM5_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}
