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
*日   期：2020-10-17
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/

#include "exti.h"
#include "main.h"
#include "DeviceCtrl.h"
#include "powerstep.h"
#include "powerstep_target.h"
#include "ToeTechnology.h"
#include "CanWork.h"
#include "fsmc.h"
extern unsigned int iSewSingCheck; // 缝头机探头检测时间
extern unsigned int iSewSingSpeed; // 缝头机速度

u16 m = 0, p = 0;

/*********************************函数定义*************************************
*函数名称：void Exti_GPIO_Init(void)
*输入参数：空
*输出参数：空
*功能：外部中断相关测试IO初始化
*作者：By Liu
*日期：2020-11-20
******************************************************************************/
void Exti_GPIO_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD | RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//2022.9.17 GPIO_Mode_IN_FLOATING; //脉冲信号  无信号时候为高电平 来一个圈信号是来一个低电平  所以设置IO引脚默认设为高点平 即上拉模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_10MHz;//2022.9.17  GPIO_Speed_50MHz;

	GPIO_Init(GPIOD, &GPIO_InitStruct);
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; // 2022.05.12
	GPIO_Init(GPIOC, &GPIO_InitStruct);
	/*
		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP; //脉冲信号  无信号时候为高电平 来一个圈信号是来一个低电平  所以设置IO引脚默认设为高点平 即上拉模式
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;

		GPIO_Init(GPIOB, &GPIO_InitStruct);

		GPIO_SetBits(GPIOB, GPIO_Pin_7);
	*/
}

/*********************************函数定义*************************************
*函数名称：void Exti_CIR_Need_Init(void)
*输入参数：空
*输出参数：空
*功能：外部中断相关测试IO初始化
*作者：By Liu
*日期：2020-11-20
******************************************************************************/
void Exti_CIR_Need_Init(void)
{
	EXTI_InitTypeDef  EXTI_InitStruct;
	NVIC_InitTypeDef NVIC_InitStructure;

    //缝头探头信号  缝盘电机配合
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOD, GPIO_PinSource9);
	EXTI_InitStruct.EXTI_Line = EXTI_Line9; //外部中断通道4
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising_Falling; //2022.4.14 EXTI_Trigger_Rising; //下降沿触发---初步预设为从有信号到无信号
	EXTI_Init(&EXTI_InitStruct);
	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;   //外部中断4通道中断EXTI4_IRQn      缝头探头信号  缝盘电机配合
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0;     //2022.9.15   2
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
    
	//通道3停止按钮  急停按钮 自锁
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource10);
	EXTI_InitStruct.EXTI_Line = EXTI_Line10; //外部中断通道3
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising_Falling; //2022.4.14 EXTI_Trigger_Rising; //下降沿触发---初步预设为从有信号到无信号
	EXTI_Init(&EXTI_InitStruct);


	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;   //外部中断3通道中断 EXTI3_IRQn   急停按钮  
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	//通道2  运行按钮
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource11);
	EXTI_InitStruct.EXTI_Line = EXTI_Line11; //外部中断通道2
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising_Falling; //OA OB  平时为低电平  来信号的时候为高 所以需要检测上升沿
	EXTI_Init(&EXTI_InitStruct);

	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;   //外部中断2通道中断EXTI2_IRQn
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x03;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);



}

u8 s_CheckStatePro;     // 2022.9.13
u8 s_SewPinRunPro;     // 2023.12.20  缝齿电机可以转
s32 NextPos;//下一步的位置 2022.9.13
s16 EncShouldback, EncRealback; //编码器应收值，与实际值
s16 EncShould1, EncReal1;
u32 BsyCount,BsyCount1,BsyCount2;
/*********************************函数定义*************************************
*函数名称：void EXTI0_IRQHandler(void)
*输入参数：空
*输出参数：空
*功能：外部中断2处理函数
*作者：By Liu
*日期：2020-11-20
******************************************************************************/

//PA2 下降沿  缝齿电机运动
void EXTI9_5_IRQHandler(void)
{
	static s16 EncShould, EncReal; //编码器应收值，与实际值
	//static s16 EncShould2, EncReal2; //编码器应收值，与实际值   2022.03.19
	static s8 Enc_Real_Dec;  //编码器误差值
	u32 SewingSpd; //缝头机速度 单位rpm
//	s32 NextPos;//下一步的位置
	bool value;//2022.9.17
//	EXTI_ClearITPendingBit(EXTI_Line9);  //清除中断标志位

	// if(s_StepTecMode!=MachTecAction)  //2023.6.23  只有 缝头综合工艺动作的时候才执行
    //2024.12.4  缝头断线，要是有缝前的话，会不计数
	if(((s_SewBigStep >3)&&(s_SewingMode!=BeforeSewing))||(s_SewPinRunPro==0))      //2023.12.20  手摇不动，停机时候 
	{
           
		EXTI_ClearITPendingBit(EXTI_Line9);  //清除中断标志位
		return ;

	}
	//上升沿转缝盘
	if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x01)
	{

//
		Delayms(3);    //2023.4.18   20 改为 2
		if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x01)
		{
           iSewSingCheck=0;//2025.8.9
			//缝前
			//s_SewingMode == 0x01 时要求缝盘不能动
			if ((s_SewingMode == BeforeSewing))
			{
				s_CheckStatePro=0;//2022.9.13

//           SewPlateMovePos=SewTeoFileContext.SewTeoParam.iSewFirstNdl;//2022.9.14
//           Get_Encoder_Single(SewPlateMotor); //读取实际收到的值    2022.9.14

				//当前针数 < 缝前针  ----空转计数器加++
				if (s_SewNeedleCount < SewTeoFileContext.SewTeoParam.iSewFrontNdl )
				{
					s_SewNeedleCount++ ;
				}
				else
				{
                   //2025.8.9 缝前空缝 张力线断时候 38 39恢复，不要清标准位
                   if(s_SewBigStep<24) 
                   { 
                      s_SewingMode = NoSewing;   //置成停止标志
                   }
					MotorControl_CmdHardStop(SewingMotor); //缝头电机停止
                    s_SewPinRunPro=0;//2023.12.30
					s_SewNeedleCount = 0 ; //针数计数器清零 以备下次使用
                    
                    
                    

					//   s_SewingMode = IsSewing;
					//   MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
				}
			}
			//缝中
			//s_SewingMode == 2时要求缝盘一起转
			if ( s_SewingMode == IsSewing )
			{
				// 当前针数 <   + 机器针/2 + 附加针  ----未封完
				if (s_SewNeedleCount < ( SewingNeedleNum)) //SewTeoFileContext.SewTeoParam.iSewFrontNdl +
				{
					//计算下次的位置数据
					//NextPos = PulseNum * (s_SewNeedleCount   + 1)  / SewingNeedleNum + SewTeoFileContext.SewTeoParam.iSewFirstNdl;  //计算缝盘电机需要移动的位置

					NextPos = PulseNum * (s_SewNeedleCount)  / SewingNeedleNum + iSewFirst0Pos; //2022.4.22             //2025.6.19 第一次进来不动，应该移到后面去就可以了，有空再测
					//下次需要转动的步数 = 下次的位置 - 当前位置
					SewPlateMoveSteps = (u16)(NextPos - SewPlateMovePos);//用于检测马达是否到位


					//下次的位置
					SewPlateMovePos = NextPos;
                    

					//设置缝齿电机的速度参数
//				SewingSpd = Speed_Par_to_rmin( MotorControl_GetParam(SewingMotor, Powerstep01_2_SPEED)); //获取缝头电机的速度
//                if(SewingSpd<200)  //2022.9.16
//               {
//                   SewingSpd=200;
//                 }
//2022.9.17				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(3 * SewingSpd));  //缝齿电机的速度值 = 3 * 缝头电机
//2022.9.17                MotorControl_WaitWhileActive(SewPlateMotor); //2022.9.17
					//电机转动指令(因为正常工作方向是负方向转动，所以位置取负)

					CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
					value = MotorControl_IsDeviceBusy(SewPlateMotor);
					CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能
					if (value == TRUE)
					{
						BsyCount=OS_TimeMS;
					}
					else
					{
						BsyCount1=OS_TimeMS;
					}
					if(WorkInfo.cSewNNum==0)  //2022.11.25
					{
						MotorControl_CmdGoTo(SewPlateMotor, NextPos);

						s_CheckStatePro=1;//2022.9.13
					}

					//步数+1  2022.4.20  //缝头缝n针范围 前
					if (s_SewNeedleCount < (SewTeoFileContext.SewTeoParam.iSewNRange)) //2023.11.23  多一针  <=
					{
						WorkInfo.cSewNNum++;
						//缝头缝n针次数
						if (WorkInfo.cSewNNum >= SewTeoFileContext.SewTeoParam.iSewNNum)
						{
							WorkInfo.cSewNNum = 0;
							s_SewNeedleCount++;
						}
					}
					//缝头缝n针范围 后
					else if (s_SewNeedleCount > ((SewingNeedleNum - SewTeoFileContext.SewTeoParam.iSewNRange - 1))) //2023.11.23  多一针 >=
					{
						if (WorkInfo.cSewNNumSpeed == 1)
						{
							WorkInfo.cSewNNumSpeed = 0;
							if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开 2023.6.4
							{
								//2022.9.17
								MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(3 * BeforeAfterSpd));  //缝齿电机的速度值 = 3 * 缝头电机
                                
//								MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd); //
                                //2025.8.20
                                if(BeforeAfterSpd>SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd)
                                {
                                   MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
                                   iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd; // 缝头机速度		
                                }  
                                else
                                {  
                                   MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd);
                                   iSewSingSpeed=BeforeAfterSpd; // 缝头机速度			
                                }                                
                                s_SewPinRunPro=1;//2023.12.30
                                iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                                	
							}
						}
						WorkInfo.cSewNNum++;
						//缝头缝n针次数
						if (WorkInfo.cSewNNum >= SewTeoFileContext.SewTeoParam.iSewNNum)
						{
							WorkInfo.cSewNNum = 0;
							s_SewNeedleCount++;
						}
					}
					else
					{
						if(s_SewRunCount==0)
						{
							if (WorkInfo.cSewNNumSpeed == 0)
							{
								WorkInfo.cSewNNumSpeed = 1;
								if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开 2023.6.4
								{
									//2022.9.17
									MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
									MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);//快速
                                    s_SewPinRunPro=1;//2023.12.30
                                    iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                                    iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd; // 缝头机速度			
								}
							}
							s_SewNeedleCount++ ;
							WorkInfo.cSewNNum = 0;
						}
						else
						{
							WorkInfo.cSewNNum++;
							if(WorkInfo.cSewNNum>=s_SewRunCount)
							{
								if (WorkInfo.cSewNNumSpeed == 0)
								{
									WorkInfo.cSewNNumSpeed = 1;
									//2022.9.17
									if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开 2023.6.4
									{
										MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
										MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);//快速
                                        s_SewPinRunPro=1;//2023.12.30
									}
								}
								s_SewNeedleCount++ ;
								WorkInfo.cSewNNum= 0;
							}


						}

					}
				}
				//缝完了
				else
				{
					//恢复缝齿电机的速度值
					MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(500));
					//有缝后空转
					if (SewTeoFileContext.SewTeoParam.iSewAfterNdl != 0)
					{
						s_SewingMode = AfterSewing;  //置成缝后空转
						SewPlateMovePos = iSewFirst0Pos;  // 清零
						//2022.9.17
						if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开 2023.6.4
						{
							MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
							MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd); //2022.9.15
                            s_SewPinRunPro=1;//2023.12.30
                            iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                            iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd; // 缝头机速度		
						}
					}
					//没有缝后空转
					else
					{
						s_SewingMode = NoSewing;   //置成停止；
						MotorControl_CmdHardStop(SewingMotor);
                        s_SewPinRunPro=0;//2023.12.30
						SewPlateMovePos = iSewFirst0Pos;  // 清零
						s_SewNeedleCount = 0 ;
						//2023.4.18 缝齿电机速度要降低
						//恢复缝齿电机的速度值
						MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(500));

					}
				}
			}
			//缝后
			if (s_SewingMode == AfterSewing)
			{
				// 当前针数 < 缝前针 + 机器针/2 + 附加针 + 缝后针  ----未转完
				if (s_SewNeedleCount < ( SewingNeedleNum  + SewTeoFileContext.SewTeoParam.iSewAfterNdl))
				{
					//s_SewNeedleCount++;

					//2022.04.10缝后空转 缝齿继续执行几步
					//计算下次的位置数据
					//      NextPos = PulseNum * (s_SewNeedleCount   + 1)  / SewingNeedleNum + SewTeoFileContext.SewTeoParam.iSewFirstNdl;  //计算缝盘电机需要移动的位置
					//      if(SewTeoFileContext.SewTeoParam.iSewNdlWid==0)//半针

					NextPos = PulseNum + (s_SewNeedleCount - SewingNeedleNum) * PulseNumAfter / SewTeoFileContext.SewTeoParam.iSewAfterNdl + iSewFirst0Pos;



					//NextPos = PulseNum * s_SewNeedleCount  / SewingNeedleNum + SewTeoFileContext.SewTeoParam.iSewFirstNdl;  //计算缝盘电机需要移动的位置

					//下次需要转动的步数 = 下次的位置 - 当前位置
					SewPlateMoveSteps = (u16)(NextPos - SewPlateMovePos);//用于检测马达是否到位

					//下次的位置
					SewPlateMovePos = NextPos;

					//设置缝齿电机的速度参数
//2022.9.17				SewingSpd = Speed_Par_to_rmin( MotorControl_GetParam(SewingMotor, Powerstep01_2_SPEED)); //获取缝头电机的速度
//2022.9.17				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(3 * SewingSpd));  //缝齿电机的速度值 = 3 * 缝头电机  2022.9.15
//2022.9.17               MotorControl_WaitWhileActive(SewPlateMotor); //2022.9.17
					//电机转动指令(因为正常工作方向是负方向转动，所以位置取负)

					//2023.11.23  考虑缝齿电机量程，防止参数设错，掉下来
					if(NextPos<=SewTeoFileContext.SewTeoParam.iMotorRange[7])  //2023.11.24  8 -- 7
					{
						MotorControl_CmdGoTo(SewPlateMotor, NextPos);

						//步数+1
						s_SewNeedleCount++ ;
					}
					else
					{
						s_SewNeedleCount=(SewingNeedleNum  + SewTeoFileContext.SewTeoParam.iSewAfterNdl);
					}


				}
				//转完了
				else
				{
					s_SewingMode = NoSewing;   //置成停止标志
					MotorControl_CmdHardStop(SewingMotor); //缝头电机停止
                    s_SewPinRunPro=0;//2023.12.30
					s_SewNeedleCount = 0 ; //针数计数器清零 以备下次使用
					//2023.4.18 缝齿电机速度要降低
					//恢复缝齿电机的速度值
					MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(500));

					//如果是缝头停止，此时缝头已经结束应该恢复到ExtiRun状态
					if (ExtiStopState == ExtiSewingStop)
					{
						ExtiStopState = ExtiRun;  //恢复到RUN状态
						s_StepTecMode = Exti_TecModeBkp; // 将备份的状态恢复到工艺状态之中
					}
				}
			}
		}
		//2023.6.10  f05 缝头线张力 出错 报警，停车
		if(s_SewingMode!=NoSewing)   //2023.12.27
		{
           //2025.8.11 缝前，38能进来 执行，要不报错
			if((CheckSignalAction(55)==1)&&(s_SewBigStep<4))//55分头张力信号    
			{

				//  ExtiStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止
				s_SewPlateErrState = 2;         //缝头断线
				MotorControl_CmdHardStop(SewingMotor);   //缝头电机停止 （紧急停止）
                s_SewPinRunPro=0;//2023.12.30
				MotorControl_WaitWhileActive(SewingMotor);

				MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
				MotorControl_WaitWhileActive(SewingMotor);

			}
		}
		//2023.6.4
		/*
		   if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x00) //急停按键按下
		   {

			//按键按下后松开
		    if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_11) == 0x00) //按键按下松开
		    {
		         //如果是缝头阶段 --直接停缝头电机
		        if (s_SewingMode != NoSewing)
		        {
		            ExtiStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止
		            MotorControl_CmdHardStop(SewingMotor);   //缝头电机停止 （紧急停止）
		            MotorControl_WaitWhileActive(SewingMotor);

		            MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
		            MotorControl_WaitWhileActive(SewingMotor);
		        }

		     }
		   }
		  */
	}
	//下降沿检测缝盘是否到位
	if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
	{
		//如果正在缝头，再进行判断（其他三种情况不进行判断）
		if (s_SewingMode == IsSewing)
		{
			Delayms(3); //2023.4.18  10改为2
			if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
			{
                iSewSingCheck=0;//2025.8.9
				if(s_CheckStatePro==1)
				{
					s_CheckStatePro=0;
					BsyCount2=OS_TimeMS;
					/*
					EncShould =  SewPlateMoveSteps * 1000 / 400; //计算出编码器应该收到的值
					EncReal = Get_Encoder_Single(SewPlateMotor); //读取实际收到的值
					Enc_Real_Dec = EncReal - EncShould;//计算误差

					if ((Enc_Real_Dec <= -10) || (Enc_Real_Dec >= 10) ) //(Enc_Real_Dec <= -10) && (Enc_Real_Dec>= 10)  --21.9.15
					{
					  s_SewPlateErrState = 1;         //缝盘电机编码器报错
					  MotorControl_CmdHardStop(SewingMotor);
					//		EncoderErrorHandle(MOTOR_ERRORFLAG | SewPlateMotor | ((s_SewingStep - 1) << 4)); //编码器错误报错
					}
					*/
					//总误差控制 2022.02.06
					EncShould = NextPos * 1000 / SewCLK;
					EncReal = Get_Encoder(SewPlateMotor); //读取实际收到的值
					EncReal1= Get_Encoder(SewPlateMotor);
                    StepMotoRunInfo[7].iMotorBMQ=EncReal;   //2024.9.17
                    
					Enc_Real_Dec = EncReal - EncShould;//计算误差
					if ((Enc_Real_Dec <= -10) || (Enc_Real_Dec >= 10) ) //(Enc_Real_Dec <= -10) && (Enc_Real_Dec>= 10)  --21.9.15
					{
						s_SewPlateErrState = 1;         //缝盘电机编码器报错
						MotorControl_CmdHardStop(SewingMotor);
                        s_SewPinRunPro=0;//2023.12.30
						EncShouldback=EncShould;
						EncRealback=Enc_Real_Dec;
						//			EncoderErrorHandle(MOTOR_ERRORFLAG | SewPlateMotor | ((s_SewingStep - 1) << 4)); //编码器错误报错
					}

				}
                else //2025.8.10 缝头第一针多缝一次
                {
                    if ( s_SewingMode == IsSewing )    
                    {
                    
  						//缝头缝n针次数
						if ( SewTeoFileContext.SewTeoParam.iSewNNum==1)
						{
                           if(s_SewNeedleCount==0)
                           {   
							s_SewNeedleCount++;
                           }
						}    
                        else
                        {
                          if((WorkInfo.cSewNNum==0)&&(s_SewNeedleCount==0))
                          {
                             WorkInfo.cSewNNum++;
                           } 
                        
                        }  
                    
                     }  
                
                }  
			}
		}
	}
	EXTI_ClearITPendingBit(EXTI_Line9);  //清除中断标志位
}

/*********************************函数定义*************************************
*函数名称：void EXTI0_IRQHandler(void)
*输入参数：空
*输出参数：空
*功能：外部中断3处理函数
*作者：By Liu
*日期：2020-11-20
******************************************************************************/
//红色停止按钮中断
void EXTI15_10_IRQHandler(void)
{

	if((s_SewBigStep >3)&&(s_SewingMode != NoSewing)) //2023.6.23
	{

		EXTI_ClearITPendingBit(EXTI_Line10); //清除中断标志位
		EXTI_ClearITPendingBit(EXTI_Line11); //清除中断标志位
		return ;

	}

	if (EXTI_GetFlagStatus(EXTI_Line10) != RESET)  // 红色停止   急停
	{
		Exti_HardStop();
		EXTI_ClearITPendingBit(EXTI_Line10); //清除中断标志位
	}


	if (EXTI_GetFlagStatus(EXTI_Line11) != RESET) // 绿色恢复
	{
		//2023.2.17  急停在弹出状态才可以用
		if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开
		{
			Exti_StopRun();
			s_StopFlag = 1; //2023.2.17 故障切换到自动
			//2023.6.24
			/*
			if(s_SewWorkState==2)
			{
			  s_SewWorkState=0;

			 }
			 */
			//2023.8.1  亮灯
			BackLedLevel(s_LedLevelArr[1]);    //灯亮

		}
		else
		{
			//2023.6.3  急停按下，长按运行，缝头按60转动作
			//2023.8.1  亮灯
			BackLedLevel(s_LedLevelArr[1]);    //灯亮

			//按钮按下 （在缝前缝头缝中  缝头电机均减半，非缝时无变化）
			if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_11) == 0x01) //按键按下----电机缓慢执行
			{
				if (ExtiStopState == ExtiSewingStop)
				{
					if  (s_SewingMode == IsSewing ) //如果现在正在缝
					{
						MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par((SewCLKMul/2)*SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机    2023    2
						MotorControl_CmdRun(SewingMotor, FORWARD, 20); //缝时速度减半
                        s_SewPinRunPro=1;//2023.12.30
                        iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                        iSewSingSpeed=20; // 缝头机速度		
                        
						//s_SewMotorWaitFlag = 1;
					}
					if ( (s_SewingMode == AfterSewing) ) //如果现在还没缝或者已封完  (s_SewingMode == BeforeSewing) ||
					{
						MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par((SewCLKMul/2) * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机  2023   2
						MotorControl_CmdRun(SewingMotor, FORWARD, 20); //缝前缝后速度减半  2022.9.15
                        s_SewPinRunPro=1;//2023.12.30
                        iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                        iSewSingSpeed=20; // 缝头机速度		
						//s_SewMotorWaitFlag = 1;
					}
				}

				//此位代表需要等待缝头电机转完
			}
			else
			{
				///*
				//如果是缝头阶段 --直接停缝头电机
				if (s_SewingMode != NoSewing)
				{
					ExtiStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止
					MotorControl_CmdHardStop(SewingMotor);   //缝头电机停止 （紧急停止）
                    s_SewPinRunPro=0;//2023.12.30
					MotorControl_WaitWhileActive(SewingMotor);

					MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
					MotorControl_WaitWhileActive(SewingMotor);
				}
				//    */

			}

		}
		EXTI_ClearITPendingBit(EXTI_Line11); //清除中断标志位
	}
	EXTI_ClearITPendingBit(EXTI_Line10); //清除中断标志位
	EXTI_ClearITPendingBit(EXTI_Line11); //清除中断标志位
}

/*********************************函数定义*************************************
*函数名称：void EXTI0_IRQHandler(void)
*输入参数：空
*输出参数：空
*功能：外部中断3处理函数
*作者：By Liu
*日期：2020-11-20
******************************************************************************/
//黑色恢复按钮中断
//void EXTI3_IRQHandler(void)
//{
//	if (EXTI_GetFlagStatus(EXTI_Line10) != RESET)
//	{
//		Exti_StopRun();
//	}
//	EXTI_ClearITPendingBit(EXTI_Line10); //清除中断标志位
//}

/*********************************函数定义*************************************
*函数名称：void Exti_Init(void)
*输入参数：空
*输出参数：空
*功能：外部中断3处理函数
*作者：By Liu
*日期：2020-11-20
******************************************************************************/
void Exti_Init(void)
{
	Exti_GPIO_Init();
	Exti_CIR_Need_Init();
	//LED_Init();
}

//掉电时候，存保存参数
void PowerDown_Stop(void)
{
	//此停止按钮只有在 -- 工艺状态下才会急停
	if (s_StepTecMode != NoTeching)
	{
		WorkInfo.PD_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
	//	s_StepTecMode = NoTeching;           //将模式置非工艺状态
	//	s_ExtiStopState = 1;               //有按钮按下，外部急停标志位 =1
        


		//如果是缝头阶段 --直接停缝头电机
		if (s_SewingMode != NoSewing)
		{
			WorkInfo.PDStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止

		}
		//如果处在非缝头阶段 --外部停止位置1
		if (s_SewingMode == NoSewing)
		{
			WorkInfo.PDStopState = ExtiOtherStop;      //外部停止状态位置成非缝头停止
		}

	}


}
//外部紧急中断
void Exti_HardStop(void)
{
	//此停止按钮只有在 -- 工艺状态下才会急停
	if (s_StepTecMode != NoTeching)
	{
		s_SewWorkState = 2;
		Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
		s_StepTecMode = NoTeching;           //将模式置非工艺状态
		s_ExtiStopState = 1;               //有按钮按下，外部急停标志位 =1
//       BackLedLevel(s_LedLevelArr[1]);    //灯亮

		//如果是缝头阶段 --直接停缝头电机
		if (s_SewingMode != NoSewing)
		{
			ExtiStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止
			MotorControl_CmdHardStop(SewingMotor);   //缝头电机停止 （紧急停止）
            s_SewPinRunPro=0;//2023.12.30
//2024.10.29			MotorControl_WaitWhileActive(SewingMotor); //2024.10.29 引起  s_ExtiStopState 为 0
            Delayms(5);
            
		}
		//如果处在非缝头阶段 --外部停止位置1
		if (s_SewingMode == NoSewing)
		{
			ExtiStopState = ExtiOtherStop;      //外部停止状态位置成非缝头停止
		}
		MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
        s_SewPinRunPro=0;//2023.12.30
//2024.10.29		MotorControl_WaitWhileActive(SewingMotor); //2024.10.29   引起  s_ExtiStopState 为 0
        		Delayms(5);
        
	}
	else
	{
		//2022.9.15  变为单步
		s_StopFlag=0;
		MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
        s_SewPinRunPro=0;//2023.12.30
		MotorControl_WaitWhileActive(SewingMotor);
	}
	//2022.10.5  亮灯
	BackLedLevel(s_LedLevelArr[1]);    //灯亮
}

//恢复绿色按钮
void Exti_StopRun(void)
{

	//按钮按下 （在缝前缝头缝中  缝头电机均减半，非缝时无变化）
	if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_11) == 0x01) //按键按下----电机缓慢执行
	{
		if (ExtiStopState == ExtiRun)
		{
			if  (s_SewingMode == IsSewing ) //如果现在正在缝
			{
				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par((SewCLKMul/2)*SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机    2023    2
				MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd / 3); //缝时速度减半
                s_SewPinRunPro=1;//2023.12.30
                iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/3; // 缝头机速度		
				//s_SewMotorWaitFlag = 1;
			}
			if ( (s_SewingMode == AfterSewing) ) //如果现在还没缝或者已封完  (s_SewingMode == BeforeSewing) ||
			{
				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par((SewCLKMul/2) * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机  2023   2
				MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd / 2); //缝前缝后速度减半  2022.9.15
                s_SewPinRunPro=1;//2023.12.30
                iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2; // 缝头机速度		                
				//s_SewMotorWaitFlag = 1;
			}
		}

		//此位代表需要等待缝头电机转完
	}
	//按键按下后松开
	if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_11) == 0x00) //按键按下松开
	{
		//如果是RUN阶段按下并松开
		if (ExtiStopState == ExtiRun)
		{
			if (s_SewingMode == IsSewing ) //如果现在正在缝
			{
				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
				MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd); //速度恢复
                s_SewPinRunPro=1;//2023.12.30
                 iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd; // 缝头机速度		               
                    		//2024.9.24
                s_QueryMotorID = SewPlateMotor; 
				//s_SewMotorWaitFlag = 1;
				//2023.6.25
				if(s_SewWorkState==2)
				{
					s_SewWorkState=0;

				}
			}
			//如果是缝前空转、缝后空转
			if ( (s_SewingMode == AfterSewing)) //(s_SewingMode == BeforeSewing) ||
			{
				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
				MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd); //速度恢复  2022.9.15
                s_SewPinRunPro=1;//2023.12.30
                 iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd; // 缝头机速度	                
                    		//2024.9.24
                s_QueryMotorID = SewPlateMotor; 
				//s_SewMotorWaitFlag = 1;
				//2023.6.25
				if(s_SewWorkState==2)
				{
					s_SewWorkState=0;

				}
			}
		}
		//如果是缝头停止
		if (ExtiStopState == ExtiSewingStop)
		{
			ExtiStopState = ExtiRun;  // 恢复置Run状态
			if (s_SewingMode == IsSewing ) //如果现在正在缝
			{
				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
				MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd); //速度恢复
                s_SewPinRunPro=1;//2023.12.30
                 iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd; // 缝头机速度	                
                    		//2024.9.24
                s_QueryMotorID = SewPlateMotor; 
				//2023.6.25
				if(s_SewWorkState==2)
				{
					s_SewWorkState=0;

				}
			}
			//如果是缝前空转、缝后空转
			if ((s_SewingMode == BeforeSewing))// || (s_SewingMode == AfterSewing))
			{
				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * BeforeAfterSpd));  //缝齿电机的速度值 = 3 * 缝头电机
			//	MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd); //速度恢复
                 //2025.8.20
                if(BeforeAfterSpd>SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd)
                {
                   MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
                   iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd; // 缝头机速度	
                }  
                else
                {  
                   MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd);
                   iSewSingSpeed=BeforeAfterSpd; // 缝头机速度	
                }               
                 s_SewPinRunPro=1;//2023.12.30
                 iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                               
                    		//2024.9.24
                s_QueryMotorID = SewPlateMotor; 
				//2023.6.25
				if(s_SewWorkState==2)
				{
					s_SewWorkState=0;

				}
			}
			if (s_SewingMode == AfterSewing) //缝后正常速度 //2022.9.15
			{
				MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
				MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd); //速度恢复
                s_SewPinRunPro=1;//2023.12.30
                 iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd; // 缝头机速度	                
                    		//2024.9.24
                s_QueryMotorID = SewPlateMotor; 
				//2023.6.25
				if(s_SewWorkState==2)
				{
					s_SewWorkState=0;

				}
			}
			//恢复缝头模式
			s_StepTecMode = Exti_TecModeBkp;
			s_SewMotorWaitFlag = 1;
			if (s_SewingMode == NoSewing)  //2023.12.27
			{
				s_StepTecMode = Exti_TecModeBkp;
				if((s_SewWorkState==3)||(s_SewWorkState==2))
				{
					if ((s_MotorFaultFlag == 0) && (s_SigFaultFlag == 0)) //2022.10.14 &&(s_SpecialAlarmType==0))
					{
						s_SewWorkState = 1;
					}
				}
			}
		}
		//如果是其他部位停止
		if (ExtiStopState == ExtiOtherStop)
		{
			ExtiStopState = ExtiRun;        // 恢复置Run状态
			s_StepTecMode = Exti_TecModeBkp;  //将工艺状态恢复
			s_SewEndStep = s_SewingStep;
			//2023.12.27
			/*
				if(s_SewWorkState==2)
				{
					s_SewWorkState=0;

				}
			*/
		}
        else 
        {
           //2024.9.17
				if(s_SewWorkState==2)
				{
					s_SewWorkState=1;

				}        
        }  
	}
}



