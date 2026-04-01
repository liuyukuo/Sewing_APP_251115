#include "ToeTechnology.h"
#include "main.h"
#include "powerstep.h"
#include "Flash.h"
#include "SPI3.h"
#include "MotorTest.h"
#include "DeviceCtrl.h"
#include "fsmc.h"
#include "CanWork.h"
#include "exti.h"
#include "led.h"



//缝头文件内容
SEWTEOFILECONTEXT SewTeoFileContext;


//缝头电机转动的总圈数
u8 SewingCirNum = 0;
//缝盘电机转动的针数
u8 SewingNeedleNum = 0;

//缝齿电机针数计数器
u8  s_SewNeedleCount;
//缝盘机每次转动的位置
s32 SewPlateMovePos; //= FIRSTNEEDLEPOS;
//缝盘机每次转动的步数
u16 SewPlateMoveSteps;
// 电机需要的总脉冲数
u32  PulseNum;
u32  PulseNumAfter;
u32  PulseNumEvOd; //2025.5.20 盲缝时候，奇偶缝后按一针来处理
//2022.11.24
//缝头电机针数计数器  缝机次
u8  s_SewRunCount;
// 盲缝第一针位置 2022.11.25  
u16 iSewFirst0Pos;   //2024.9.12  第一针原来小于255，改为u16  u8

//总步序
u16 s_SewStepTotal = 0;
//缝头复位01-15总步序
u16 s_SewResetStepTotal = 0;

//外部信号的对比样本
unsigned long long ExternStandard = 0x0000000000000000;
//需要检查的信号位数
unsigned long long ExtSignBit = 0x0000000000000000;

long long CloSigErrorBit = 0x000007ffffffffff;  //外部可通过此数据屏蔽信号，被屏蔽=0，未屏蔽 = 1；
//因为硬件原因，屏蔽了一些信号
//初始的信号状态
u8 InitSignalState[8] = {0x6A, 0x24, 0x07, 0x55, 0xC6, 0x02, 0x00, 0x00};

static short MotorRange[8] = {400, 3000, 9870, 3030, 6470, 6200, 3100, 8082};//电机量程

//获取循环步序
void GetRepeatRange(void);
extern u8 s_CheckStatePro;     // 2023.6.17
//外部信号联合体
SIGNALDATAREG SignalDataReg;     //从外部读取的实际信号值
SIGNALDATAREG SignalStandard;    //信号应该的状态

extern u8 s_SewPinRunPro;     // 2023.12.20  缝齿电机可以转

extern SEWINGMODE  s_SewingModeTemp; //2023.6.23 2024.9.20
//固定时间判断忙 超时  步进测试时候用，不报警
signed char TestMotorControl_WaitTimeActive(u8 MotorId, u16 time)











{
	u16 count = 0;//循环次数计数器
	bool value;
    //2024.5.27
    u16   RealVal; // 编码器返回的实际位置,实际值  RealPos,
    int  RealValComp; //2023.4.19    把编码器的u16原始值 转化成可正可负的真实位移值 
    int  iMotorPos; //2022.7.20 从驱动芯片读取到的当前/目标步进位置
    
    int  RealValComp1; //2023.4.19  更新后的编码器的实际值  
    int  iMotorPos1; //2022.7.20    更新从驱动芯片读取到的当前/目标步进位置
    
	u16 PosDevi=0;//位置偏差    
    
    //2024.5.27 
    //判断是否时如下电机（含有编码器）
    if ((MotorId == TubeUDMotor) || (MotorId == PlateLRMotor) || (MotorId == PlateUDMotor) || (MotorId == SewPlateMotor))
    {
      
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
        
 		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
		iMotorPos = MotorControl_GetPosition(MotorId);//获取当前位置
		CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能           
            
    } 
	while (1)
	{
		Delayms(50); //2023.5.25   5MS
       // DelayMS(1);  //2023.5.25
        
		count++;
		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
		value = MotorControl_IsDeviceBusy(MotorId);//查询状态忙不忙，返回值1为忙
		CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能
        
        IWDG_ReloadCounter();	//喂狗   2023.4.18 
        

      
		if (value == TRUE)
		{
			if (count >= time)
			{
#ifndef NOSTEPMOTOTIMEOUT//如果没有定义电机超时报警

				MotorControl_CmdHardStop(MotorId);//硬停止
				BackLedLevel(s_LedLevelArr[1]);    //灯亮
				return -1;//电机超时异常
#else
				MotorControl_CmdHardStop(MotorId);
				return 0;
#endif
			}
        //2024.5.27 
 #ifndef NOSTEPMOTOTIMEOUT           
            if ((MotorId == TubeUDMotor) || (MotorId == PlateLRMotor) || (MotorId == PlateUDMotor) || (MotorId == SewPlateMotor))
            {
               if((count%200)==0)  //0.5S 比较下  2024.5.28
               {
                     RealVal = Get_Encoder(MotorId); // + EncMendValue[MotorId];  //实际值
                    
                //2023.4.18   零位附近有负数  如  65532  是-1
                    if (RealVal > 0x8000)   
                    { //为负数
                    
                      RealValComp1=-(0xffff-RealVal);
                    }  
                    else
                    {
                       RealValComp1=RealVal;
                    
                     }    
                    
                    if(RealValComp1>RealValComp)
                    {
                      RealValComp1=RealValComp1-RealValComp;
                    
                     }  
                    else
                    {
                      RealValComp1=RealValComp-RealValComp1;
                    
                     } 
                    
                     if(MotorId == SewPlateMotor)
                    {
                       RealValComp1 = RealValComp1 * SewCLK / 1000; // 400 / 1000; //实际位置  可能是400 800
                    }
                    else
                    {   
                       RealValComp1 = RealValComp1 * 10 / 25; // 400 / 1000; //实际位置
                    }
            
            
                     CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
                     iMotorPos1 = MotorControl_GetPosition(MotorId);
                     CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能        
                     
                     if(iMotorPos1>iMotorPos)
                     {
                       iMotorPos1=iMotorPos1-iMotorPos;
                      }  
                     else
                     {
                       iMotorPos1=iMotorPos-iMotorPos1;
                      
                     }  
                     
                    if (RealValComp1 <= iMotorPos1) //如果实际位置大于目标位置=走过了
                    {
                        PosDevi = iMotorPos1 - RealValComp1;//位置偏差
                    }
                    else//实际位置小于目标位置=没走到
                    {
                        PosDevi = RealValComp1 - iMotorPos1;
                    }                    
                    if(PosDevi>50)
                    {
                        MotorControl_CmdHardStop(MotorId);
                        BackLedLevel(s_LedLevelArr[1]);    //灯亮                 
                        return -1;
                     }  
               
                }  
            
            
             } 
#endif            
		}
		else
		{
			return 0;
		}
	}
}
//固定时间判断忙 超时
signed char MotorControl_WaitTimeActive(u8 MotorId, u16 time)
{
	u16 count = 0;
	bool value;
    int32_t value1 = 0 ;
	while (1)
	{
		Delayms(50); //2023.5.25       5MS
       // DelayMS(1);  //2023.5.25
        
		count++;
		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
		value = MotorControl_IsDeviceBusy(MotorId);
        
//2024.9.20    
        /*
        if(MotorId<4)
        {  
         value1 = Powerstep01_1_GetPosition(MotorId);
        }
        else
        {
          value1 = Powerstep01_1_GetPosition(MotorId-4);
         }  
        
         StepMotoRunInfo[MotorId].iMotorRunPos=value1; //2024.9.13
         
        if((MotorId==2)||(MotorId==4)||(MotorId==5)||(MotorId==7))
        {
            StepMotoRunInfo[MotorId].iMotorBMQ=Get_Encoder(MotorId);
        
         }  
          WriteAllPowerSaveInfo(); //2024.9.14 
        */
        
		CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能
        
             
        
        IWDG_ReloadCounter();	//喂狗   2023.4.18 
        
		if (value == TRUE)
		{
			if (count >= time)
			{
#ifndef NOSTEPMOTOTIMEOUT
				s_SewWorkState = 3;
				Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
				s_StepTecMode = NoTeching;           //将模式置非工艺状态
				s_ExtiStopState = 0;  //清除急停标志位
				s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
				s_MotorZeroFlag = 1;
				s_MotorFaultFlag = 1;
				MotorControl_CmdHardStop(MotorId);
				BackLedLevel(s_LedLevelArr[1]);    //灯亮
				return -1;
#else
				MotorControl_CmdHardStop(MotorId);
				return 0;
#endif
			}

		}
		else
		{
			return 0;
		}
	}
}
//缝头风门归零超时指令
signed char TestWindMotorTimeOut(u16 time)
{
	SIGNALDATAREG TempSignal;
	u16 count = 0;

//	if (s_MotorZeroFlag == 1)  //电机归零超时标志
//	{
//		s_MotorZeroFlag = 0;
//	}

	while (1)
	{
		Delayms(10);
		//获取外部信号
		Get_ExitSignal(TempSignal.clongdata);


		//判断是否接收到风门电机零位信号
		if (windstep == 1)
		{
			TempSignal.longdata &= SIGNAL43;
			if (TempSignal.longdata == SIGNAL43)
			{
				s_WindTarPos = 0;
				s_WindCurPos = 0;
				break;
			}
		}
		else
		{
			TempSignal.longdata &=  SIGNAL46;
			if (TempSignal.longdata == SIGNAL46)
			{
				TIM_Cmd(TIM5, DISABLE);  //关闭脉冲
				s_WindTarPos = 0;
				s_WindCurPos = 0;
				break;
			}

		}
		count++;
		if (count >= time)
		{
			//			s_SewWorkState = 3;
			//			s_MotorFaultFlag = 1;
			//			s_MotorZeroFlag = 1;

#ifndef NOSTEPMOTOTIMEOUT
			TIM_Cmd(TIM5, DISABLE);  //关闭脉冲
			BackLedLevel(s_LedLevelArr[1]);    //灯亮



#else


#endif
			return -1;
		}

	}
	return 0;
}
//缝头风门归零超时指令
signed char WindMotorTimeOut(u16 time)
{
	SIGNALDATAREG TempSignal;
	u16 count = 0;

	if (s_MotorZeroFlag == 1)  //电机归零超时标志
	{
		s_MotorZeroFlag = 0;
	}
	while (1)
	{
		Delayms(10);
		//获取外部信号
		Get_ExitSignal(TempSignal.clongdata);


		//判断是否接收到风门电机零位信号
		if (windstep == 1)
		{
			TempSignal.longdata &= SIGNAL43;
			if (TempSignal.longdata == SIGNAL43)
			{
				s_WindTarPos = 0;
				s_WindCurPos = 0;
				break;
			}
		}
		else
		{
			TempSignal.longdata &=  SIGNAL46;
			if (TempSignal.longdata == SIGNAL46)
			{
				TIM_Cmd(TIM5, DISABLE);  //关闭脉冲
				s_WindTarPos = 0;
				s_WindCurPos = 0;
                StepMotoRunInfo[8].MotorStatus=0;
				break;
			}

		}
		count++;
		if (count >= time)
		{
			//			s_SewWorkState = 3;
			//			s_MotorFaultFlag = 1;
			//			s_MotorZeroFlag = 1;

#ifndef NOSTEPMOTOTIMEOUT
			TIM_Cmd(TIM5, DISABLE);  //关闭脉冲
			s_SewWorkState = 3;
			Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
			s_StepTecMode = NoTeching;           //将模式置非工艺状态
			s_ExtiStopState = 0;  //清除急停标志位
			s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
			s_MotorZeroFlag = 1;
			s_MotorFaultFlag = 1;
			BackLedLevel(s_LedLevelArr[1]);    //灯亮



#else


#endif
			return -1;
		}

	}
	return 0;
}

/* 2024.4.18
//检查所有的外部的信号
void AllSigCheck(void)
{
	unsigned long long TempStandard = 0x0000000000000000;
	unsigned long long TempSignal   = 0x0000000000000000;

	Get_ExitSignal(SignalDataReg.clongdata); //都外部信号

	TempSignal = SignalDataReg.longdata & CloSigErrorBit;      //真实外部信号去除屏蔽位

	TempStandard =  SignalStandard.longdata & CloSigErrorBit;  //标准信号去除屏蔽位

	if (TempSignal != TempStandard )
	{
		SignalErrorHandle(TempSignal); //错误类型 ：信号错误  错误信息：实际状态寄存器
	}
}
*/
//缝头动作表 的 电机动作
void  TecMotorAction(MOTORACTINFO MtrAct)
{
	int MotorId = 0; //电机(ID)
	u16 MotorZore;  //电机0点信息
	u16 a = 0;
	s16 MotorValue = 0; //电机位置值
	u8 MotorParaNum = 0;  //电机参数值
	int FlowerTypeValue = 0;//花型参数值
	u16 MotorRangeValue = 0;//量程参数值
	short iMotoSpeed = 0;     // 频率转化为速度 每分钟

	int  iMotorPos; //2022.7.20//电机实际位置
	bool value;  //2023.3.21    
    int iBusyCount=0;
 	SIGNALDATAREG Tempsignal; //2023.3.21//SIGNALDATAREG为FLASH状态结构体
    
	MotorValue = ParRatio * MtrAct.iMotorValue ;
	MotorId = MtrAct.cMotorID - 6 ;  //传参的6号电机为缝头板的0号，故 - 6
	if (MotorId == 0)
	{
		MotorId = 8;
	}
	else if (MotorId == 8)
	{
		MotorId = 6;
	}
	else if (MotorId == 6)
	{
		MotorId = 0;
	}
	if (MotorId < 0 || MotorId > 8) //不是缝头的电机直接退出
	{
		Delayms(5);
		return;
	}
	//如果电机ID ==0 ，证明无电机动作
	if (MtrAct.cMotorID != 0)
	{
		s_QueryMotorID = MotorId;  //用于上位机查询当前电机ID时使用
		//如果不是风门电机
		if (MotorId != WindMotor)
		{
			/*
			if (WorkInfo.cMotoSpeedChange[MotorId] == 1)
			{
				if (SewTeoFileContext.SewTeoParam.SewMotSpeed[MotorId].iMotRunSpeed != 0)
				{
					MotorControl_SetParam(MotorId, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[MotorId].iMotRunSpeed)); //设置电机默认速度
					MotorControl_WaitWhileActive(MotorId);
				}
				WorkInfo.cMotoSpeedChange[MotorId] = 0;
			}
			*/

			switch (MtrAct.cMotorMode)
			{

				case 0 :  //位置模式
				case 6 : // 参数模式

					//2022.7.19 摆臂左右 保护
					if (MotorId == PlateLRMotor)//摆臂左右 （有编码器）
					{
						s_PlateLRM = 1;//摆臂左右 保护

					}

					// 1. 如果是位置模式， MotorValue为位置值
					if (MtrAct.cMotorMode == 0)
					{
						MotorValue =  MtrAct.iMotorValue;//电机值 
					}
					// 2. 如果是参数模式，MotorParaNum为参数号,MotorParaNum为电机的各项参数如0代表加速度1代表加速度等，只有在参数模式下，才能调整电机参数
					else
					{
						// 2.1 根据参数号获取参数值
						MotorParaNum =  MtrAct.iMotorValue;  //将电机动作中参数模式的数值进行赋值
						if (MotorParaNum == 0) //缝齿电机参数0  代表缝头第一针
						{
							//2022.11.24

							if (SewTeoFileContext.SewTeoParam.iSewType == 2) //如果是盲缝就2次
							{
								if (s_RepeatCnt[5] == 0)
								{
									//第1次缝
									if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 0) //全部
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;

									}
									else if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 1) //奇数
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;

									}
									else if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 2) //偶数  加一针
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos + (SewCLK * RATIOS / BasicInfo.iPinCaseAmount); //2023.5.14
									}
									else
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;
									}
								}
								else
								{
									//第2次缝
									if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 0) //全部
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;

									}
									else if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 1) //奇数
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;

									}
									else if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 2) //偶数  加一针
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos + (SewCLK * RATIOS / BasicInfo.iPinCaseAmount); //2023.5.14 
									}
									else
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;
									}

								}
							}

							else
							{
								MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;
							}

							iSewFirst0Pos = MotorValue; //2022.11.25 缝头第一针位置
						}
					//	else if (MotorParaNum == 10) //参数10 代表摆臂左右套袜10位置
					//	{
					//		MotorValue = SewTeoFileContext.SewTeoParam.iSwingLRPos10;
					//	}
						else if ((MotorParaNum == 11)||(MotorParaNum == 19)) //参数11 代表翻盖电机量程-水平
						{
							MotorValue = SewTeoFileContext.SewTeoParam.iCapMotDis180;
						}
						else if (MotorParaNum == 12) //参数12 缝头最后一针 2022.9.16
						{
							MotorValue = SewTeoFileContext.SewTeoParam.iSewLastNdl;
						}
						else   //参数1-9 代表缝头参数表2中的摆臂上下接袜1位置-抓手上下复位9位置
						{
                          if ((MotorId == PlateUDMotor)) //上下 
                          {
                            if (MotorParaNum<=5)
                            {  
                               MotorValue = MotorParameter(MotorParaNum);
                            } 
                            else
                            {
                               MotorValue = MotorParameter(5);
                            }  
                          }  
                          else if (MotorId == PlateLRMotor)//左右
                          {
                            if((MotorParaNum==6)||(MotorParaNum==1))
                            {
                               MotorValue = MotorParameter(6);
                             }  
                             else if((MotorParaNum==10)||(MotorParaNum==2))
                             {
                                MotorValue = SewTeoFileContext.SewTeoParam.iSwingLRPos10;
                             }   
                            else  ///3 摆臂移袜位置
                            {
                              MotorValue = SewTeoFileContext.SewTeoParam.iSwingMovePos;
                            
                             }
                            
                          }  
                           else if (MotorId == TongsMotor)//抓手                           
                          {
                               if((MotorParaNum==7)||(MotorParaNum==1))
                               {
                                 MotorValue = MotorParameter(7);
                               } 
                                else if((MotorParaNum==8)||(MotorParaNum==2))
                               {
                                 MotorValue = MotorParameter(8);
                               }           
                                else if((MotorParaNum==9)||(MotorParaNum==3))
                               {
                                 MotorValue = MotorParameter(9);
                               }    
                               else
                               {
                                  MotorValue = MotorParameter(9);
                               }  
                          }    
                          //2024.3.19
                           else if (MotorId == TubeUDMotor)//袜筒上下  参数1                       
                          {
                               if(MotorParaNum==1)
                               {
                                 MotorValue = SewTeoFileContext.SewTeoParam.iSlvIOPos;
                               }                           
                          }  
                          else if (MotorId == TubeLRMotor)//袜筒摆动    参数1                    
                          {
                               if(MotorParaNum==1)
                               {
                                 MotorValue = SewTeoFileContext.SewTeoParam.iSlvTiltPos;
                               }                               
                          }                          
					     else
                         {  
                            MotorValue = MotorParameter(MotorParaNum);
                          }
						}

						//MotorValue = MotorParameter(MotorParaNum);  //将从FLASH中读取的数据（电机位置信息）赋值
					}
					// 3. 读位置
					// 获取当前位置
					// 2022.10.13  故障继续时候不保存
					if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
					{
						iMotorPos = MotorControl_GetPosition(MotorId);
						StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
					}
					// 4 if(iMotorPos<=0）
                    if (s_StepTecMode == BasResetMode)   //2023.9.15  基本复位，为负时候不执行
                    {
                    
                       if(iMotorPos<0)
                       {
                       
                         	break;  //退出
                       
                        }   
                    
                    }  
                    /*
                  // 2023.12.13    抓手执行参数   抓手上下执行参数8 循环模式按花型
 					if ((MotorId == TongsMotor)&&(SewTeoFileContext.SewTeoParam.iSlvSwingMode==1)&&(MotorParaNum==8)) //
					{
                       //2023.12.13
                      if((s_SewingStep>=s_RepeatRan[0][0])&&(s_SewingStep<=s_RepeatRan[0][1]))
                      {
                        if(s_RepeatCnt[0]<8)
                        {  
                         FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[s_RepeatCnt[0]]; //按循环次数执行位置
                        }
                        else
                        {
                            FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[0];
                         }  
                       }                     
                                          
					}                   
                    */
                    // 5. 设置电机运动终点位置
					StepMotoRunInfo[MotorId].MotorValueEnd = MotorValue;
                    
					// 6. 执行运动
					// 6.1 如果为代表翻盖电机量程-水平， 则直接执行动作，并且等待动作完成
					if (MotorParaNum == 11) //参数11 代表翻盖电机量程-水平
					{
						//不走绝对位置，就几个脉冲
						MotorControl_CmdMove(MotorId, FORWARD, MotorValue); //2022.4.15
                        StepMotoRunInfo[MotorId].MotorStatus=1;
						MotorControl_WaitWhileActive(MotorId);
                        StepMotoRunInfo[MotorId].MotorStatus=0;
					}
					else // 6.2如果不是翻盖电机量程水平
					{
						// 6.2.1 如果电机在0位，先找零点位置，等待移动到零点位置后，同时将编码器位置设置为0
						MotorZore = Get_MotorZore();  //获取外部信号信息
						a = 0x0001 << MotorId;
						//判断该电机是否在0位
						if ( (MotorZore & a ) == a )
						{
                            StepMotoRunInfo[MotorId].MotorStatus=3;
							MotorControl_CmdReleaseSw(MotorId, ACTION_RESET, FORWARD); //先找0点位置

                            
							//超过一秒，报错
							if (MotorControl_WaitTimeActive(MotorId, 400) != 0)   //2024.5.27
							{
								MotorControl_CmdHardStop(MotorId);
							}
							else
							{
								// MotorControl_WaitWhileActive(MotorId);
								EncoderRst(MotorId); // 找到零点后清0编码器
                                StepMotoRunInfo[MotorId].MotorStatus=0;
                                StepMotoRunInfo[MotorId].iMotorRunPos=0; 
							}
                            
						}
						//Delayms(5000);
						// 6.2.2 执行电机运动
                        StepMotoRunInfo[MotorId].MotorStatus=1;
						MotorControl_CmdGoTo(MotorId, MotorValue); //在做动作
						MotorControl_WaitWhileActive(MotorId);
                        StepMotoRunInfo[MotorId].MotorStatus=0;
						Delayms(100);
                        StepMotoRunInfo[MotorId].MotorStatus=1;
						MotorControl_CmdGoTo(MotorId, MotorValue); //在做动作
						MotorControl_WaitWhileActive(MotorId);
                        StepMotoRunInfo[MotorId].MotorStatus=0;
						Delayms(100);

						if ((MotorId == 7) && (MotorParaNum == 0)) //2022.4.15
						{
							//第一针
							PRINTF("缝齿第一针:%d", MotorValue);
						}
						// 6.2.2 处理编码器
						Encoder_Handler(MotorId, MotorValue);
						s_PlateLRM = 0; //2022.7.19
					}
					break;

				case 1 : //频率模式
					s_PlateLRM = 0; //2022.7.19
					if (MotorValue == 1) //2022.9.20
					{
						iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd1 ; //每分钟转速 2022.4.22
					}
					else if (MotorValue == 2)
					{
						iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd2;
					}
					else if (MotorValue == 3)
					{
						iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd3 ;
					}
					else if (MotorValue == 4)
					{

						iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd4 ;
					}
					else
					{

						iMotoSpeed = MotorValue * 60 / 400; //每分钟转速 2022.4.22
                        if(iMotoSpeed<5) //2025.4.19
                        {
                          iMotoSpeed=5;
                         }  
                          
					}
					if (iMotoSpeed > 0)
					{
                        
						MotorControl_SetParam(MotorId, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(iMotoSpeed)); //设置电机速度
						MotorControl_WaitWhileActive(MotorId);

                        if(iMotoSpeed<SewTeoFileContext.SewTeoParam.SewMotSpeed[MotorId].iMotZeroSpeed)
                        {  
                            //2025.3.15 如果速度小于最小速度，设置最小速度  因为有小数点引起
                            if((MaxSpd_rmin_to_Par(iMotoSpeed)*15.25)<(MinSpd_rmin_to_Par(iMotoSpeed)*0.238))
                            {
                                  MotorControl_SetParam(MotorId, Powerstep01_1_MIN_SPEED, (MinSpd_rmin_to_Par(iMotoSpeed-2))); //设置电机最小速度
                                  MotorControl_WaitWhileActive(MotorId);                            
                            
                            }      
                            else
                            {  
                                  MotorControl_SetParam(MotorId, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(iMotoSpeed)); //设置电机最小速度
                                  MotorControl_WaitWhileActive(MotorId);
                            }
                        }
						WorkInfo.cMotoSpeedChange[MotorId] = 1;
                        
					}
					break;

				case 2 : // 量程模式
					//2022.7.19 摆臂左右 保护
					if (MotorId == PlateLRMotor)
					{
						s_PlateLRM = 1;

					}

					MotorZore = Get_MotorZore();  //获取外部信号信息  2022.4.14
					a = 0x0001 << MotorId;

					//判断该电机是否在0位
					if ( (MotorZore & a ) == a )
					{
                       StepMotoRunInfo[MotorId].MotorStatus=3;
						MotorControl_CmdReleaseSw(MotorId, ACTION_RESET, FORWARD); //先找0点位置
						//超过一秒，报错
						if (MotorControl_WaitTimeActive(MotorId, 400) != 0)  //2014.5.27
						{
							//报错
							MotorControl_CmdHardStop(MotorId);
						}
						else
						{
							// MotorControl_WaitWhileActive(MotorId);
							EncoderRst(MotorId); // 找到零点后清0编码器
                            StepMotoRunInfo[MotorId].MotorStatus=0;
                            StepMotoRunInfo[MotorId].iMotorRunPos=0; 
						}
					}
					//获取当前位置 2022.7.29
					if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
					{
						iMotorPos =  MotorControl_GetPosition(MotorId);
						StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
					}

					MotorRangeValue = SewTeoFileContext.SewTeoParam.iMotorRange[MotorId];

					StepMotoRunInfo[MotorId].MotorValueEnd = MotorRangeValue;

                    StepMotoRunInfo[MotorId].MotorStatus=1;
					MotorControl_CmdGoTo(MotorId, MotorRangeValue); //在做动作
					MotorControl_WaitWhileActive(MotorId);
                    StepMotoRunInfo[MotorId].MotorStatus=0;

					Encoder_Handler(MotorId, MotorRangeValue);
					s_PlateLRM = 0; //2022.7.19
					break;

				case 3 : // 归零模式
					//获取当前位置 2022.7.29
					if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
					{
						iMotorPos =  MotorControl_GetPosition(MotorId);
						StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
						StepMotoRunInfo[MotorId].MotorValueEnd = 0;
					}
                    StepMotoRunInfo[MotorId].MotorStatus=2;                       
					MotorGoHome(MotorId);
					MotorControl_WaitWhileActive(MotorId);
                    StepMotoRunInfo[MotorId].MotorStatus=0;
					s_PlateLRM = 0; //2022.7.19
					//Encoder_Handler(MotorId, MotorValue);  //编码器判断2022.4.16
					break;

				case 4 : // 延时模式

					DelayMS(MotorValue);

					break;

				case 5 : // 极限模式
					//获取当前位置 2022.7.29
					if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
					{
						iMotorPos =  MotorControl_GetPosition(MotorId);
						StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
						StepMotoRunInfo[MotorId].MotorValueEnd = 0;
					}
                    if (MotorId == TongsMotor) //2023.3.21 
                    {  
                       StepMotoRunInfo[MotorId].MotorStatus=2;  
                      TongsMotorReset();//抓手电机复位
                      MotorControl_WaitWhileActive(MotorId);
                       StepMotoRunInfo[MotorId].MotorStatus=0;  
                    }
                    else if(MotorId==PlateArmMotor)
                    {  
                      	Get_ExitSignal(Tempsignal.clongdata);
                       //翻盖
                      // if() //限位信号
                        if((Tempsignal.longdata & SIGNAL13) != SIGNAL13)
                        {
                          
                          iBusyCount=0;//2025.10.28
                         // if (JudgeStepDir(MotorId) == 1) 里面有判断方向
                          {  
                            MotorControl_CmdMove(MotorId,FORWARD,400);  //2022.4.15     2025.10.28
                          }
//                          else
//                          {
//                            MotorControl_CmdMove(MotorId,BACKWARD,100);  //2022.4.15
//                          
//                           }  
                            CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
                            value = MotorControl_IsDeviceBusy(MotorId);
                            CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能
                            
                             while (value == TRUE)
                         
                             {
                                iBusyCount++;
                                CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
                                value = MotorControl_IsDeviceBusy(MotorId);
                                CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能    
                                Get_ExitSignal(Tempsignal.clongdata);
                                if(((Tempsignal.longdata & SIGNAL13) == SIGNAL13)||(iBusyCount>12000)) //2024.6.15  2000      2025.10.28  3000
                                {
                                     MotorControl_CmdHardHiZ(PlateArmMotor);
                                     break;
                                 }  
                             
                              }                                                                                                        
                          
                        }  
                    }  
                    else if(MotorId==PlateLRMotor) //2023.5.5  摆臂左右极限
                    {
                       	Get_ExitSignal(Tempsignal.clongdata);
                        if((Tempsignal.longdata & SIGNAL10) != SIGNAL10)  //
                        { 
                             iBusyCount=0;//2025.10.28
//                          if (JudgeStepDir(MotorId) == 1)
//                          {  
//                            MotorControl_CmdMove(MotorId,BACKWARD,800);  //2022.4.15
//                          }
//                          else
//                          {
                            MotorControl_CmdMove(MotorId,FORWARD,800);  //2022.4.15  FORWARD
                          
//                           }                           
                            CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
                            value = MotorControl_IsDeviceBusy(MotorId);
                            CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能
                            
                             while (value == TRUE)
                         
                             {
                                iBusyCount++;
                                CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
                                value = MotorControl_IsDeviceBusy(MotorId);
                                CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能    
                                Get_ExitSignal(Tempsignal.clongdata);
                                 if(((Tempsignal.longdata & SIGNAL10) == SIGNAL10)||(iBusyCount>10000))
                                 {
                                    MotorControl_CmdHardHiZ(PlateLRMotor);
                                     break;
                                  }  
                             
                              }                            
                          
                          
                        }
                    }  
					break;

				case 7 : // 花型模式
					//#ifndef  TESTMODE
					if (MotorId == TongsMotor) //抓手上下花型
					{
                      
                  // 2023.12.13    抓手执行参数   抓手上下执行参数8 循环模式按花型
 		//			if ((MotorId == TongsMotor)&&(SewTeoFileContext.SewTeoParam.iSlvSwingMode==1)&&(MotorParaNum==8)) //
					
                       //2023.12.13
                      if((s_SewingStep>=s_RepeatRan[0][0])&&(s_SewingStep<=s_RepeatRan[0][1])&&(SewTeoFileContext.SewTeoParam.iSlvTiltMode==1)&&(s_StepTecMode == MachTecAction))
                      {
                         //缝前翻袜
                        if(s_RepeatCnt[0]<8)
                        {  
                          FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[s_RepeatCnt[0]]; //按循环次数执行位置
                        }
                        else
                        {
                              MotorValue =  MtrAct.iMotorValue ;

                            FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[7];
                         }  
                       }                     
                                          
                      else if((s_SewingStep>=s_RepeatRan[7][0])&&(s_SewingStep<=s_RepeatRan[7][1])&&(SewTeoFileContext.SewTeoParam.iSlvTiltMode==1)&&(s_StepTecMode == MachTecAction))
                      {
                        //缝后翻袜
                        if(s_RepeatCnt[7]<8)
                        {  
                          FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[s_RepeatCnt[7]]; //按循环次数执行位置
                        }
                        else
                        {
                              MotorValue =  MtrAct.iMotorValue ;

                            FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[7];
                         }  
                       }                             
                        else
                        {
                          
                            MotorValue =  MtrAct.iMotorValue ;

                            FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[MotorValue];
                        }
					}
					else if (MotorId == TubeLRMotor) //倾斜马达花型
					{
                      //2023.12.13
                      if((s_SewingStep>=s_RepeatRan[1][0])&&(s_SewingStep<=s_RepeatRan[1][1])&&(SewTeoFileContext.SewTeoParam.iSlvSwingMode==1)&&(s_StepTecMode == MachTecAction))  //iSlvSwingMode
                      {
                        if(s_RepeatCnt[1]<8)
                        {  
                         FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[s_RepeatCnt[1]]; //按循环次数执行位置
                        }
                        else
                        {
                            MotorValue =  MtrAct.iMotorValue ;
                            FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[7];
                         }  
                       }
                      else
                      { 
						MotorValue =  MtrAct.iMotorValue ;
						FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[MotorValue];
                      }
					}
					else if (MotorId == TubeUDMotor) //袜筒升降花型
					{
                        //2023.12.13
                       //2023.12.13
                      if((s_SewingStep>=s_RepeatRan[1][0])&&(s_SewingStep<=s_RepeatRan[1][1])&&(SewTeoFileContext.SewTeoParam.iSlvSwingMode==1)&&(s_StepTecMode == MachTecAction))
                      {
                        if(s_RepeatCnt[1]<8)
                        {  
                          FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvStickPos[s_RepeatCnt[1]]; //按循环次数执行位置
                        }
                        else
                        {
                            MotorValue =  MtrAct.iMotorValue ;
                            FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvStickPos[7];
                         }  
                       }
                      else
                      {  
						MotorValue =  MtrAct.iMotorValue ;
						FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvStickPos[MotorValue];
                      }
                        
					}
					if (MotorId == SewingMotor) //缝头花型
					{
						if (SewTeoFileContext.SewTeoParam.iSewFrontNdl != 0)
						{
							if (s_SewingMode == BeforeSewing) //急停在重做
							{
                              
							}
							else
							{
								s_SewNeedleCount = 0;
								s_SewingMode = BeforeSewing; //缝头标志位  置为  空转标志
							}

							__set_PRIMASK(1);  //关中断, 否则无法正常进入中断
                            //2025.8.20
                            if(BeforeAfterSpd>SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd)
                            {
                               MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
                            }  
                            else
                            {  
							   MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd);
                            }
                            s_SewPinRunPro=1;//2023.12.30
                            
                            iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                            iSewSingSpeed=BeforeAfterSpd; // 缝头机速度							
                            __set_PRIMASK(0);  //开中断, 否则无法正常进入中断

                            
							PRINTF("缝前开始:%d", SewTeoFileContext.SewTeoParam.iSewFrontNdl);
							//速度送完就变不忙     MotorControl_WaitTimeActive(MotorId, 5000);//等待5秒
                            //2024.11.23  中断里面会清 s_SewNeedleCount=0;,关缝头电机
							while (s_SewNeedleCount < SewTeoFileContext.SewTeoParam.iSewFrontNdl)  
							{
								if (s_SewingMode == BeforeSewing)
								{
									//报错
									//等待
								}
								if (s_ExtiStopState == 1) //外部中断停止，红色停止按钮按下
								{
									s_ExtiStopState = 0;  //清除标志位
									s_StepStopState = 1;  // 添加步序终止标志位，0x01是终止当前步序的标志位
									break;
								}
 //2025.8.8                      纱线张力报错
                                if (s_SewPlateErrState == 2) //2023.6.9
                                {
                                    ExtiStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止 2023.6.25
                                     
                                    s_SpecialAlarmType = 4;  //缝头线张力
                                    s_SewWorkState = 3;      //2023.12.27   =3 改为  2   不报错
                                    
                                    Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
                                    s_StepTecMode = NoTeching;           //将模式置非工艺状态
                                    s_ExtiStopState = 0;  //清除急停标志位
                                    s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
                                    s_MotorZeroFlag = 0;   //2022.9.14
                                    s_MotorFaultFlag = 0;  //2022.9.14           
                                    s_EncoderErrFlag = 0;  //电机编码器报警标志位          
                                    s_SewPlateErrState = 0;//清除标志位
                                    BackLedLevel(s_LedLevelArr[1]);    //灯亮
                                    MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.9.15      
                                    s_SewPinRunPro=0;//2023.12.30
                                    
                                    s_StopFlag = 0; //2023.12.27 故障切换到单步
                                    break;
                                 }     
                                //缝头机探头 2025.8.9
                                 if (s_SewPlateErrState == 3) //2023.6.9
                                {
                                    ExtiStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止 2023.6.25
                                     
                                    s_SpecialAlarmType = 5;  //缝头机探头 2025.8.9
                                    s_SewWorkState = 3;      //2023.12.27   =3 改为  2   不报错
                                    
                                    Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
                                    s_StepTecMode = NoTeching;           //将模式置非工艺状态
                                    s_ExtiStopState = 0;  //清除急停标志位
                                    s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
                                    s_MotorZeroFlag = 0;   //2022.9.14
                                    s_MotorFaultFlag = 0;  //2022.9.14           
                                    s_EncoderErrFlag = 0;  //电机编码器报警标志位          
                                    s_SewPlateErrState = 0;//清除标志位
                                    BackLedLevel(s_LedLevelArr[1]);    //灯亮
                                    MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.9.15      
                                    s_SewPinRunPro=0;//2023.12.30
                                    
                                    s_StopFlag = 0; //2023.12.27 故障切换到单步
                                    break;
                                 }                                    
                                
							}
						}
					}
					else
					{
						MotorZore = Get_MotorZore();  //获取外部信号信息  2022.4.14
						a = 0x0001 << MotorId;

						//判断该电机是否在0位
						if ( (MotorZore & a ) == a )
						{
                             StepMotoRunInfo[MotorId].MotorStatus=3;  
							MotorControl_CmdReleaseSw(MotorId, ACTION_RESET, FORWARD); //先找0点位置
							//超过一秒，报错
							if (MotorControl_WaitTimeActive(MotorId, 400) != 0) //2024.5.27 
							{
								//报错
								MotorControl_CmdHardStop(MotorId);
							}
							else
							{
								// MotorControl_WaitWhileActive(MotorId);
								EncoderRst(MotorId); // 找到零点后清0编码器
                                 StepMotoRunInfo[MotorId].MotorStatus=0;  
                                 StepMotoRunInfo[MotorId].iMotorRunPos=0;
							}
						}
						//获取当前位置 2022.7.29
						if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
						{
							iMotorPos = MotorControl_GetPosition(MotorId);
							StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
							StepMotoRunInfo[MotorId].MotorValueEnd = FlowerTypeValue;
						}
                        StepMotoRunInfo[MotorId].MotorStatus=1; 
						MotorControl_CmdGoTo(MotorId, FlowerTypeValue); //在做动作
						MotorControl_WaitWhileActive(MotorId);
                        StepMotoRunInfo[MotorId].MotorStatus=0; 

						Encoder_Handler(MotorId, FlowerTypeValue);   //2022.4.16
					}
					//#endif
					break;
			}
		}
		//风门电机
		else
		{
			switch (MtrAct.cMotorMode)
			{
				case 0 :  //位置模式
					//SewWindPosAsk_Send(MtrAct.iMotorValue);
					StepMotoRunInfo[MotorId].MotorValueEnd = MtrAct.iMotorValue;
                    StepMotoRunInfo[MotorId].MotorStatus=1; //运行
                    WriteAllPowerSaveInfo(); //2024.10.13
					WindPosCtrl(MtrAct.iMotorValue);
                    
					break;

				case 3 : // 归零模式
					//SewWindPosAsk_Send(0);
					StepMotoRunInfo[MotorId].MotorValueEnd = 0;
                    StepMotoRunInfo[MotorId].MotorStatus=2; //归零
                    WriteAllPowerSaveInfo(); //2024.10.13
					WindSetHome();
                    
					break;

				case 6 : // 参数模式

					break;

				case 7 : // 花型模式
					MotorValue =  MtrAct.iMotorValue ;

					FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSewDprStep[MotorValue];

					StepMotoRunInfo[MotorId].MotorValueEnd = FlowerTypeValue;
                    StepMotoRunInfo[MotorId].MotorStatus=1; //运行
                    WriteAllPowerSaveInfo(); //2024.10.13
					WindPosCtrl(FlowerTypeValue);
                    
					//SewWindPosAsk_Send(FlowerTypeValue);
					break;

			}

		}
	}
	WorkInfo.cEmageStop = 0;
}


//缝头动作表 的 气阀动作
	u8 TempSendfhn[8] = {0};
void TecValveAction(VALVESIGNALINFO ValveSignalInfo[])
{
	u8 TempSendBuf[8] = {0};         //数据接收区   2025.11.14
	int ValSigId = 0;     //编号、状态
	u8  cIDTRUE; //2022.8.31
	u8 cGaoDiYa; //2022.9.8

	u8 Line = 0, Row = 0, j = 0;

	cGaoDiYa = 0;

	memcpy(TempSendBuf, s_ValveData, DevNmb);

	for (j = 0 ; j < 12 ; j++)
	{
		//判断目标类型 0x00气阀，0x01信号
		if ((ValveSignalInfo[j].cValSgnType) == 0x00)  //气阀控制
		{
			if (ValveSignalInfo[j].cValSgnID != 0)   // 确定有动作
			{
				//2022.8.31
				if (ValveSignalInfo[j].cValSgnID == 34)   
				{
					//cIDTRUE =77;//2023.3.16  57;//落袜吹气153;
                    cIDTRUE=GasConfigInfo.GasCheckInfo[34-1].cGasCheckPort;
					cGaoDiYa = 1;
				}
				else if (ValveSignalInfo[j].cValSgnID == 75) //沙盘吹气
				{
					//cIDTRUE = 67; //56;// 154;
                    cIDTRUE=GasConfigInfo.GasCheckInfo[75-1].cGasCheckPort;
					cGaoDiYa = 1;
				}
				else if (ValveSignalInfo[j].cValSgnID == 97)  //铜管上吹气
				{
					//cIDTRUE = 78;//58;// 155; //
                    cIDTRUE=GasConfigInfo.GasCheckInfo[97-1].cGasCheckPort;
					cGaoDiYa = 1;
				}
				else
				{
                  
				  //2023.9.12 按气阀配置表来执行	cIDTRUE = ValveSignalInfo[j].cValSgnID;
                  cIDTRUE=GasConfigInfo.GasCheckInfo[ValveSignalInfo[j].cValSgnID-1].cGasCheckPort;
                    
				}

 
				//	ValSigId = ValveSignalInfo[j].cValSgnID - 129;    //129以前不是缝头的气阀
				ValSigId = cIDTRUE - 129;   //129以前不是缝头的气阀
				if (ValSigId < 0) //不是缝头的气阀直接退出
				{
                   //2024.8.22  121-128 归缝头用
                  if ((ValveSignalInfo[j].cValSgnID == 34)||(ValveSignalInfo[j].cValSgnID == 75)|| (ValveSignalInfo[j].cValSgnID == 97)||(ValveSignalInfo[j].cValSgnID>=121)) 
                  {   
                     TempSendfhn[0]=cIDTRUE;
					///*//
					if (ValveSignalInfo[j].cValSgnState != 0)
					{
					//	SewSockAsk_Send(ValveSignalInfo[j].cValSgnID, 1);
					//	Delayms(5);
					//	SewSockAsk_Send(ValveSignalInfo[j].cValSgnID, 1);
				
                        TempSendfhn[1]=1;
                        SewSewEV_Send(TempSendfhn,5); //2023.2.26
                                      		Delayms(5);
                        SewSewEV_Send(TempSendfhn,5); //2024.4.27                
					}
					else
					{
						//SewSockAsk_Send(ValveSignalInfo[j].cValSgnID, 0);
						//Delayms(5);
						//SewSockAsk_Send(ValveSignalInfo[j].cValSgnID, 0);
						//Delayms(5);
                        TempSendfhn[1]=0;
                        SewSewEV_Send(TempSendfhn,5); //2023.2.26
                              		Delayms(5);
                        SewSewEV_Send(TempSendfhn,5); //2024.4.27             
					}
                    
                   } 
					//*/
               //   //发送袜机的 单个发
                  // SewSewEV_Send(s_ValveData,5); //2023.2.26
                   
				}
				else
				{
					Line = ValSigId / 8 ; //第几排
					Row = ValSigId % 8 ;  //第几个
					if (ValveSignalInfo[j].cValSgnState != 0)
					{
						TempSendBuf[Line] = (TempSendBuf[Line] | (0x01 << Row));
					}
					else
					{
						TempSendBuf[Line] = (TempSendBuf[Line] & (~(0x01 << Row)));
					}
                    
                    
				}
			}
		}
	}
	ChangeValveByData(TempSendBuf, 4);
	memcpy( s_ValveData, TempSendBuf, DevNmb);
    /* 2023.3.16
	if (cGaoDiYa == 1)
	{
		SewSockAsk_Send(156, 2);  //高低压2秒

	}
    */
}


//2022.7.5
void DoActionEV(unsigned char ID, unsigned char status)
{
	unsigned char IDTRUE ;
	u8 TempSendBuf[4] = {0};         //数据接收区
	int ValSigId = 0;     //编号、状态
	u8 Line = 0, Row = 0, j = 0;

	memcpy(TempSendBuf, s_ValveData, DevNmb);
	IDTRUE = ID;

	if (ID == 34) //2023.3.16
	{
		//IDTRUE = 77;
        IDTRUE=GasConfigInfo.GasCheckInfo[34-1].cGasCheckPort;
	}
	else if (ID == 75)
	{
	//	IDTRUE = 67;
        IDTRUE=GasConfigInfo.GasCheckInfo[75-1].cGasCheckPort;
	}
	else if (ID == 97)
	{
		//IDTRUE = 78;
        IDTRUE=GasConfigInfo.GasCheckInfo[97-1].cGasCheckPort;
	}
    else
    {
      IDTRUE=GasConfigInfo.GasCheckInfo[ID-1].cGasCheckPort;  //2023.9.12
    
     } 
	if (IDTRUE > 128)
	{
		ValSigId = IDTRUE - 129;

		Line = ValSigId / 8 ; //第几排
		Row = ValSigId % 8 ;  //第几个

		if (status != 0)
		{
			TempSendBuf[Line] = (TempSendBuf[Line] | (0x01 << Row));
		}
		else
		{
			TempSendBuf[Line] = (TempSendBuf[Line] & (~(0x01 << Row)));
		}

		ChangeValveByData(TempSendBuf, 4);
		memcpy( s_ValveData, TempSendBuf, DevNmb);
	}
}

//检查固定位置信号 2022.7.22
unsigned char CheckSignalAction(unsigned char ID)
{
	u8 cID;
	unsigned long long SignalBits = 0x0000000000000000;   //哪一位检查，哪一位不检查
	unsigned long long a = 0x0000000000000001;
	SIGNALDATAREG SignalDataRegTemp; //2022.9.26 不影响全局的，中断打断出问题
	if (ID > 51)
	{
		cID = ID - 51;
		SignalBits |= ( a << cID ); //确认需要检查的信号位数

		//获取真实信号
		Get_ExitSignal(SignalDataRegTemp.clongdata);
		SignalDataRegTemp.longdata = (SignalDataRegTemp.longdata & SignalBits);
		if (SignalDataRegTemp.longdata != 0)
		{
          if(SewSensLevel[cID]==0)  //2024.4.18  正常
          {  
			return 1;
          }
          else
          {
            return 0;
           }   
		}
		else
		{
          if(SewSensLevel[cID]==0)
          {  
			return 0;
          }
          else
          {
             return 1;
           }  
		}

	}
	return 0;
}
/*
//2022.7.22  固定的位置报警
void SignalActionID(unsigned char ID)
{
	u8 cID;
	unsigned long long TempStandard = 0x0000000000000000;   //这一步的临时标准
	unsigned long long SignalBits = 0x0000000000000000;   //哪一位检查，哪一位不检查
	unsigned long long a = 0x0000000000000001;
	//错误编号，如果有错误该位=1·
	unsigned long long ErrID = 0x0000000000000001;
	unsigned char cDelyaTime = 0; //

	if (ID > 51)
	{
		cID = ID - 51;
		SignalBits |= ( a << cID ); //确认需要检查的信号位数

		TempStandard |= ( a << cID);

		//备份
		ExtSignBit = SignalBits; //存入全局变量备份

		//获取真实信号
		Get_ExitSignal(SignalDataReg.clongdata);

		SignalDataReg.longdata = (SignalDataReg.longdata & SignalBits & CloSigErrorBit); //外部信号 取出需要检查的位数，再去除屏蔽的位号
		TempStandard &= CloSigErrorBit ;//再去除屏蔽的位号

		//备份
		ExternStandard = TempStandard;//需要判断的位数  存入全局变量备份
		//如果外部信号  ！=  标准值 报错
		if (s_SigFaultFlag == 1)
		{
			s_SigFaultFlag = 0;
		}

		if (SignalDataReg.longdata != TempStandard)
		{

#ifndef  NOSINGAL

			if ( s_StepStopState == 0)
			{
				s_SigFaultFlag = 1;
				s_SewWorkState = 3;
				BackLedLevel(s_LedLevelArr[1]);    //灯亮
			}
			//取出错误的编号
			ErrID = SignalDataReg.longdata ^ ExternStandard;
			WorkInfo.SingalErrID = ErrID; //错误信息保留
			//错误处理
			SignalErrorHandle(ErrID);

#endif

		}

	}

}
*/
//只检测这一步的信号
void TecSignalAction(VALVESIGNALINFO ValveSignalInfo[],u16 iAlarmDelay)
{
	u8 cID, i;
	unsigned long long TempStandard = 0x0000000000000000;   //这一步的临时标准
	unsigned long long SignalBits = 0x0000000000000000;   //哪一位检查，哪一位不检查
	unsigned long long a = 0x0000000000000001;
	//错误编号，如果有错误该位=1
	unsigned long long ErrID = 0x0000000000000001;
	u16 cDelyaTime = 0; //
	u16 iAlarmDelay1 = 0; //
    
    if(iAlarmDelay>999)
      
    {
      iAlarmDelay1=999;    
    
     }  
    else
    {
      iAlarmDelay1=iAlarmDelay;
     }  
	for (i = 0 ; i < 12 ; i++)
	{
		if ((ValveSignalInfo[i].cValSgnType) != 0 ) //非0就是信号控制类型
		{
			if (ValveSignalInfo[i].cValSgnID != 0)   //有动作
			{
				cID = ValveSignalInfo[i].cValSgnID - 51; //上位机中51是第一位
				SignalBits |= ( a << cID ); //确认需要检查的信号位数
				//如果该cID要求信号有效  -- 无效还是0  非0就是有效
				if ( ValveSignalInfo[i].cValSgnState != 0 )
                {  
                   if(SewSensLevel[cID]==0)  //正向 2024.4.18
                   {  
					TempStandard |= ( a << cID);
                   }
                    
				}
                else
                {
                  if(SewSensLevel[cID]==1)  //反向 2024.4.18
                  {
                      TempStandard |= ( a << cID);
                   
                   } 
                
                }  

			}
		}
	}
	//备份
	ExtSignBit = SignalBits; //存入全局变量备份

	if ((SewSensInfo[cID].cSens+iAlarmDelay1) != 0)
	{

		while ((SewSensInfo[cID].cSens+iAlarmDelay1)!= cDelyaTime) //2024.6.24
		{

			//获取真实信号
			Get_ExitSignal(SignalDataReg.clongdata);

			SignalDataReg.longdata = (SignalDataReg.longdata & SignalBits & CloSigErrorBit); //外部信号 取出需要检查的位数，再去除屏蔽的位号
			TempStandard &= CloSigErrorBit ;//再去除屏蔽的位号

			//备份
			ExternStandard = TempStandard;//需要判断的位数  存入全局变量备份
			//如果外部信号  ！=  标准值 报错
			if (s_SigFaultFlag == 1)
			{
				s_SigFaultFlag = 0;
			}
			if (SignalDataReg.longdata == TempStandard)
			{
				break;

			}
			cDelyaTime++;
			DelayMS(10);

		}
	}
	else
	{
		//获取真实信号
		Get_ExitSignal(SignalDataReg.clongdata);

		SignalDataReg.longdata = (SignalDataReg.longdata & SignalBits & CloSigErrorBit); //外部信号 取出需要检查的位数，再去除屏蔽的位号
		TempStandard &= CloSigErrorBit ;//再去除屏蔽的位号

		//备份
		ExternStandard = TempStandard;//需要判断的位数  存入全局变量备份
		//如果外部信号  ！=  标准值 报错
		if (s_SigFaultFlag == 1)
		{
			s_SigFaultFlag = 0;
		}

	}

	if (SignalDataReg.longdata != TempStandard)
	{

#ifndef  NOSINGAL

		if ( s_StepStopState == 0)
		{
			s_SigFaultFlag = 1;
			s_SewWorkState = 3;
			BackLedLevel(s_LedLevelArr[1]);    //灯亮
		}
		//取出错误的编号
		ErrID = SignalDataReg.longdata ^ ExternStandard;
		WorkInfo.SingalErrID = ErrID; //错误信息保留
		//错误处理
		SignalErrorHandle(ErrID);

#endif

	}
}

//缝头工艺动作（综合）
void SewTechAction(u8 StartId, u8 EndId)
{
	unsigned char i, cloopPro;

	if (StartId > EndId)
	{
		PRINTF("开始步序大于结束步序||错误");
		return;
	}
	//该标志位为0，表示需要将StartId赋值给SewingStep
	if (s_InitStepState == 0)
	{
		s_SewingStep = StartId;    //将初始值写入
        
        //2023.12.14  单步考虑循环 
		//2022.7.18 循环
		//完成,并且返回步序等于当前发送的步序
		cloopPro = 0;
//		if ((s_SewWorkState == 1) && (s_StopFlag == 1))
		{
			for (i = 0; i < 9; i++) //2022.11.24   2023.3.21   6  2025.8.19
			{
                //2025.3.13  结束必须大于开始才执行
				if (((i == 0) || (i == 1)|| (i == 7))&&(s_RepeatRan[i][1]>(s_RepeatRan[i][0])))   //缝前翻袜  摆动  缝后翻袜
				{
					if (s_RepeatRan[i][2] != 0) //2022.8.29  翻袜次数  摆动次数   这2个等于零直接跳到结束
					{

						if (((s_RepeatRan[i][1]+1) == s_SewingStep) && (s_SewingStep != 0))//判断是否是循环结束步序,s_Step!=0防止是没有循环
						{
							s_RepeatCnt[i]++;

							if (s_RepeatRan[i][0] != 0)
							{
								if (s_RepeatCnt[i] >= s_RepeatRan[i][2])  //2022.9.20
								{
									s_RepeatCnt[i] = 0;
                                     
                                    s_SewingStep = StartId;    //将初始值写入 2023.12.14
								}
								else
								{
									if (i == 1) //接袜延时
									{
										DelayMS(SewTeoFileContext.SewTeoParam.iSlvWaitTime * 100); //延时100毫秒
									}
									s_SewingStep = s_RepeatRan[i][0];
									s_SewStartStep = s_SewingStep;
							//		s_InitStepState = 0;
									cloopPro = 1;
									break;

								}
							}
						}
					}
					else
					{
						//跳过步序 2022.8.29
						if ((s_RepeatRan[i][0] == (s_SewingStep)) && (s_SewingStep > 0))
						{

							if (s_RepeatRan[i][1] > (s_SewingStep)) //跳过
							{

								s_SewingStep = s_RepeatRan[i][1] + 1;
								s_SewStartStep = s_SewingStep;
						//		s_InitStepState = 0;
								cloopPro = 1;
								break;
							}
						}

					}
				}
				else  //   if(SewTeoFileContext.SewTeoParam.iSewType==2) //如果是盲缝就2次
				{
                   if(s_RepeatRan[i][1]>(s_RepeatRan[i][0])) //2025.3.13  结束必须大于开始才执行
                   {  
					if (((s_RepeatRan[i][1]+1) == s_SewingStep) && (s_SewingStep != 0))//判断是否是循环结束步序,s_Step!=0防止是没有循环
					{
						s_RepeatCnt[i]++;

						if (s_RepeatRan[i][0] != 0)
						{
							if (s_RepeatCnt[i] >= s_RepeatRan[i][2])  //2022.9.20  1次就1个
							{
								s_RepeatCnt[i] = 0;
							}
							else
							{
								s_SewingStep = s_RepeatRan[i][0];
								s_SewStartStep = s_SewingStep;
							//	s_InitStepState = 0;
								cloopPro = 1;
								break;

							}
						}
					}
                   }
				}
			}
		}  
        
 		if (cloopPro == 0)
		{
          	s_SewingStep = StartId;    //将初始值写入
        } 
//2203.12.14      
//=======================================        
        
	}

	if (s_SewWorkState != 3)
	{
		//执行缝头工艺动作
		SewStepAction(s_SewingStep);
	}

	if (s_StopFlag == 0)  //自动切换成单步标志位，0 代表自动切换单步，此时将当前步序给缝头综合动作的结束步序
	{
		EndId = s_SewingStep;
		s_SewEndStep = s_SewingStep;
	}

	if (s_SewingStep == EndId)  //判断当前歩序结束
	{
		//标志位清空
		s_StepTecMode = NoTeching;
		s_InitStepState = 0;
		if (s_SewingStep == s_SewStepTotal) //如果当前的步序等于总步序就把步序和工作状态标志位置0
		{
			s_SewingStep = 0;
			s_SewStartStep = 0;  //在执行时有赋值，结束清零
			s_SewEndStep = 0;
			s_StopFlag = 1;  //总步序完成后，将缝头复位01-15单步/自动模式清零
			//2022.9.23
			s_SewResetState = 1;
			s_SewRreFinshStep = 0; //2022.9.23
			s_SewBigStep = 0; //2022.9.24
            
             s_PlateLRMStop=0; //2024.5.21  摆臂保护恢复
         //    WorkInfo.cPowerWorkState=0x55;  //掉电不用恢复    掉电最好可以上位机自动复位
             WriteAllPowerSaveInfo();//2024.9.25    
		}
	}
	else
	{
		//2022.7.18 循环
		//完成,并且返回步序等于当前发送的步序
		cloopPro = 0;
		if ((s_SewWorkState == 1) && (s_StopFlag == 1))
		{
			for (i = 0; i < 9; i++) //2022.11.24   2023.3.21   6  2025.8.19  缝后压袜次数
			{
                //2025.3.13  结束必须大于开始才执行
				if (((i == 0) || (i == 1)|| (i == 7))&&(s_RepeatRan[i][1]>(s_RepeatRan[i][0])))   //缝前翻袜  摆动  缝后翻袜
				{
					if (s_RepeatRan[i][2] != 0) //2022.8.29  翻袜次数  摆动次数   这2个等于零直接跳到结束
					{

						if ((s_RepeatRan[i][1] == s_SewingStep) && (s_SewingStep != 0))//判断是否是循环结束步序,s_Step!=0防止是没有循环
						{
							s_RepeatCnt[i]++;

							if (s_RepeatRan[i][0] != 0)
							{
								if (s_RepeatCnt[i] >= s_RepeatRan[i][2])  //2022.9.20
								{
									s_RepeatCnt[i] = 0;

								}
								else
								{
									if (i == 1) //接袜延时
									{
										DelayMS(SewTeoFileContext.SewTeoParam.iSlvWaitTime * 100); //延时100毫秒
									}
									s_SewingStep = s_RepeatRan[i][0];
									s_SewStartStep = s_SewingStep;
									s_InitStepState = 0;
									cloopPro = 1;
									break;

								}
							}
						}
					}
					else
					{
						//跳过步序 2022.8.29
						if ((s_RepeatRan[i][0] == (s_SewingStep + 1)) && (s_SewingStep > 0))
						{

							if (s_RepeatRan[i][1] > (s_SewingStep + 1))
							{

								s_SewingStep = s_RepeatRan[i][1] + 1;
								s_SewStartStep = s_SewingStep;
								s_InitStepState = 0;
								cloopPro = 1;
								break;
							}
						}
					}
				}
				else  //   if(SewTeoFileContext.SewTeoParam.iSewType==2) //如果是盲缝就2次
				{
                  if(s_RepeatRan[i][1]>(s_RepeatRan[i][0])) //2025.3.13  结束必须大于开始才执行
                  {                      
					if ((s_RepeatRan[i][1] == s_SewingStep) && (s_SewingStep != 0))//判断是否是循环结束步序,s_Step!=0防止是没有循环
					{
						s_RepeatCnt[i]++;

						if (s_RepeatRan[i][0] != 0)
						{
							if (s_RepeatCnt[i] >= s_RepeatRan[i][2])  //2022.9.20  1次就1个
							{
								s_RepeatCnt[i] = 0;
							}
							else
							{
								s_SewingStep = s_RepeatRan[i][0];
								s_SewStartStep = s_SewingStep;
								s_InitStepState = 0;
								cloopPro = 1;
								break;

							}
						}
					}
                  }  
				}
			}
		}

		if (cloopPro == 0)
		{
			//空闲且自动模式下歩序加1
			if ((s_SewWorkState == 1) && (s_StopFlag == 1))
			{
				s_SewingStep++;
			}
			s_InitStepState = 1; // 置1，SewingStep++变成下一步，下次不用再赋初值了
		}
        
	}
}


//执行第StepNum步
void SewStepAction(u8 StepNum)
{
	int i = 0;
	int iNum = 0;
	if (StepNum == 0)
	{
      	s_SewWorkState = 1;  //2023.9.8   
		return ;
	}
	for (i = 0; i < 4; i++)  //向上位机回复大步号
	{
		iNum += (u16)SewTeoFileContext.SewTeoStats.SewTeoItem[i].cItemStepNum;
		if (s_SewingStep <= iNum)
		{
			s_SewBigStep = i;
			s_SewRreFinshStep = s_SewBigStep; //2022.10.13
			break;
		}
	}
	//将机器状态置于工作状态
	s_SewWorkState = 0;

	PRINTF("缝头模式：%d  缝头动作开始:%d", s_StepTecMode, StepNum);
	SewingAction(SewTeoFileContext.SewTeoAct[StepNum - 1]);

	//如果不是机器急停状态，机器空闲（完成）
	if ((s_SewWorkState != 2) && (s_SewWorkState != 3))
	{
		//将机器状态恢复空闲状态
		s_SewWorkState = 1;
		s_MotorFaultFlag = 0;  //电机无故障
	}
	else
	{
		s_StopFlag = 0; //故障切换到单步
		s_SewStartStep = StepNum;
		s_SewEndStep = StepNum;
       
	}
}



//缝头动作 ---气阀动作、电机动作、信号动作
void  SewingAction(SEWTEOACT pSewTeoAct)
{
	//u8  ActCmd = 0 , RstCmd = 0 ; //动作指令，复位指令
	u8 i = 0;

	//ActCmd = Array->cActCmd ;      //动作指令 --不知道怎么用的
	//RstCmd = Array->cResetCmd;     //复位指令 --不知道怎么用的
	//动作延时时间

	//缝头动作
	if (pSewTeoAct.cActCmd == 1)
	{
		//缝头开始
		SewingBegin();

		// 判断添加步序终止标志位
		if ( s_StepStopState == 1)
		{
			s_StepStopState = 0;
			return;  //如果急停，直接退出，不检查信号
		}
	}
	else
	{
		//落袜检测开始
		if (pSewTeoAct.cActCmd == 3)
		{
			s_FallStock = 1;
			s_FallStockCount = 0;
		}
    //17摆臂保护暂停
  		else if (pSewTeoAct.cActCmd == 17)
        {
              s_PlateLRMStop=1; //2024.5.21
        
        }  
        //18摆臂保护恢复
        else if(pSewTeoAct.cActCmd == 18)
        {
              s_PlateLRMStop=0; //2024.5.21
               
         }  
        //===== 1动作延时
		DelayMSRun( pSewTeoAct.iActDelay);    //2023.7.31
        
//2025.12.4  加100ms延时        
         // DelayMSRun(100);
		//2 气阀动作
//		TecValveAction(pSewTeoAct.ValveSignalInfo);
        
        
        
  //2023.9.2
 		//3 报警延时时间
        //2024.6.24   改为
        
	//	DelayMSRun( pSewTeoAct.iAlarmDelay); //2023.7.31       
        
        		//4 检查信号动作
		TecSignalAction(pSewTeoAct.ValveSignalInfo,pSewTeoAct.iAlarmDelay/10); //2024.6.24
        
        if(s_SigFaultFlag == 1 )   //信号错误直接退出
        {
       			return;  //如果急停，直接退出，不检查信号 
        
         }
        
 		//2 气阀动作   2024.6.24
		TecValveAction(pSewTeoAct.ValveSignalInfo);
        
        WriteAllPowerSaveInfo();
		
		for(i = 0; i < 6; i++) // 2026.1.21
		{
			s16 MotorValue = 0;
			short iMotoSpeed = 0;     // 频率转化为速度 每分钟
			MotorValue = pSewTeoAct.MotorActInfo[i].iMotorValue;
			// 查找当前内容中是否有设置频率的，如果有设置频率则首先执行
			if(pSewTeoAct.MotorActInfo[i].cMotorMode == 1)
			{
				
				s_PlateLRM = 0; //2022.7.19
				if(MotorValue == 1) //2022.9.20
				{
					iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd1;
				}
				else if(MotorValue == 2)
				{
					iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd2;
				}
				else if(MotorValue == 3)
				{
					iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd3;
				}
				else if(MotorValue == 4)
				{
					iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd4;
				}
				else
				{
					iMotoSpeed = MotorValue * 60 / 400;  //每分钟转速 2022.4.22
					if(iMotoSpeed < 5)
					{
						iMotoSpeed = 5;
					}
				}
			}
		}
		//走6步电机动作
		for (i = 0; i < 6; i++)
		{
			TecMotorAction(pSewTeoAct.MotorActInfo[i]);////缝头动作表 的 电机动作
			if (s_StepStopState == 1)
			{
				s_StepStopState = 0;
				return;  //0 运行 1停止 ，如果急停，直接退出，不检查信号
			}
		}
        WriteAllPowerSaveInfo();  //2024.10.13 风门最后不写数据
		s_SewMotorContinuFlag = 0; //2022.10.13
		//恢复 2022.6.24 恢复速度
		for (i = 0; i < 8; i++)
		{
			if (WorkInfo.cMotoSpeedChange[i] == 1)
			{
				if (SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed != 0)
				{
					MotorControl_SetParam(i, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed)); //设置电机默认速度
					MotorControl_WaitWhileActive(i);
                    //2025.3.15 重设归零速度
 					MotorControl_SetParam(i, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotZeroSpeed)); //设置电机默认速度
					MotorControl_WaitWhileActive(i);                   
                    
				}
				WorkInfo.cMotoSpeedChange[i] = 0;
			}
		}
        
		//等待电机停转
		Delayms(500);
		//报警延时时间
//2023.9.2		DelayMSRun( pSewTeoAct.iAlarmDelay); //2023.7.31

		// 判断添加步序终止标志位
		if (s_StepStopState == 1)
		{
			s_StepStopState = 0;
			return;  //如果急停，直接退出，不检查信号
		}

		//检查信号动作
//2023.9.2		TecSignalAction(pSewTeoAct.ValveSignalInfo);

		//落袜检测结束
		if (pSewTeoAct.cActCmd == 4)
		{
			s_FallStock = 0;
			//0 -开 1-关   76-51  0  开始  2024.4.19
			if (((SewSensInfo[25].cEnable&0X0F) == 0) && (WorkInfo.cSewCurrMode == 0)) //2022.9.4  WorkInfo.cSewCurrMode  =0 正常  =1  测试模式
			{
				if (s_FallStockCount < SewSensInfo[25].cSens) //
				{
					s_FallStockCount = 0;
					//落袜要报警
					//2022.8.15            SignalActionID(76);
					//

					//          		//0 -开 1-关   76-51  0  开始
					//                  if (SewSensInfo[25].cEnable == 0)
					//                  {
					if ( s_StepStopState == 0)
					{
						s_SewWorkState = 3;
						s_SpecialAlarmType = 1; // 2022.8.31 落袜报警

						BackLedLevel(s_LedLevelArr[1]);    //灯亮
					}
					//                 }
				}
				else
				{
					s_FallStockCount = 0;

				}
			}
			else
			{
				s_FallStockCount = 0;
			}
		}
	}
}


//缝头开始
void  SewingBegin(void)
{
	//static int32_t PlatePos;
	//MotorControl_CmdGoTo(SewPlateMotor, FIRSTNEEDLEPOS);
	//MotorControl_WaitWhileActive(SewPlateMotor);  //对齐第一针

	s_SewNeedleCount = 0;
	WorkInfo.cSewNNum = 0;

	Get_Encoder_Single(SewPlateMotor);//编码器的值

	//2022.11.24
	if (SewTeoFileContext.SewTeoParam.iSewType == 2) //如果是盲缝就2次
	{
		if (s_RepeatCnt[5] == 0)
		{
			//第1次缝
			if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 0) //全部
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//缝前第一针

				//需要转动的总针数
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;   2025.10.7
				//电机需要的总脉冲

			//	PulseNum = (180 * RATIOS * SewCLK) / 360;//2022.4.21//(360 * RATIOS * 400 * SewTeoFileContext.SewTeoParam.iSewAddNdl / MachineNeedleNum + 180 * RATIOS * 400) / 360;
			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
                if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
                {  
                   PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
            
                    if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                               >(BasicInfo.iPinCaseAmount / 4))
                   {
                      PulseNum++;
                   
                   }             
                }
                else
                {
                   PulseNum = (180 * RATIOS * SewCLK) / 360;
                 }  
                
                
                s_SewRunCount = SewTeoFileContext.SewTeoParam.iStichFirstNum; //2022.11.24  iStichFirstNum

			}
			else if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 1) //奇数
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//缝前第一针
				//需要转动的总针数
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 4 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
                
 			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
                if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
                {  
                   PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
                   
                   if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                               >(BasicInfo.iPinCaseAmount / 4))
                   {
                      PulseNum++;
                   
                   }          
                }
                else
                {
                   PulseNum = (180 * RATIOS * SewCLK) / 360;
                 }                 
              //	PulseNum = (180 * RATIOS * SewCLK) / 360;//-(400 * RATIOS / BasicInfo.iPinCaseAmount);

				s_SewRunCount = SewTeoFileContext.SewTeoParam.iStichFirstNum; //2022.11.24  iStichFirstNum
			}
			else if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 2) //偶数  加一针
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos + (SewCLK * RATIOS / BasicInfo.iPinCaseAmount);; //缝前第一针 //2023.5.8
				//需要转动的总针数
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 4 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
                
 			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
                if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
                {  
                   PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
                   if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                               >(BasicInfo.iPinCaseAmount / 4))
                   {
                      PulseNum++;
                   
                   }           
                }
                else
                {
                   PulseNum = (180 * RATIOS * SewCLK) / 360;
                 }                 
			//	PulseNum = (180 * RATIOS * SewCLK) / 360;//-(400 * RATIOS / BasicInfo.iPinCaseAmount);
				s_SewRunCount = SewTeoFileContext.SewTeoParam.iStichFirstNum; //2022.11.24  iStichFirstNum
			}
			else
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//缝前第一针
				//需要转动的总针数
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
				//电机需要的总脉冲
			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
                if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
                {  
                   PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
                    if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                               >(BasicInfo.iPinCaseAmount / 4))
                   {
                      PulseNum++;
                   
                   }    
                }
                else
                {
                   PulseNum = (180 * RATIOS * SewCLK) / 360;
                 }  
			//	PulseNum = (180 * RATIOS * SewCLK) / 360;//2022.4.21//(360 * RATIOS * 400 * SewTeoFileContext.SewTeoParam.iSewAddNdl / MachineNeedleNum + 180 * RATIOS * 400) / 360;
				s_SewRunCount = 0; //2022.11.24
			}
		}
		else
		{
			//第2次缝
			if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 0) //全部
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//缝前第一针
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
                
 			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
                if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
                {  
                   PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
                   if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                               >(BasicInfo.iPinCaseAmount / 4))
                   {
                      PulseNum++;
                   
                   }             
                }
                else
                {
                   PulseNum = (180 * RATIOS * SewCLK) / 360;
                 }                 
			//	PulseNum = (180 * RATIOS * SewCLK) / 360;
				s_SewRunCount = SewTeoFileContext.SewTeoParam.iStichSecondNum; //2022.11.24  iStichFirstNum
			}
			else if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 1) //奇数
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//缝前第一针
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 4 ;
 			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
                if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
                {  
                   PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
                    if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                               >(BasicInfo.iPinCaseAmount / 4))
                   {
                      PulseNum++;
                   
                   }                
                }
                else
                {
                   PulseNum = (180 * RATIOS * SewCLK) / 360;
                 }                 
                
			//	PulseNum = (180 * RATIOS * SewCLK) / 360;//-(400 * RATIOS / BasicInfo.iPinCaseAmount);
				s_SewRunCount = SewTeoFileContext.SewTeoParam.iStichSecondNum; //2022.11.24  iStichFirstNum

			}
			else if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 2) //偶数  加一针
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos + (SewCLK * RATIOS / BasicInfo.iPinCaseAmount); //缝前第一针  2023.5.14
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 4 ;
 			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
                if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
                {  
                   PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
                    if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                               >(BasicInfo.iPinCaseAmount / 4))
                   {
                      PulseNum++;
                   
                   }             
                }
                else
                {
                   PulseNum = (180 * RATIOS * SewCLK) / 360;
                 }                 
			//	PulseNum = (180 * RATIOS * SewCLK) / 360;//-(400 * RATIOS / BasicInfo.iPinCaseAmount);
				s_SewRunCount = SewTeoFileContext.SewTeoParam.iStichSecondNum; //2022.11.24  iStichFirstNum
			}
			else
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//缝前第一针
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
 			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
                if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
                {  
                  
                   PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
                   if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                               >(BasicInfo.iPinCaseAmount / 4))
                   {
                      PulseNum++;
                   
                   }  
                }
                else
                {
                   PulseNum = (180 * RATIOS * SewCLK) / 360;
                 }                 
			//	PulseNum = (180 * RATIOS * SewCLK) / 360;
				s_SewRunCount = 0; //2022.11.24
			}
		}
	}
	else
	{
      if (SewTeoFileContext.SewTeoParam.iSewType == 1) //如果是每针缝2次  2023.12.13
      {
        s_SewRunCount = 2; //2022.11.24  2针
      }
      else
      {
        s_SewRunCount = 0; //2022.11.24
      }  
		SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//缝前第一针

		//需要转动的总针数
		SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
		//电机需要的总脉冲
			    //2025.10.7 最后一阵 到 第一针
                //2025.10.7 修正
          if(SewTeoFileContext.SewTeoParam.iSewLastNdl>SewTeoFileContext.SewTeoParam.iSewFirst0Pos)
          {  
             PulseNum = (BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)/(BasicInfo.iPinCaseAmount / 2-1);
             if(((BasicInfo.iPinCaseAmount / 2)*(SewTeoFileContext.SewTeoParam.iSewLastNdl-SewTeoFileContext.SewTeoParam.iSewFirst0Pos)%(BasicInfo.iPinCaseAmount / 2-1))
                         >(BasicInfo.iPinCaseAmount / 4))
             {
                PulseNum++;
             
             }              
          }
          else
          {
             PulseNum = (180 * RATIOS * SewCLK) / 360;
           }  
	//	PulseNum = (180 * RATIOS * SewCLK) / 360;//2022.4.21//(360 * RATIOS * 400 * SewTeoFileContext.SewTeoParam.iSewAddNdl / MachineNeedleNum + 180 * RATIOS * 400) / 360;
//		s_SewRunCount = 0; //2022.11.24
	}

	if (SewTeoFileContext.SewTeoParam.iSewNdlWid > 10) //半针  2022.9.7
	{
		PulseNumAfter = SewTeoFileContext.SewTeoParam.iSewAfterNdl * SewCLK * RATIOS / BasicInfo.iPinCaseAmount;
	}
	else
	{
		PulseNumAfter = SewTeoFileContext.SewTeoParam.iSewAfterNdl * SewCLK * RATIOS * SewTeoFileContext.SewTeoParam.iSewNdlWid / (10 * BasicInfo.iPinCaseAmount);
	}
	/*  2022.9.7
	if (SewTeoFileContext.SewTeoParam.iSewNdlWid == 0) //半针
	{
		PulseNumAfter = SewTeoFileContext.SewTeoParam.iSewAfterNdl * 200 * RATIOS / (BasicInfo.iPinCaseAmount);
	}
	else
	{
		PulseNumAfter = SewTeoFileContext.SewTeoParam.iSewAfterNdl * 400 * RATIOS / BasicInfo.iPinCaseAmount;
	}
	    */
	/*
	//缝头针数计数器 <  文件缝前参数  （缝前未完成）
	if (s_SewNeedleCount < SewTeoFileContext.SewTeoParam.iSewFrontNdl)
	{
		s_SewingMode = BeforeSewing; //缝头标志位  置为  空转标志
		MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd);
	}
	//缝前已经完成，直接进行缝中
	else
	{
		s_SewingMode = IsSewing; //缝头标志位  置为 缝头ing标志
		MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
	}
	*/
	s_SewingMode = IsSewing; //缝头标志位  置为 缝头ing标志
	WorkInfo.cSewNNumSpeed = 0;
    s_CheckStatePro=0; //2023.6.17 第一下降沿个不效验
	//MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd);
    //2025.8.20
    if(BeforeAfterSpd>SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd)
    {
       MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
    }  
    else
    {  
       MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd);
    }    
    s_SewPinRunPro=1;//2023.12.30
    
    iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
    iSewSingSpeed=BeforeAfterSpd; // 缝头机速度			
                            
	//MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
    //2024.9.24
    s_QueryMotorID = SewPlateMotor; 
	Powerstep01_1_WaitReach(SewPlateMotor); //等待电机到位
}


//缝头基本复位
/*
void SewBasResetAction(void)
{
	//当前步序中的动作复位步序
	s_SewBigStep = 4;
	u8 cStepNum = SewTeoFileContext.SewTeoStats.SewTeoItem[s_SewBigStep].cItemStepNum;

	if (s_SewWorkState != 3)		//不是故障停车,正常运行
	{
		SewResetStepAction(s_SewResetStep, 0);  //执行动作复位的步序
	}
	if (s_SewWorkState == 1)	//空闲状态下继续进行
	{
		s_SewResetStep++;
	}

	if (s_SewResetStep > cStepNum) //如果当前的步序大于总步序就把步序和工作状态标志位置0
	{
		s_StepTecMode = NoTeching;
		s_SewRreFinshStep = s_SewBigStep; //2022.9.23
		s_SewBigStep = 0;
		s_SewResetStep = 0;
		s_SewingStep = 0;
		s_SewWorkState = 1;
		s_SewResetState = 1;  //缝头基本复位动作结束
		s_SewStartStep = 0;
		s_SewEndStep = 0; //2022.8.3
		s_StopFlag = 1;  //2022.9.17  切为自动
        
        s_SewingMode = NoSewing; //2023.6.18
        
        s_PowerResetState=1; //2023.7.18 执行过基本复位后，电机归零时间变短

	}
}
*/
void SewBasResetAction(u8 StartId, u8 EndId)  //2023.12.9  基本复位可以单步
{

    
	//当前步序中的动作复位步序
	s_SewBigStep = 4;
	u8 cStepNum = SewTeoFileContext.SewTeoStats.SewTeoItem[s_SewBigStep].cItemStepNum;
      
 	if (s_InitStepState == 0)
	{
		s_SewResetStep = StartId;    //将初始值写入
	}
	if (s_SewWorkState != 3)
	{
		SewResetStepAction(s_SewResetStep, 0);  //执行动作复位的步序
	}
	if (s_StopFlag == 0)  //自动切换成单步标志位，0 .自动切换单步，此时将当前步序给缝头复位动作的结束步序
	{
		EndId = s_SewResetStep;//2022.8.9 s_SewResetEndStep;
		s_SewResetEndStep = EndId; //
	}   

    
  /*  
	if (s_SewWorkState != 3)		//不是故障停车,正常运行
	{
		SewResetStepAction(s_SewResetStep, 0);  //执行动作复位的步序
	}
	if (s_SewWorkState == 1)	//空闲状态下继续进行
	{
		s_SewResetStep++;
	}   
	if (s_SewResetStep > cStepNum) //如果当前的步序大于总步序就把步序和工作状态标志位置0
	{
		s_StepTecMode = NoTeching;
		s_SewRreFinshStep = s_SewBigStep; //2022.9.23
		s_SewBigStep = 0;
		s_SewResetStep = 0;
		s_SewingStep = 0;
		s_SewWorkState = 1;
		s_SewResetState = 1;  //缝头基本复位动作结束
		s_SewStartStep = 0;
		s_SewEndStep = 0; //2022.8.3
		s_StopFlag = 1;  //2022.9.17  切为自动
        
        s_SewingMode = NoSewing; //2023.6.18
        
        s_PowerResetState=1; //2023.7.18 执行过基本复位后，电机归零时间变短

	}
    */
	if (s_SewResetStep == EndId)  //单步时候 相同  缝头按停止会在做一次
	{
		s_StepTecMode = NoTeching;
		s_InitStepState = 0;
		if (s_SewResetStep == cStepNum) //  如果当前的步序等于总步序就把步序和工作状态标志位置0
		{
			if (s_SewWorkState == 1)
			{


				s_SewResetStep = 0;
				s_SewResetStartStep = 0;  //在执行时有赋值，结束清零
				s_SewResetEndStep = 0;
				s_SewRreFinshStep = s_SewBigStep; //2022.9.23
				s_SewBigStep = 0;
				s_StopFlag = 1;   //总步序完成后，将缝头连续单步/自动模式清零

				s_SewStartStep = 0;
				s_SewEndStep = 0; //2022.8.3

				s_SewResetState = 1;  //缝头基本复位动作结束      2022.9.23
                
                 s_SewingMode = NoSewing; //2023.6.18
                 //2023.7.31
                 s_SewWorkState = 1;
                 s_PowerResetState=1; //2023.7.18 执行过基本复位后，电机归零时间变短  2024.2.17 
                 
                 s_PlateLRMStop=0; //2024.5.21  摆臂保护恢复
                 

			}
		}
	}
	else
	{
		//没有按下急停按钮的时候才+1
		if (s_SewResetStep == cStepNum) //如果当前的步序等于总步序就把步序和工作状态标志位置0
		{
			if (s_SewWorkState == 1)
			{

                    s_StepTecMode = NoTeching;
                    s_SewResetStep = 0;
                    s_SewResetStartStep = 0;  //在执行时有赋值，结束清零
                    s_SewResetEndStep = 0;
                    s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                    s_SewBigStep = 0;
                    s_StopFlag = 1;   //总步序完成后，将缝头连续单步/自动模式清零

                    s_SewStartStep = 0;
                    s_SewEndStep = 0; //2022.8.3

                    s_SewResetState = 1;  //缝头基本复位动作结束      2022.9.23
                    
                    s_SewingMode = NoSewing; //2023.6.18
                    
                     //2023.7.31
                    s_SewWorkState = 1;
                    
                    s_PowerResetState=1; //2023.7.18 执行过基本复位后，电机归零时间变短

			}
		}
		else
		{
			if ((s_SewWorkState == 1) && (s_StopFlag == 1))
			{
				s_SewResetStep++;
			}
			s_InitStepState = 1; // 置1，s_SewResetStep++变成下一步，下次不用再赋初值了
		}
	}    
}

//缝头复位动作 ( 01-15)
void SewResetAction(u8 StartId, u8 EndId)
{
	if (s_ResetID < 1)  // 2022.9.17  1基本复位故障也到这里    2
	{
		return;
	}

	s_SewBigStep = s_ResetID + 3;//s_ResetID 缝头复位ID号 0,禁止复位 1.基本复位2.缝头复位   //2022.6.25 +3 改+4
	s_SewResetStepTotal = SewTeoFileContext.SewTeoStats.SewTeoItem[s_SewBigStep].cItemStepNum; //当前步序中的动作复位步序

	if (s_InitStepState == 0)
	{
		s_SewResetStep = StartId;    //将初始值写入
	}
	if (s_SewWorkState != 3)
	{
		SewResetStepAction(s_SewResetStep, 1);  //执行动作复位的步序
	}
	if (s_StopFlag == 0)  //自动切换成单步标志位，0 .自动切换单步，此时将当前步序给缝头复位动作的结束步序
	{
		EndId = s_SewResetStep;//2022.8.9 s_SewResetEndStep;
		s_SewResetEndStep = EndId; //
	}
	if (s_SewResetStep == EndId)  //单步时候 相同  缝头按停止会在做一次
	{
		s_StepTecMode = NoTeching;
		s_InitStepState = 0;
		if (s_SewResetStep == s_SewResetStepTotal) //  如果当前的步序等于总步序就把步序和工作状态标志位置0
		{
			if (s_SewWorkState == 1)
			{
              if(s_SewBigStep>=24) //校准 2023.7.17
              {
                    s_StepTecMode = NoTeching;
                    s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                    //2022.9.23  s_SewResetState==1,可以执行缝头开始
                    if ((s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
                    {
                        s_SewResetState = 1;  //缝头基本复位动作结束

                    }
                   if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
                   {
                     //缝头中穿线，缝头步段保留
                     s_SewResetState = 1;  //缝头基本复位动作结束
                     if((s_SewBigStep==39))
                     {
                       s_SewResetState=2;

                     }
                     s_SewResetStep=0; //2023.6.17
                   }
                   else   
                   {  
                    s_SewBigStep = 0;
                    s_SewResetStep = 0;
                    s_SewingStep = 0;
                    s_SewWorkState = 1;
                   }
               
                
              }
              else
              {  
				s_SewResetStep = 0;
				s_SewResetStartStep = 0;  //在执行时有赋值，结束清零
				s_SewResetEndStep = 0;
				s_SewRreFinshStep = s_SewBigStep; //2022.9.23
				s_SewBigStep = 0;
				s_StopFlag = 1;   //总步序完成后，将缝头连续单步/自动模式清零

				s_SewStartStep = 0;
				s_SewEndStep = 0; //2022.8.3

				s_SewResetState = 1;  //缝头基本复位动作结束      2022.9.23
                
                 s_SewingMode = NoSewing; //2023.6.18
                 //2023.7.31
                 s_SewWorkState = 1;
                 
                 s_PlateLRMStop=0; //2024.5.21  摆臂保护恢复
              }

			}
		}
	}
	else
	{
		//没有按下急停按钮的时候才+1
		if (s_SewResetStep == s_SewResetStepTotal) //如果当前的步序等于总步序就把步序和工作状态标志位置0
		{
			if (s_SewWorkState == 1)
			{
                if(s_SewBigStep>=24) //校准  2023.7.17
                {
                        s_StepTecMode = NoTeching;
                        s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                        //2022.9.23  s_SewResetState==1,可以执行缝头开始
                        if ((s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
                        {
                            s_SewResetState = 1;  //缝头基本复位动作结束

                        }
                       if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
                       {
                         //缝头中穿线，缝头步段保留
                         s_SewResetState = 1;  //缝头基本复位动作结束
                         if((s_SewBigStep==39))
                         {
                           s_SewResetState=2;

                         }
                         s_SewResetStep=0; //2023.6.17
                       }
                       else   
                       {  
                        s_SewBigStep = 0;
                        s_SewResetStep = 0;
                        s_SewingStep = 0;
                        s_SewWorkState = 1;
                       }
                
                
                }
                else
                {  
                    s_StepTecMode = NoTeching;
                    s_SewResetStep = 0;
                    s_SewResetStartStep = 0;  //在执行时有赋值，结束清零
                    s_SewResetEndStep = 0;
                    s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                    s_SewBigStep = 0;
                    s_StopFlag = 1;   //总步序完成后，将缝头连续单步/自动模式清零

                    s_SewStartStep = 0;
                    s_SewEndStep = 0; //2022.8.3

                    s_SewResetState = 1;  //缝头基本复位动作结束      2022.9.23
                    
                    s_SewingMode = NoSewing; //2023.6.18
                    
                     //2023.7.31
                    s_SewWorkState = 1;
                    
                    s_PlateLRMStop=0; //2024.5.21  摆臂保护恢复                   
                    
                }
			}
		}
		else
		{
			if ((s_SewWorkState == 1) && (s_StopFlag == 1))
			{
				s_SewResetStep++;
			}
			s_InitStepState = 1; // 置1，s_SewResetStep++变成下一步，下次不用再赋初值了
		}
	}
}


//缝头校准动作 ( 24-35)   38 39 缝头张力断后，处理
void SewCheckAction(u8 StartId, u8 EndId) //(u8 cSewBigStep)
{
 	if (s_ResetID < 1)  // 2022.9.17  1基本复位故障也到这里    2
	{
		return;
	}

	s_SewBigStep = s_ResetID;// + 3;//s_ResetID 缝头复位ID号 0,禁止复位 1.基本复位2.缝头复位   //2022.6.25 +3 改+4
	s_SewResetStepTotal = SewTeoFileContext.SewTeoStats.SewTeoItem[s_SewBigStep].cItemStepNum; //当前步序中的动作复位步序

	if (s_InitStepState == 0)
	{
		s_SewResetStep = StartId;    //将初始值写入
	}
	if (s_SewWorkState != 3)
	{
		SewResetStepAction(s_SewResetStep, 1);  //执行动作复位的步序
	}
	if (s_StopFlag == 0)  //自动切换成单步标志位，0 .自动切换单步，此时将当前步序给缝头复位动作的结束步序
	{
		EndId = s_SewResetStep;//2022.8.9 s_SewResetEndStep;
		s_SewResetEndStep = EndId; //
	}
	if (s_SewResetStep == EndId)  //单步时候 相同  缝头按停止会在做一次
	{
		s_StepTecMode = NoTeching;
		s_InitStepState = 0;
		if (s_SewResetStep == s_SewResetStepTotal) //  如果当前的步序等于总步序就把步序和工作状态标志位置0
		{
			if (s_SewWorkState == 1)
			{
                            if(s_SewBigStep>=24) //校准 2023.7.17
                            {
                                  s_StepTecMode = NoTeching;
                                  s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                                  //2022.9.23  s_SewResetState==1,可以执行缝头开始  2024.1.26  (s_SewBigStep == 24) ||  2024.3.21
                                  if ((s_SewBigStep == 24) || (s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
                                  {
                                      s_SewResetState = 1;  //缝头基本复位动作结束

                                  }
                                 if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
                                 {
                                   //缝头中穿线，缝头步段保留
                                   s_SewResetState = 1;  //缝头基本复位动作结束
                                   if((s_SewBigStep==39))
                                   {
                                     s_SewResetState=2;

                                   }
                                   s_SewResetStep=0; //2023.6.17
                                 }
                                 else   
                                 {  
                                  s_SewBigStep = 0;
                                  s_SewResetStep = 0;
                                  s_SewingStep = 0;
                                  s_SewWorkState = 1;
                                 }
                             
                              
                            }
                            else
                            {  
                                              s_SewResetStep = 0;
                                              s_SewResetStartStep = 0;  //在执行时有赋值，结束清零
                                              s_SewResetEndStep = 0;
                                              s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                                              s_SewBigStep = 0;
                                              s_StopFlag = 1;   //总步序完成后，将缝头连续单步/自动模式清零

                                              s_SewStartStep = 0;
                                              s_SewEndStep = 0; //2022.8.3

                                              s_SewResetState = 1;  //缝头基本复位动作结束      2022.9.23
                              
                                              s_SewingMode = NoSewing; //2023.6.18
                                                //2023.7.31
                                                 s_SewWorkState = 1;
                            }

			}
		}
	}
	else
	{
		//没有按下急停按钮的时候才+1
		if (s_SewResetStep == s_SewResetStepTotal) //如果当前的步序等于总步序就把步序和工作状态标志位置0
		{
			if (s_SewWorkState == 1)
			{
                            if(s_SewBigStep>=24) //校准  2023.7.17
                            {
                                    s_StepTecMode = NoTeching;
                                    s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                                    //2022.9.23  s_SewResetState==1,可以执行缝头开始  2024.1.26   (s_SewBigStep == 24) ||  2024.3.21
                                    if ( (s_SewBigStep == 24) ||(s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
                                    {
                                        s_SewResetState = 1;  //缝头基本复位动作结束

                                    }
                                   if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
                                   {
                                     //缝头中穿线，缝头步段保留
                                     s_SewResetState = 1;  //缝头基本复位动作结束
                                     if((s_SewBigStep==39))
                                     {
                                       s_SewResetState=2;

                                     }
                                     s_SewResetStep=0; //2023.6.17
                                   }
                                   else   
                                   {  
                                    s_SewBigStep = 0;
                                    s_SewResetStep = 0;
                                    s_SewingStep = 0;
                                    s_SewWorkState = 1;
                                   }
                            
                            
                            }
                            else
                            {  
                                s_StepTecMode = NoTeching;
                                s_SewResetStep = 0;
                                s_SewResetStartStep = 0;  //在执行时有赋值，结束清零
                                s_SewResetEndStep = 0;
                                s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                                s_SewBigStep = 0;
                                s_StopFlag = 1;   //总步序完成后，将缝头连续单步/自动模式清零

                                s_SewStartStep = 0;
                                s_SewEndStep = 0; //2022.8.3

                                s_SewResetState = 1;  //缝头基本复位动作结束      2022.9.23
                                
                                s_SewingMode = NoSewing; //2023.6.18
                                
                                //2023.7.31
                                s_SewWorkState = 1;
                            }
			}
		}
		else
		{
			if ((s_SewWorkState == 1) && (s_StopFlag == 1))
			{
				s_SewResetStep++;
			}
			s_InitStepState = 1; // 置1，s_SewResetStep++变成下一步，下次不用再赋初值了
		}
	} 
  
  
  
  /*
	//当前步序中的动作复位步序
	s_SewBigStep = cSewBigStep;
	u8 cStepNum = SewTeoFileContext.SewTeoStats.SewTeoItem[cSewBigStep].cItemStepNum;

	if (s_SewWorkState != 3)		//不是故障停车,正常运行
	{
		SewResetStepAction(s_SewResetStep, 1);  //执行动作复位的步序
	}
	if (s_SewWorkState == 1)	//空闲状态下继续进行
	{
		s_SewResetStep++;
	}

	if (s_SewResetStep > cStepNum) //如果当前的步序大于总步序就把步序和工作状态标志位置0
	{
		s_StepTecMode = NoTeching;
		s_SewRreFinshStep = s_SewBigStep; //2022.9.23
		//2022.9.23  s_SewResetState==1,可以执行缝头开始
		if ((s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
		{
			s_SewResetState = 1;  //缝头基本复位动作结束

		}
       if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
       {
         //缝头中穿线，缝头步段保留
         s_SewResetState = 1;  //缝头基本复位动作结束
         if((s_SewBigStep==39))
         {
           s_SewResetState=2;

         }
         s_SewResetStep=0; //2023.6.17
       }
       else   
       {  
		s_SewBigStep = 0;
		s_SewResetStep = 0;
		s_SewingStep = 0;
		s_SewWorkState = 1;
       }


	}
  */
}


//执行缝头复位01-15的动作复位第StepNum步
void SewResetStepAction(u8 StepNum, u8 cMode)
{
  //2023.9.8 
  
  	if (StepNum == 0)  
	{
      	s_SewWorkState = 1;  //2023.9.8   
		return ;
	}
    
	//将机器状态置于工作状态
	s_SewWorkState = 0;

	PRINTF("缝头模式：%d  缝头动作步序:%d-%d", s_StepTecMode, s_SewBigStep, StepNum);
	if (cMode == 0)
	{
		SewingReset(SewTeoFileContext.SewBasReset[StepNum - 1]);
	}
	else
	{
		SewingReset(SewTeoFileContext.SewReset[StepNum - 1]);
	}

	//如果不是机器急停和故障状态，机器空闲（完成）
	if ((s_SewWorkState != 3) && (s_SewWorkState != 2))
	{
		//将机器状态恢复空闲状态
		s_SewWorkState = 1;
		s_MotorFaultFlag = 0;  //电机无故障
	}
    //2024.2.17
    else
    {
  		s_StopFlag = 0; //故障切换到单步

    }  
}

//缝头基本复位动作 ---气阀动作、电机动作、信号动作
void  SewingReset(SEWRESET pSewReset)
{
	u8 i = 0;

    

//============================    
	//动作延时时间
	DelayMS( pSewReset.iActDelay);
	//气阀动作
//2024.6.24	TecValveAction(pSewReset.ValveSignalInfo);
    
    
 	//报警延时时间
//2024.6.24	DelayMS( pSewReset.iAlarmDelay);     //2023.9.2
	//检查信号动作
	TecSignalAction(pSewReset.ValveSignalInfo,pSewReset.iAlarmDelay/10);   //2023.9.2
     if(s_SigFaultFlag == 1 )   //信号错误直接退出
    {
        return;  //如果急停，直接退出，不检查信号 
    
     }
     
	//气阀动作   2024.6.24
	TecValveAction(pSewReset.ValveSignalInfo);
         
    WriteAllPowerSaveInfo();   
	//走6步电机动作
	for (i = 0; i < 6; i++)
	{
		TecMotorAction(pSewReset.MotorActInfo[i]);
		if ( s_StepStopState == 1)
		{
			s_StepStopState = 0;
			return;  //如果急停，直接退出，不检查信号
		}
	}
	s_SewMotorContinuFlag = 0; //2022.10.13
	// 恢复速度
	for (i = 0; i < 8; i++)
	{
		if (WorkInfo.cMotoSpeedChange[i] == 1)
		{
          
			if (SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed != 0)
			{
				MotorControl_SetParam(i, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed)); //设置电机默认速度
				MotorControl_WaitWhileActive(i);
                
                     //2025.3.15 重设归零速度
 				MotorControl_SetParam(i, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotZeroSpeed)); //设置电机默认速度
				MotorControl_WaitWhileActive(i);                    
			}
			WorkInfo.cMotoSpeedChange[i] = 0;
		}
	}

    
    
	//等待电机停转
	Delayms(500);
	//报警延时时间
//2023.9.2	DelayMS( pSewReset.iAlarmDelay);

	// 判断添加步序终止标志位
	if ( s_StepStopState == 1)
	{
		s_StepStopState = 0;
		return;  //如果急停，直接退出，不检查信号
	}

	//检查信号动作
//2023.9.2	TecSignalAction(pSewReset.ValveSignalInfo);
}


/*
00H 版本号  01
01H-0FH     文件名
10H-11H     动作地址    400H,下位机从这单元取地址，避免以后扩展
12H-1FH     预留    14字节
20H-85H     缝头参数    51个参数，每个占用2个，见参数表
86H-9FH     预留    26个字节
A0H-22FH    缝头统计表  每个缝头项目占用32字节
230H-文件尾 动作表  每个占用128个字节
*/

//解析缝头文件（整合）
void ReadToeFileContext(void)
{
	int i = 0;

	//初始化所有参数
	memset((void *)(&SewTeoFileContext), 0, sizeof(SEWTEOFILECONTEXT));

	ReadToeFileHead();//解析缝头文件头

	ReadToeParam();//解析缝头参数表

	ReadToeSta();//解析缝头统计表

	if (SewTeoFileContext.cVersion == 4)
	{
		GetSewTeoItemLen(SewTeoFileContext.SewTeoStats, SewTeoFileContext.iStepItemLenArr);//缝头获取每个项目的大小
	}

	ReadToeAction();//解析缝头动作表

	ReadToeBasReset();//解析缝头基本复位动作表

	ReadToeReset(5);//解析缝头复位动作表


	//缝头动作总步序
	s_SewStepTotal = 0;
	for (i = 0; i < 4; i++)
	{
		s_SewStepTotal += (u16)SewTeoFileContext.SewTeoStats.SewTeoItem[i].cItemStepNum;
	}

	// 循环数据2022.7.16
	GetRepeatRange();
}

//缝头文件头解析
void ReadToeFileHead(void)
{
	int i = 0;
	u8 bTempContext[32] = {0};

	DB_FlashReadUserData(SewToeFileHeadAddr, bTempContext, sizeof(bTempContext));

	//版本号
	SewTeoFileContext.cVersion = bTempContext[i];
	i++;

	//文件名
	memcpy(SewTeoFileContext.cFileName, &bTempContext[i], 15);
	i += 15;

	//动作地址 10H-11H
	SewTeoFileContext.iActAddr = bytes2IntegerA(bTempContext + 0x10);
	//动作长度 12H13H
	SewTeoFileContext.iActLength = bytes2IntegerA(bTempContext + 0x12);
	//动作名称地址	放最后（动作步次名称表） - 压缩版本有效 14H15H16H17H
	SewTeoFileContext.lngActNameAddr = bytes2UnIntegerA(bTempContext + 0x14);

	//预留  14字节    12H-1FH
	//PrintToeFileHead();

}

//打印缝头文件头参数
//void PrintToeFileHead(void)
//{
//  PRINTF("================缝头文件头参数================\n");
//  PRINTF("版本号:%d\n \
//          文件名:%s\n \
//          动作地址:%d\n",
//          SewTeoFileContext.cVersion,
//          SewTeoFileContext.cFileName,
//          SewTeoFileContext.iActAddr);
//}

//解析缝头参数表
void ReadToeParam(void)
{
	int i = 0, k = 0;
	u8 bTempContext[512] = {0};

	DB_FlashReadUserData(SewToeFileParamAddr, bTempContext, sizeof(bTempContext));

	SewTeoFileContext.SewTeoParam.iSewType = bytes2IntegerA(bTempContext + i); // 缝头类型
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewAddNdl = bytes2IntegerA(bTempContext + i); // 缝头附加针数
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd = bytes2IntegerA(bTempContext + i); // 缝头电机速度
	i += 2;
	SewTeoFileContext.SewTeoParam.iSuctionType = bytes2IntegerA(bTempContext + i); // 吸风类型
	i += 2;
	SewTeoFileContext.SewTeoParam.iParamFive = bytes2IntegerA(bTempContext + i); // 参数5  拨杆电机设置
	i += 2;
	SewTeoFileContext.SewTeoParam.iParamSix = bytes2IntegerA(bTempContext + i); // 参数6  接袜筒左右位置
	i += 2;
	SewTeoFileContext.SewTeoParam.iParamEight = bytes2IntegerA(bTempContext + i); // 参数8 接袜筒上下位置
	i += 2;
	SewTeoFileContext.SewTeoParam. iPrsPlateNum = bytes2IntegerA(bTempContext + i); //   下筒压板顶袜次数  2022.8.29
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewTeoPrsNum = bytes2IntegerA(bTempContext + i); // 缝头压袜次数
	i += 2;

	//缝头风门8组 -400∽400 最高位1代表负数
	for (k = 0 ; k < 8 ; k++ )
	{
		SewTeoFileContext.SewTeoParam.iSewDprStep[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("缝头风门%d组:%d\n",k,SewTeoFileContext.SewTeoParam.iSewDprStep[k]);
	}

	SewTeoFileContext.SewTeoParam.iSlvWaitTime = bytes2IntegerA(bTempContext + i); // 接袜筒等待时间  
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvTiltPos = bytes2IntegerA(bTempContext + i); // 接袜筒倾斜位置    袜筒摆动参数1
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvIOPos = bytes2IntegerA(bTempContext + i); //接袜筒进出位置      进出位置  袜筒上下参数1
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvTiltMode = bytes2IntegerA(bTempContext + i); //  接袜筒倾斜模式	0：普通 1：高级
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvSwingMode = bytes2IntegerA(bTempContext + i); //接袜筒摆动模式	0：普通 1：高级
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvSwingNum = bytes2IntegerA(bTempContext + i); //接袜筒摆动次数	0∽8   f
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewFrontNdl = bytes2IntegerA(bTempContext + i); //缝头前空缝针数
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewAfterNdl = bytes2IntegerA(bTempContext + i); //缝头后空缝针数
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewTurnNum = bytes2IntegerA(bTempContext + i); //缝头翻袜次数   f
	i += 2;
	SewTeoFileContext.SewTeoParam.iSwingMovePos = bytes2IntegerA(bTempContext + i); //摆臂移袜位置
	i += 2;


	for (k = 0 ; k < 8 ; k++ ) //抓手翻袜位置8组
	{
		SewTeoFileContext.SewTeoParam.iTongsTurnPos[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("抓手翻袜位置%d组:%d\n",k,SewTeoFileContext.SewTeoParam.iTongsTurnPos[k]);
	}
	for (k = 0 ; k < 8 ; k++ ) //接袜筒摆动位置8组
	{
		SewTeoFileContext.SewTeoParam.iSlvSwingPos[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("接袜筒摆动位置%d组:%d\n",k,SewTeoFileContext.SewTeoParam.iSlvSwingPos[k]);
	}
	for (k = 0 ; k < 8 ; k++ ) //接袜筒伸出位置8组
	{
		SewTeoFileContext.SewTeoParam.iSlvStickPos[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("接袜筒伸出位置%d组:%d\n",k,SewTeoFileContext.SewTeoParam.iSlvStickPos[k]);
	}
	SewTeoFileContext.SewTeoParam.iSewCutNum = bytes2IntegerA(bTempContext + i);   //缝头剪线次数	0~99
	i += 2;     //缝头剪线次数  21.1.9
	SewTeoFileContext.SewTeoParam.iSewRollNum = bytes2IntegerA(bTempContext + i);    //  缝头撸袜次数	0~99   f
	i += 2;       //缝头撸袜次数
	SewTeoFileContext.SewTeoParam.iSewingAdjMode = bytes2IntegerA(bTempContext + i); // 缝齿盘校准模式	0：关   1：开
	i += 2;     //01.缝齿盘校准模式
	SewTeoFileContext.SewTeoParam.iSewDecSpeed = bytes2IntegerA(bTempContext + i); //缝头停车减速提前	-400~+400
	i += 2;       //02.缝头停车减速提前
	SewTeoFileContext.SewTeoParam.iSewMotGearsNum = bytes2IntegerA(bTempContext + i); //
	i += 2;    //03.缝头电机齿轮数
	SewTeoFileContext.SewTeoParam.iSlvGearsNum = bytes2IntegerA(bTempContext + i);
	i += 2;     //04.缝头针筒齿轮数
	SewTeoFileContext.SewTeoParam.iSewNdlWid = bytes2IntegerA(bTempContext + i);  //缝头完毕每针宽度	0~99 除10获得实际值
	i += 2;     //05.缝头完毕每针宽度--除10获得实际值
	SewTeoFileContext.SewTeoParam.iSewFirst0Pos = bytes2IntegerA(bTempContext + i); //缝头第1针0位置	0~999

	iSewFirst0Pos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos; //2022.11.25

	i += 2;        //06.缝头第1针0位置
	//07.摆臂上下接袜1位置
	//08.摆臂上下接袜2位置
	//09.摆臂上下接袜3位置
	//10.摆臂上下接袜4位置
	//11.摆臂上下移出5位置
	//12.摆臂左右等待6位置
	//13.抓手上下等待7位置
	//14.抓手上下翻袜8位置
	//15.抓手上下复位9位置

	for (k = 0; k < 9; k++)
	{
		SewTeoFileContext.SewTeoParam.iSwingGetPos[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("摆臂上下接袜%d位置:%d\n",k,SewTeoFileContext.SewTeoParam.iSwingGetPos[k]);
	}
	//memcpy(&SewTeoFileContext.SewTeoParam.iSwingGetPos[0], iTempSave, 9 * 2);

	SewTeoFileContext.SewTeoParam.iSewStopAdj = bytes2IntegerA(bTempContext + i);
	i += 2;   //16.缝头停车补偿设置--除10获得实际值
	SewTeoFileContext.SewTeoParam.iSewStopErr = bytes2IntegerA(bTempContext + i);
	i += 2;   //17.缝头停车误差容限--除10获得实际值
	SewTeoFileContext.SewTeoParam.iSwingLRPos10 = bytes2IntegerA(bTempContext + i);
	i += 2;     //18.摆臂左右套袜10位置
	SewTeoFileContext.SewTeoParam.iNdlAdj = bytes2IntegerA(bTempContext + i);
	i += 2;      //19.针筒销子误差容限--除10获得实际值
	SewTeoFileContext.SewTeoParam.iSewActFast = bytes2IntegerA(bTempContext + i);
	i += 2;       //20.缝头动作快速模式
	SewTeoFileContext.SewTeoParam.iSewFirstNdl = bytes2IntegerA(bTempContext + i);
	i += 2;     //缝头第一针
	SewTeoFileContext.SewTeoParam.iSewLastNdl = bytes2IntegerA(bTempContext + i);
	i += 2;    //缝头最后一针
	SewTeoFileContext.SewTeoParam.iSwingUDDis = bytes2IntegerA(bTempContext + i);
	i += 2;     //摆臂上下量程
	SewTeoFileContext.SewTeoParam.iSlvUDDis = bytes2IntegerA(bTempContext + i);
	i += 2;       //袜筒升降量程
	SewTeoFileContext.SewTeoParam.iCapMotDis180 = bytes2IntegerA(bTempContext + i);
	i += 2;       //翻盖电机量程水平
	SewTeoFileContext.SewTeoParam.iCapMotDis0 = bytes2IntegerA(bTempContext + i);
	i += 2;       //翻盖电机量程闭合
	for (k = 0 ; k < 9 ; k++ ) //电机量程9个  包括缝头风门
	{
		SewTeoFileContext.SewTeoParam.iMotorRange[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
	}
	for (k = 0 ; k < 9 ; k++ ) //电机运行速度和归零速度各9个  先读一个电机运行速度和归零速度   依次读 2022.04.20
	{
		SewTeoFileContext.SewTeoParam.SewMotSpeed[k].iMotRunSpeed = bytes2IntegerA(bTempContext + i);
		i += 2;
		SewTeoFileContext.SewTeoParam.SewMotSpeed[k].iMotZeroSpeed = bytes2IntegerA(bTempContext + i);
		i += 2;
	}
	SewTeoFileContext.SewTeoParam.iSewNRange = bytes2IntegerA(bTempContext + i);
	i += 2;       //缝头缝n针范围
	SewTeoFileContext.SewTeoParam.iSewNNum = bytes2IntegerA(bTempContext + i);
	i += 2;       //缝头缝n针次数
	//22.8.20
	SewTeoFileContext.SewTeoParam.iPosiHeelStopPos = bytes2Short(bTempContext + i);//正袜跟固定销停机位置
	i += 2;
	SewTeoFileContext.SewTeoParam.iNegHeelStopPos = bytes2Short(bTempContext + i);//反袜跟固定销停机位置
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewDropSckBlowTime = bytes2Short(bTempContext + i);//缝头落袜吹气时间
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewCatchSckDoorPos = bytes2Short(bTempContext + i);//缝头落袜吹气时间
	i += 2;
	SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd1 = bytes2Short(bTempContext + i);//撸袜抓臂马达速度1
	i += 2;
	SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd2 = bytes2Short(bTempContext + i);//撸袜抓臂马达速度2
	i += 2;
	SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd3 = bytes2Short(bTempContext + i);//撸袜抓臂马达速度3
	i += 2;
	SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd4 = bytes2Short(bTempContext + i);//撸袜抓臂马达速度4
	i += 2;
	SewTeoFileContext.SewTeoParam.iDropSockTime = bytes2Short(bTempContext + i);//移袜检测时间
	i += 2; //2022.11.25
	//22.10.26
	SewTeoFileContext.SewTeoParam.iSewFirstMode = bytes2Short(bTempContext + i);
	i += 2;       //盲缝第一次缝头模式
	SewTeoFileContext.SewTeoParam.iStichFirstNum = bytes2Short(bTempContext + i);
	i += 2;       //盲缝第一次每针次数
	SewTeoFileContext.SewTeoParam.iSewSecondMode = bytes2Short(bTempContext + i);
	i += 2;       //盲缝第二次缝头模式
	SewTeoFileContext.SewTeoParam.iStichSecondNum = bytes2Short(bTempContext + i);
	i += 2;       //盲缝第二次每针次数

	//缝头电机锁定电流，运行电流
	//袜筒左右锁定电流，运行电流
	//袜筒升降锁定电流，运行电流
	//抓手上下锁定电流，运行电流
	//摆臂左右锁定电流，运行电流
	//摆臂上下锁定电流，运行电流
	//翻盖电机锁定电流，运行电流
	//缝齿电机锁定电流，运行电流
	//缝头风门锁定电流，运行电流
	for (k = 0; k < 9; k++)
	{
		SewTeoFileContext.SewTeoParam.SewMotLockCur[k].iLockCur = bytes2Short(bTempContext + i);
		i += 2;
	}
	for (k = 0; k < 9; k++)
	{
		SewTeoFileContext.SewTeoParam.SewMotOpeCur[k].iOpeCur = bytes2Short(bTempContext + i);
		i += 2;
	}


}

//打印缝头参数表
//void PrintToeParam(void)
//{
//  PRINTF("================缝头参数表================\n");
//  PRINTF(" \
//                        缝头类型:%d\r\n \
//                        缝头附加针数:%d\r\n \
//                        缝头电机速度:%d\r\n \
//                        吸风类型:%d\r\n \
//                        参数5:%d\r\n \
//                        参数6:%d\r\n \
//                        下筒压板顶袜次数:%d\r\n \
//                        参数8:%d\r\n \
//                        缝头压袜次数:%d\r\n \
//                        接袜筒等待时间:%d\r\n \
//                        接袜筒倾斜位置:%d\r\n \
//                        接袜筒进出位置:%d\r\n \
//                        接袜筒倾斜模式:%d\r\n \
//                        接袜筒摆动模式:%d\r\n \
//                        接袜筒摆动次数:%d\r\n \
//                        缝头前空缝针数:%d\r\n \
//                        缝头后空缝针数:%d\r\n \
//                        缝头翻袜次数:%d\r\n \
//                        摆臂移袜位置:%d\r\n \
//                        缝头剪线次数:%d\r\n \
//                        缝头撸袜次数:%d\r\n \
//                        缝齿盘校准模式:%d\r\n \
//                        缝头停车减速提前:%d\r\n \
//                        缝头电机齿轮数:%d\r\n \
//                        缝头针筒齿轮数:%d\r\n \
//                        缝头完毕每针宽度:%d\r\n \
//                        缝头第1针0位置:%d\r\n \
//                        缝头停车补偿设置:%d\r\n \
//                        缝头停车误差容限:%d\r\n \
//                        摆臂左右套袜10位置:%d\r\n \
//                        针筒销子误差容限:%d\r\n \
//                        缝头动作快速模式:%d\r\n \
//                        缝头第一针:%d\r\n \
//                        缝头最后一针:%d\r\n \
//                        摆臂上下量程:%d\r\n \
//                        袜筒升降量程:%d\r\n \
//                        翻盖电机量程水平:%d\r\n \
//                        翻盖电机量程闭合:%d\r\n",
//          SewTeoFileContext.SewTeoParam.iSewType,
//          SewTeoFileContext.SewTeoParam.iSewAddNdl,
//          SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd,
//          SewTeoFileContext.SewTeoParam.iSuctionType,
//          SewTeoFileContext.SewTeoParam.iParamFive,
//          SewTeoFileContext.SewTeoParam.iParamSix,
//          SewTeoFileContext.SewTeoParam.iPrsPlateNum,
//                        SewTeoFileContext.SewTeoParam.iParamEight,
//                        SewTeoFileContext.SewTeoParam.iSewTeoPrsNum,
//                        SewTeoFileContext.SewTeoParam.iSlvWaitTime,
//                        SewTeoFileContext.SewTeoParam.iSlvTiltPos,
//                        SewTeoFileContext.SewTeoParam.iSlvIOPos,
//                        SewTeoFileContext.SewTeoParam.iSlvTiltMode,
//                        SewTeoFileContext.SewTeoParam.iSlvSwingMode,
//                        SewTeoFileContext.SewTeoParam.iSlvSwingNum,
//                        SewTeoFileContext.SewTeoParam.iSewFrontNdl,
//                        SewTeoFileContext.SewTeoParam.iSewAfterNdl,
//                        SewTeoFileContext.SewTeoParam.iSewTurnNum,
//                        SewTeoFileContext.SewTeoParam.iSwingMovePos,
//                        SewTeoFileContext.SewTeoParam.iSewCutNum,
//                        SewTeoFileContext.SewTeoParam.iSewRollNum,
//                        SewTeoFileContext.SewTeoParam.iSewingAdjMode,
//                        SewTeoFileContext.SewTeoParam.iSewDecSpeed,
//                        SewTeoFileContext.SewTeoParam.iSewMotGearsNum,
//                        SewTeoFileContext.SewTeoParam.iSlvGearsNum,
//                        SewTeoFileContext.SewTeoParam.iSewNdlWid,
//                        SewTeoFileContext.SewTeoParam.iSewFirst0Pos,
//                        SewTeoFileContext.SewTeoParam.iSewStopAdj,
//                        SewTeoFileContext.SewTeoParam.iSewStopErr,
//                        SewTeoFileContext.SewTeoParam.iSwingLRPos10,
//                        SewTeoFileContext.SewTeoParam.iNdlAdj,
//                        SewTeoFileContext.SewTeoParam.iSewActFast,
//                        SewTeoFileContext.SewTeoParam.iSewFirstNdl,
//                        SewTeoFileContext.SewTeoParam.iSewLastNdl,
//                        SewTeoFileContext.SewTeoParam.iSwingUDDis,
//                        SewTeoFileContext.SewTeoParam.iSlvUDDis,
//                        SewTeoFileContext.SewTeoParam.iCapMotDis180,
//                        SewTeoFileContext.SewTeoParam.iCapMotDis0);
//
//}

//解析缝头统计表
void ReadToeSta(void)
{
	int i = 0, k;
	u8 bTempContext[1282] = {0}; //32*40+2

	DB_FlashReadUserData(SewToeFileStaAddr, bTempContext,   sizeof(bTempContext)); //读出文件内容放入bTempContext

	SewTeoFileContext.SewTeoStats.cStepTotal = bytes2Short(&bTempContext[i]);   //总步次
	i = i + 2;
	for (k = 0 ; k < 40 ; k++ )  //缝头项目 24项
	{
		SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemID =  bTempContext[i++]; //项目编号
		SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemStepNum = bTempContext[i++]; //项目步次数
		if (SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemStepNum > 100)  //临时使用
		{
			SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemStepNum = 100;
		}
		//memcpy( SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemName, &bTempContext[i], 30);  //项目名称
		i += 30;
	}
	// 3A2H~ 3FFH 预留
}

//获取循环步序
void GetRepeatRange(void)
{
	/*动作指令	0-18：0空,1缝头, 7缝前翻袜开始,8缝前翻袜结束，9接袜开始，10接袜结束，11移袜开始，
	12移袜结束，13压袜开始，14压袜结束,15下筒压板开始，16下筒压板结束，25 盲缝开始 26 盲缝结束 */
    //27-剪刀开始 28-剪刀结束  29-纵移开始 30-纵移结束  31-缝后翻袜开始,32缝后翻袜结束  33-缝后压环开始 34-缝后压环结束
	int i = 0, cActCmd;
	memset(s_RepeatRan, 0, sizeof(s_RepeatRan));
	for (i = 1; i <= s_SewStepTotal; i++)
	{
		if (SewTeoFileContext.SewTeoAct[i - 1].cStockAssor == 2)
		{
			if (SewTeoFileContext.SewTeoAct[i - 1].cStockNum == 1)
			{
				s_SewContiNun = i;
			}
		}
		cActCmd = SewTeoFileContext.SewTeoAct[i - 1].cActCmd;
		switch (cActCmd)
		{
			case 7://7翻袜开始
				s_RepeatRan[0][0] = i;//SewTeoFileContext.SewTeoAct[i - 1].cStepNO;
				s_RepeatRan[0][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 8://8翻袜结束
				s_RepeatRan[0][1] = i;
				break;
			case 9://9接袜开始
				s_RepeatRan[1][0] = i;
				s_RepeatRan[1][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 10://10接袜结束
				s_RepeatRan[1][1] = i;
				break;
			case 11://11移袜开始
				//s_RepeatRan[2][0] = i;
				//s_RepeatRan[2][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 12://12移袜结束
				//s_RepeatRan[2][1] = i;
				break;
			case 13://13压袜开始
                if(s_RepeatRan[3][1]!=0)
                {
                    s_RepeatRan[2][0] = i;
                    s_RepeatRan[2][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;               
                }
                else
                {  
                    s_RepeatRan[3][0] = i;
                    s_RepeatRan[3][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
                
                }
                
				break;
			case 14://14压袜结束
                if(s_RepeatRan[3][1]!=0) //2023.12.22
                {
                  s_RepeatRan[2][1] = i;
                }
                else
                {  
                    s_RepeatRan[3][1] = i;
                }
				break;
			case 15://15下筒压板开始
				s_RepeatRan[4][0] = i;
				s_RepeatRan[4][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 16://16下筒压板结束
				s_RepeatRan[4][1] = i;
				break;
			case 25://25盲缝开始
				s_RepeatRan[5][0] = i;
				s_RepeatRan[5][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;   // 盲缝就2次
				break;
			case 26://26盲缝结束
				s_RepeatRan[5][1] = i;
				break;
  			case 27://27剪线开始
				s_RepeatRan[6][0] = i;
				s_RepeatRan[6][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;   // 盲缝就2次
				break;
			case 28://28剪线结束
				s_RepeatRan[6][1] = i;
				break;              
			case 31://7 缝后翻袜开始
				s_RepeatRan[7][0] = i;//SewTeoFileContext.SewTeoAct[i - 1].cStepNO;
				s_RepeatRan[7][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 32://8 缝后翻袜结束
				s_RepeatRan[7][1] = i;
                break;
			case 33://13压袜开始

                    s_RepeatRan[8][0] = i;
                    s_RepeatRan[8][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;    			
                    break;                
			case 34://13压袜结束

                    s_RepeatRan[8][1] = i;
			
                    break; 
                
			default:
				break;
		}
	}
	s_RepeatRan[0][2] = SewTeoFileContext.SewTeoParam.iSewRollNum;//2022.9.1 iSewTurnNum;  撸袜次数  //缝头文件读取的循环参数（缝头翻袜次数）  需要循环几次
	s_RepeatRan[1][2] = SewTeoFileContext.SewTeoParam.iSlvSwingNum;   //缝头文件读取的循环参数（接袜筒摆动次数）  需要循环几次  
	s_RepeatRan[2][2] = SewTeoFileContext.SewTeoParam.iSewTeoPrsNum;   //缝头文件读取的循环参数（缝头压袜次数）  需要循环几次 压环次数2  2023.12.22
	s_RepeatRan[3][2] = SewTeoFileContext.SewTeoParam.iSewTeoPrsNum;   //缝头文件读取的循环参数（缝头压袜次数）  需要循环几次 压环次数1
	s_RepeatRan[4][2] = SewTeoFileContext.SewTeoParam.iPrsPlateNum;   //缝头文件读取的循环参数（下筒压板顶袜次数）  需要循环几次
    s_RepeatRan[7][2] = SewTeoFileContext.SewTeoParam.iSewTurnNum;   //缝后翻袜次数
    s_RepeatRan[8][2] = SewTeoFileContext.SewTeoParam.iSlvUDDis;   //缝后压环次数  2025.8.19
    


	if (SewTeoFileContext.SewTeoParam.iSewType == 2) //如果是盲缝就2次
	{
		s_RepeatRan[5][2] = 2; //2022.11.24
	}
	else
	{
		s_RepeatRan[5][2] = 1; //2022.11.24
	}
     s_RepeatRan[6][2] = SewTeoFileContext.SewTeoParam.iSewCutNum;   //2023.3.21 剪线次数
    
}


//缝头获取每个项目的大小
int GetSewTeoItemLen(SEWTEOSTATS SewTeoStats, u16 iItemLenArr[])
{
	int k = 0, j = 0;
	u8 cItemStepNum = 0;
	u16 iItemStepLen = 0;	//项目数据长度
	int iMotorActCount = 0;
	int iAirSigCount = 0;
	long lngAddstart = 0;

	unsigned char bTempContext[100 * 80] = {0};
	int iContextLen = sizeof(bTempContext);

	//缝头项目 40项
	for (k = 0; k < 40; k++)
	{
		DB_FlashReadUserData(SewToeFileActAddr + lngAddstart, bTempContext,  iContextLen);

		iItemStepLen = 0;
		cItemStepNum = SewTeoStats.SewTeoItem[k].cItemStepNum; //项目步次数
		for (j = 0; j < cItemStepNum; j++)
		{
			//0E	电机动作个数
			iMotorActCount = bTempContext[iItemStepLen + 0x0e];
			if (iMotorActCount > 6)
			{
				return 1;
			}
			//0F	气阀 / 信号个数
			iAirSigCount = bTempContext[iItemStepLen + 0x0f];
			if (iAirSigCount > 12)
			{
				return 2;
			}
			//长度
			iItemStepLen += 16 + iMotorActCount * 4 + iAirSigCount * 3 + 2;
		}
		iItemLenArr[k] = iItemStepLen;
		lngAddstart += iItemStepLen;
	}
	return 0;
}

//解析缝头动作表 每个步序占128个字节 --共25K数据，每次解析2K(16组数据)，分13次
void ReadToeAction(void)
{
	u16 i, j, m, n;
	u8 a = 0;
	u8 p = 0;
	u32  SewToeReadAddr = 0;

	u8 iMotorActCount;	//电机动作个数	每个动作4个字节，最大6个，动态存储
	u8 iAirSigCount;		//气阀 信号个数	每个气阀 / 信号3个字节，最大12个，动态存储

	u8 bTempContext[128] = {0};

	SewToeReadAddr = SewToeFileActAddr;

	PRINTF("================缝头动作表================\n");
	for (m = 0; m < 4; m++) //因为有缝头准备，缝头移袜，缝头，缝头结束 4部分，所以4个循环
	{
		a = SewTeoFileContext.SewTeoStats.SewTeoItem[m].cItemStepNum;  //整页部分存入a，共a页

		for (j = 0; j < a; j++)
		{
			DB_FlashReadUserData(SewToeReadAddr, bTempContext,  sizeof(bTempContext));
			i = 0;
			SewTeoFileContext.SewTeoAct[p].cProjectID = bTempContext[i++];  //项目号
			SewTeoFileContext.SewTeoAct[p].cStepNO = bTempContext[i++];  //步次号1~200

			if (SewTeoFileContext.cVersion == 4)
			{
				i += 2;		//02 - 03H	预留
			}
			else
			{
				//memcpy(SewTeoFileContext.SewTeoAct[p].cStepName, &bTempContext[i], 32);   //步次名称
				i += 32; //数组成员号延后32
			}


			SewTeoFileContext.SewTeoAct[p].iAlarmDelay = bytes2IntegerA(bTempContext + i);//报警延时
			i += 2;
			SewTeoFileContext.SewTeoAct[p].iActDelay = bytes2IntegerA(bTempContext + i); //动作延时
			i += 2;
			SewTeoFileContext.SewTeoAct[p].cActCmd = bTempContext[i++];//动作指令
			SewTeoFileContext.SewTeoAct[p].cResetCmd = bTempContext[i++]; //复位指令
			SewTeoFileContext.SewTeoAct[p].cIsRepeat = bTempContext[i++]; //循环指令
			SewTeoFileContext.SewTeoAct[p].cStockAssor = bTempContext[i++]; //袜机配合
			SewTeoFileContext.SewTeoAct[p].cStockNum = bTempContext[i++]; //袜机配合号


			if (SewTeoFileContext.cVersion == 4)
			{
				//0DH 	预留
				i++;
				//0E	电机动作个数	每个动作4个字节，最大6个，动态存储
				iMotorActCount = SewTeoFileContext.SewTeoAct[p].iMotorActCount = bTempContext[i++];
				//0F	气阀 / 信号个数		每个气阀 / 信号3个字节，最大12个，动态存储
				iAirSigCount = SewTeoFileContext.SewTeoAct[p].iAirSigCount = bTempContext[i++];

				//电机动作信息 6组
				for (n = 0; n < iMotorActCount; n++)
				{
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //电机动作
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //电机模式
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//电机值
					i += 2 ;
				}
				//气阀/信号动作信息 12组
				for (n = 0; n < iAirSigCount; n++)
				{
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //类型
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //状态
				}
				//校验码
				i += 2 ;

				p++;
				if (p >= 200) return;
				SewToeReadAddr += i ;
			}
			else
			{
				i += 5; //预留字节

				iMotorActCount = 6;
				iAirSigCount = 12;

				//电机动作信息 6组
				for (n = 0; n < iMotorActCount; n++)
				{
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //电机动作
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //电机模式
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//电机值
					i += 2 ;
				}
				i += 8 ;//预留8字节
				//气阀/信号动作信息 12组
				for (n = 0; n < iAirSigCount; n++)
				{
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //类型
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //状态
				}
				i += 10;//预留10字节
				i += 2; //校验码

				p++;
				if (p >= 200) return;
				SewToeReadAddr += 128 ;
			}
		}
	}

}

//解析缝头基本复位 每个步序占128个字节
void ReadToeBasReset(void)
{
	u16 i, j, n;
	u8 a = 0;
	u8 p = 0;

	u32  SewToeReadAddr = 0;
	u8 iMotorActCount;	//电机动作个数
	u8 iAirSigCount;		//气阀 信号个数

	u8 bTempContext[128] = {0};

	PRINTF("================缝头基本复位动作表================\n");
	//缝头动作总步序
	int iSewStepTotal = 0;


	if (SewTeoFileContext.cVersion == 4)
	{
		for (i = 0; i < 4; i++)
		{
			iSewStepTotal += SewTeoFileContext.iStepItemLenArr[i];
		}
		SewToeReadAddr = SewToeFileActAddr + iSewStepTotal ;//缝头基本复位起始地址
	}
	else
	{
		for (i = 0; i < 4; i++)
		{
			iSewStepTotal += (u16)SewTeoFileContext.SewTeoStats.SewTeoItem[i].cItemStepNum;
		}
		SewToeReadAddr = SewToeFileActAddr + (iSewStepTotal * 128);//缝头基本复位起始地址
	}

	a = SewTeoFileContext.SewTeoStats.SewTeoItem[4].cItemStepNum;  //整页部分存入a，共a页

	for (j = 0; j < a; j++)
	{
		DB_FlashReadUserData(SewToeReadAddr, bTempContext,  sizeof(bTempContext));

		i = 0;
		SewTeoFileContext.SewBasReset[p].cResetID = bTempContext[i++];  //项目号
		SewTeoFileContext.SewBasReset[p].cResetStepNO = bTempContext[i++];  //步次号1-16


		if (SewTeoFileContext.cVersion == 4)
		{
			i += 2;		//02 - 03H	预留
		}
		else
		{
			//memcpy(SewTeoFileContext.SewBasReset[p].cStepName, &bTempContext[i], 32);   //步次名称
			i += 32; //预留32
		}
		SewTeoFileContext.SewBasReset[p].iAlarmDelay = bytes2IntegerA(bTempContext + i); //报警延时
		i += 2; //数组成员号延后2
		SewTeoFileContext.SewBasReset[p].iActDelay = bytes2IntegerA(bTempContext + i); //动作延时
		i += 2; //数组成员号延后2
		SewTeoFileContext.SewBasReset[p].cActCmd = bTempContext[i++];//动作指令
		SewTeoFileContext.SewBasReset[p].cResetCmd = bTempContext[i++]; //复位指令
		SewTeoFileContext.SewBasReset[p].cIsRepeat = bTempContext[i++]; //循环指令
		SewTeoFileContext.SewBasReset[p].cStockAssor = bTempContext[i++]; //袜机配合
		SewTeoFileContext.SewBasReset[p].cStockNum = bTempContext[i++]; //袜机配合号


		if (SewTeoFileContext.cVersion == 4)
		{
			//0DH 	预留
			i++;
			//0E	电机动作个数	每个动作4个字节，最大6个，动态存储
			iMotorActCount = SewTeoFileContext.SewBasReset[p].iMotorActCount = bTempContext[i++];
			//0F	气阀 / 信号个数		每个气阀 / 信号3个字节，最大12个，动态存储
			iAirSigCount = SewTeoFileContext.SewBasReset[p].iAirSigCount = bTempContext[i++];

			//电机动作信息 6组
			for (n = 0; n < iMotorActCount; n++)
			{
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //电机动作
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //电机模式
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//电机值
				i += 2 ;
			}
			//气阀/信号动作信息 12组
			for (n = 0; n < iAirSigCount; n++)
			{
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //类型
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //状态
			}
			//校验码
			i += 2 ;

			p++;
			if (p >= 16) return;
			SewToeReadAddr += i ;
		}
		else
		{
			i += 5; //预留字节

			iMotorActCount = 6;
			iAirSigCount = 12;

			//电机动作信息 6组
			for (n = 0; n < iMotorActCount; n++)
			{
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //电机动作
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //电机模式
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//电机值
				i += 2 ;
			}
			i += 8 ;//预留8字节
			//气阀/信号动作信息 12组
			for (n = 0; n < iAirSigCount; n++)
			{
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //类型
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //状态
			}
			i += 10;//预留10字节
			i += 2; //校验码

			p++;
			if (p >= 16) return;
			SewToeReadAddr += 128 ;
		}
	}
}


//解析缝头复位动作表 每个步序占128个字节
void ReadToeReset(u8 cStep)
{
	u16 i, j, n;
	u8 a = 0;
	u8 p = 0;
	u16 iSewStepTotal = 0;
	u32  SewToeReadAddr = 0;
	u8 iMotorActCount;	//电机动作个数
	u8 iAirSigCount;		//气阀 信号个数

	u8 bTempContext[128] = {0};

	PRINTF("================缝头复位动作表================\n");

	if (SewTeoFileContext.cVersion == 4)
	{
		for (i = 0; i < cStep; i++)
		{
			iSewStepTotal += SewTeoFileContext.iStepItemLenArr[i];
		}
		SewToeReadAddr = SewToeFileActAddr + iSewStepTotal ;//缝头基本复位起始地址
	}
	else
	{
		for (i = 0; i < cStep; i++)
		{
			iSewStepTotal += (u16)SewTeoFileContext.SewTeoStats.SewTeoItem[i].cItemStepNum;
		}
		SewToeReadAddr = SewToeFileActAddr + (iSewStepTotal * 128);//缝头复位起始地址
	}


	PRINTF("================缝头复位动作表================\n");

	a = SewTeoFileContext.SewTeoStats.SewTeoItem[cStep].cItemStepNum;  //整页部分存入a，共a页
	p = 0;


	for (j = 0; j < a; j++)
	{
		memset(&SewTeoFileContext.SewReset[p], 0x00, sizeof(SEWRESET)); //2022.7.30

		DB_FlashReadUserData(SewToeReadAddr, bTempContext,  sizeof(bTempContext));
		i = 0;
		SewTeoFileContext.SewReset[p].cResetID = bTempContext[i++];  //项目号
		SewTeoFileContext.SewReset[p].cResetStepNO = bTempContext[i++];  //步次号1~48

		if (SewTeoFileContext.cVersion == 4)
		{
			i += 2;		//02 - 03H	预留
		}
		else
		{
			//memcpy(SewTeoFileContext.SewReset[p].cStepName, &bTempContext[i], 32);   //步次名称
			i += 32; //预留32
		}

		SewTeoFileContext.SewReset[p].iAlarmDelay = bytes2IntegerA(bTempContext + i); //报警延时
		i += 2; //数组成员号延后2
		SewTeoFileContext.SewReset[p].iActDelay = bytes2IntegerA(bTempContext + i); //动作延时
		i += 2; //数组成员号延后2
		SewTeoFileContext.SewReset[p].cActCmd = bTempContext[i++];//动作指令
		SewTeoFileContext.SewReset[p].cResetCmd = bTempContext[i++]; //复位指令
		SewTeoFileContext.SewReset[p].cIsRepeat = bTempContext[i++]; //循环指令
		SewTeoFileContext.SewReset[p].cStockAssor = bTempContext[i++]; //袜机配合
		SewTeoFileContext.SewReset[p].cStockNum = bTempContext[i++]; //袜机配合号

		if (SewTeoFileContext.cVersion == 4)
		{
			//0DH 	预留
			i++;
			//0E	电机动作个数	每个动作4个字节，最大6个，动态存储
			iMotorActCount = SewTeoFileContext.SewReset[p].iMotorActCount = bTempContext[i++];
			//0F	气阀 / 信号个数		每个气阀 / 信号3个字节，最大12个，动态存储
			iAirSigCount = SewTeoFileContext.SewReset[p].iAirSigCount = bTempContext[i++];

			//电机动作信息 6组
			for (n = 0; n < iMotorActCount; n++)
			{
				SewTeoFileContext.SewReset[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //电机动作
				SewTeoFileContext.SewReset[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //电机模式
				SewTeoFileContext.SewReset[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//电机值
				i += 2 ;
			}
			//气阀/信号动作信息 12组
			for (n = 0; n < iAirSigCount; n++)
			{
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //类型
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //状态
			}
			//校验码
			i += 2 ;

			p++;
			if (p >= 48) return;
			SewToeReadAddr += i ;
		}
		else
		{
			i += 5; //预留字节

			iMotorActCount = 6;
			iAirSigCount = 12;

			//电机动作信息 6组
			for (n = 0; n < iMotorActCount; n++)
			{
				SewTeoFileContext.SewReset[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //电机动作
				SewTeoFileContext.SewReset[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //电机模式
				SewTeoFileContext.SewReset[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//电机值
				i += 2 ;
			}
			i += 8 ;//预留8字节
			//气阀/信号动作信息 12组
			for (n = 0; n < iAirSigCount; n++)
			{
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //类型
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //状态
			}
			i += 10;//预留10字节
			i += 2; //校验码

			p++;
			if (p >= 48) return;
			SewToeReadAddr += 128 ;
		}


	}

}


//中断电机时执行的操作
void ExitMotorAction(SEWTEOACT *pSewAction)
{
	u8 i, MotorIds;

	for (i = 0; i < 6; i++)
	{
		if ( pSewAction->MotorActInfo[i].cMotorID != 0) //有电机动作
		{
			MotorIds = pSewAction->MotorActInfo[i].cMotorID - 6;
		}
	}
}

//判断电机是否归零函数
u8 MotorZeroReply(void)
{
	SIGNALDATAREG Tempsignal;
	Get_ExitSignal(Tempsignal.clongdata);
	if (((Tempsignal.longdata & SIGNAL19) == SIGNAL19) && ((Tempsignal.longdata & SIGNAL27) == SIGNAL27) && ((Tempsignal.longdata & SIGNAL18) == SIGNAL18) && ((Tempsignal.longdata & SIGNAL17) == SIGNAL17) && ((Tempsignal.longdata & SIGNAL14) == SIGNAL14) && ((Tempsignal.longdata & SIGNAL21) == SIGNAL21))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


static u8 errexit;
//缝头错误处理
void EncoderErrorHandle(u16 Error)
{

	//Error的1-4位ID
	//       5-12位当前步次
	//       13-16位错误类型 --1：信号 2：气阀 3：编码器 4:其他

	u16 ErrorType; //定义错误类型
	u32 ErrorData;     //错误数据
	u16 Enc_Err_Num;   //编码器错误编号
	u8  Enc_Err_MtoerID;     //编码器错误的电机ID

	errexit = 1;

	ErrorType  = (Error & 0xF000);   //取出错误类型
	ErrorData  = (Error & 0x0FFF);  //取出错误数据

	Enc_Err_MtoerID = (u8)(ErrorData & 0x000F);    //编码器错误类型的电机ID
	Enc_Err_Num = (u16)((ErrorData & 0x0FF0) >> 4);   //编码器错误类型的错误步次

	if ( ErrorType == VALVE_ERRORFLAG) //气阀错误
	{
	}
	if ( ErrorType == MOTOR_ERRORFLAG) //编码器错误
	{
		if ( Enc_Err_MtoerID == TubeUDMotor) //袜筒升降电机
		{
			if (Enc_Err_Num == 30) //第30步的时候袜筒升降出错
			{
				while (1)
				{
					if (errexit == 0)
					{
						errexit = 1;
						break;
					}
				}
			}
		}
		if ( Enc_Err_MtoerID == PlateLRMotor) //摆臂左右电机
		{
		}
		if ( Enc_Err_MtoerID == PlateUDMotor) //摆臂升降电机
		{
		}
		if ( Enc_Err_MtoerID == SewPlateMotor) //缝盘电机
		{
		}
	}

	if ( ErrorType == OTHER_ERRORFLAG) //其他错误
	{
	}

	/*个人定义 具体处理方式*/

}

//信号错误处理函数 ：机器停止运转 -> 报警报错 -> 等待修复 -> 继续
void SignalErrorHandle(unsigned long long Error)
{
	u8 cErrSigID[64] = {0}; //错误信号的ID 最多显示8个错误信号  一共64 ，最多用8个
	//SIGNALDATAREG ErrorInfo; //错误信息-- 每一位代表一个信号位 0代表该位无错误  1代表该位错误
	u8 loop = 0;
	u8 IdNum = 0;

	s_SigCorrectState = 0;

	//首先机器停止运转

	//报警报错
	for (loop = 0; loop < 64; loop++)
	{
		//找出来哪一位是1  即找出哪一位错了
		if ((Error >> loop ) == 0x0000000000000001)
		{
			cErrSigID[IdNum] = loop + 1;
			IdNum++;
		}
	}

#ifndef  TESTMODE

	//报错发送函数 在上位机上显示出来
	SignAlarmCmd_Send(IdNum, cErrSigID);

#endif

}

//2022.9.2
//发送固定信号错误
void SignalErrorID(unsigned char ID)
{
	u8 cErrSigID[64] = {0}; //错误信号的ID 最多显示8个错误信号  一共64 ，最多用8个
	//SIGNALDATAREG ErrorInfo; //错误信息-- 每一位代表一个信号位 0代表该位无错误  1代表该位错误
	u8 IdNum = 0;

	s_SigCorrectState = 0;

	//首先机器停止运转

	//报警报错
	cErrSigID[0] = ID - 51;

#ifndef  TESTMODE

	//报错发送函数 在上位机上显示出来
	SignAlarmCmd_Send(IdNum, cErrSigID);

#endif

}

//缝头动作里面归零 2024.9.20
void MotorGoHome(u8 MotorId)
{
	//ID = 2、3、4的电机正转工作，反转归零
	//	if ((MotorId == TubeUDMotor) || (MotorId == TongsMotor) || (MotorId == PlateLRMotor))

	SIGNALDATAREG Tempsignal;
	Get_ExitSignal(Tempsignal.clongdata);


	//  	if (MotorId == TubeLRMotor)
	//	{
	//		MotorControl_CmdGoTo(MotorId, -20); //先回到 10的位置，检测信号
	//		MotorControl_WaitWhileActive(MotorId);
	//                PRINTF("——————————电机以归零————————");
	//	}
	//    else
	//	{
	//		MotorControl_CmdGoTo(MotorId, -20);   //先回到 -50 的位置（过）
	//		MotorControl_WaitWhileActive(MotorId);
	//	}

	//       MotorControl_CmdGoTo(MotorId, 0);
	//        MotorControl_WaitWhileActive(MotorId);

	// 归零重新
	switch (MotorId)
	{
		case TubeLRMotor://// 1号电机   倾斜电机（袜筒摆动）
			if ( (Tempsignal.longdata & SIGNAL19) != SIGNAL19 ) //如果当前处于零位
			{

				//      MotorControl_CmdGoTo(MotorId, 0);
				//      MotorControl_WaitWhileActive(MotorId);

				MotorControl_CmdGoUntil(TubeLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeLRMotor].iMotZeroSpeed);
				//    MotorControl_WaitWhileActive(TubeLRMotor);
				//超过二秒，报错
                if(s_PowerResetState==0) //2023.7.18 
                {  
                    if(MotorControl_WaitTimeActive(TubeLRMotor, 2000)!=0) //2023.4.28            25秒    10秒
                    {
                       MotorControl_WaitTimeActive(TubeLRMotor, 50);//2024.5.21
                       MotorControl_SetParam(TubeLRMotor, Powerstep01_1_ABS_POS, 0);   
                    }  
                }
                else
                {
                    if(MotorControl_WaitTimeActive(TubeLRMotor, 600)!=0) // 2023.7.18  归过零后，时间变短  10秒 2023.8.16  3秒
                    {
                       MotorControl_WaitTimeActive(TubeLRMotor, 50);//2024.5.21
                       MotorControl_SetParam(TubeLRMotor, Powerstep01_1_ABS_POS, 0);   
                       
                    }                  
                
                 }  

			}

			break;

		case TubeUDMotor:  //// 2号电机   袜筒升降
			if ( (Tempsignal.longdata & SIGNAL27) != SIGNAL27 )  //如果当前处于零位
			{
				MotorControl_CmdGoUntil(TubeUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeUDMotor].iMotZeroSpeed);////运行直到信号接入
                
                if(s_PowerResetState==0) //2023.7.18 
                {                     
                    if(MotorControl_WaitTimeActive(TubeUDMotor, 3000)==0) //2022.9.25    25秒  15秒
                    {
                       EncoderRst(TubeUDMotor); // 找到零点后清0编码器    2023.9.15
                      Get_ExitSignal(Tempsignal.clongdata);              //确认已经离开零位
                      if ((Tempsignal.longdata & SIGNAL27) != SIGNAL27 )
                      {
                         //没收到信号
                          MotorControl_CmdGoTo(TubeUDMotor, -3);  //往下走3个
                      
                       }  
                    
                     }  
                    else
                    {
                         MotorControl_WaitTimeActive(TubeUDMotor, 50);//2024.5.21
                         MotorControl_SetParam(TubeUDMotor, Powerstep01_1_ABS_POS, 0);
                         EncoderRst(TubeUDMotor); // 找到零点后清0编码器               
                    
                    
                     }   
                }
                else
                {
                     if(MotorControl_WaitTimeActive(TubeUDMotor, 600)==0) //2022.9.25  
                    {
                      EncoderRst(TubeUDMotor); // 找到零点后清0编码器    2023.9.15
                      Get_ExitSignal(Tempsignal.clongdata);              //确认已经离开零位
                      if ((Tempsignal.longdata & SIGNAL27) != SIGNAL27 )
                      {
                         //没收到信号
                          MotorControl_CmdGoTo(TubeUDMotor, -3);  //往下走3个
                      
                       }  
                    
                     }  
                    else
                    {
                         MotorControl_WaitTimeActive(TubeUDMotor, 50);//2024.5.21
                         MotorControl_SetParam(TubeUDMotor, Powerstep01_1_ABS_POS, 0);
                         EncoderRst(TubeUDMotor); // 找到零点后清0编码器               
                    
                    
                     }                  
                
                
                 }  

			}

			break;
		case TongsMotor://// 3号电机  抓手上下
			if ( (Tempsignal.longdata & SIGNAL39) != SIGNAL39 )    //如果当前处于零位  抓手上限位
			{
				MotorControl_CmdGoUntil(TongsMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TongsMotor].iMotZeroSpeed);
                if(s_PowerResetState==0) //2023.7.18     
                {  
                    if(MotorControl_WaitTimeActive(TongsMotor, 2000)!=0) //2023.4.28  25秒    10秒
                    {
                      MotorControl_WaitTimeActive(TongsMotor, 50);//2024.5.21
                      MotorControl_SetParam(TongsMotor, Powerstep01_1_ABS_POS, 0);
                    
                    }  
                }
                else
                {
                    if(MotorControl_WaitTimeActive(TongsMotor, 600)!=0) //2023.4.28   3秒
                    {
                      MotorControl_WaitTimeActive(TongsMotor, 50);//2024.5.21
                      MotorControl_SetParam(TongsMotor, Powerstep01_1_ABS_POS, 0);
                    
                    }                 
                
                 }  
			}

			break;
		case PlateLRMotor://// 4号电机 摆臂左右 2022.6.25
			//如果当前处于零位
   //          MotorControl_SetParam(PlateLRMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(120)); //设置电机默认速度
    //          MotorControl_WaitWhileActive(PlateLRMotor);
          
			if ( (Tempsignal.longdata & SIGNAL18) != SIGNAL18 )
			{
				MotorControl_CmdGoUntil(PlateLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotZeroSpeed);
                if(s_PowerResetState==0) //2023.7.18     
                {  
				   if(MotorControl_WaitTimeActive(PlateLRMotor, 3000)!=0) //2023.4.18      25秒      15秒
                    { 
                      //超时
                      
                       //  
                      MotorControl_WaitTimeActive(PlateLRMotor, 50);//2024.5.21
                       MotorControl_SetParam(PlateLRMotor, Powerstep01_1_ABS_POS, 0);
                       EncoderRst(PlateLRMotor); // 找到零点后清0编码器
                    }  
                    else
                    {
                            //2022.8.9 
                           Delayms(50);
                        EncoderRst(PlateLRMotor); // 找到零点后清0编码器   2023.9.15
                        Get_ExitSignal(Tempsignal.clongdata);
                        if ( (Tempsignal.longdata & SIGNAL18) != SIGNAL18 ) 
                        {
                        
                          MotorControl_CmdGoTo(PlateLRMotor, -5);  //离开0位
                          MotorControl_WaitWhileActive(PlateLRMotor);
                        
                        }                  
                    
                     }  
                }
                else
                {
                    if(MotorControl_WaitTimeActive(PlateLRMotor, 600)!=0) //2023.4.18  3秒
                    { 
                      //超时
                      
                       //   
                       MotorControl_WaitTimeActive(PlateLRMotor, 50);//2024.5.21
                       MotorControl_SetParam(PlateLRMotor, Powerstep01_1_ABS_POS, 0);
                       EncoderRst(PlateLRMotor); // 找到零点后清0编码器
                    }  
                    else
                    {
                            //2022.8.9 
                           Delayms(50);
                         EncoderRst(PlateLRMotor); // 找到零点后清0编码器   2023.9.15
                         Get_ExitSignal(Tempsignal.clongdata);
                        if ( (Tempsignal.longdata & SIGNAL18) != SIGNAL18 ) 
                        {
                        
                          MotorControl_CmdGoTo(PlateLRMotor, -5);  //离开0位
                          MotorControl_WaitWhileActive(PlateLRMotor);
                        
                        }                  
                    
                     }                  
                
                }  
                
               /* 
                       //2022.8.9 
            	Get_ExitSignal(Tempsignal.clongdata);        
				if ( (Tempsignal.longdata & SIGNAL18) == SIGNAL18 )
				{

					MotorControl_CmdGoTo(PlateLRMotor, 200);
					MotorControl_WaitTimeActive(PlateLRMotor, 1000);
					
					Get_ExitSignal(Tempsignal.clongdata);  
					if ( (Tempsignal.longdata & SIGNAL18) != SIGNAL18 )
					{
						MotorControl_CmdGoUntil(PlateLRMotor, ACTION_RESET, BACKWARD, 120);
						MotorControl_WaitTimeActive(PlateLRMotor, 1000);
					}

				}
                */ 

			}
			else
			{
                /*
                    MotorControl_CmdGoTo(PlateLRMotor, 120);
                    MotorControl_WaitTimeActive(PlateLRMotor, 1000);
                   //2022.8.9 
                    Get_ExitSignal(Tempsignal.clongdata);                
                    if ( (Tempsignal.longdata & SIGNAL18) != SIGNAL18 )
                    {
                        MotorControl_CmdGoUntil(PlateLRMotor, ACTION_RESET, BACKWARD, 120);
                        MotorControl_WaitTimeActive(PlateLRMotor, 1000);
                    }
                  */
              
			}
            

            MotorControl_SetParam(PlateLRMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotRunSpeed)); //设置电机默认速度
            
			break;

		case PlateUDMotor://// 5号电机 摆臂升降
			if ( (Tempsignal.longdata & SIGNAL17) != SIGNAL17 )
			{
				MotorControl_CmdGoUntil(PlateUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateUDMotor].iMotZeroSpeed);
                if(s_PowerResetState==0) //2023.7.18  
                {  
                    if(MotorControl_WaitTimeActive(PlateUDMotor, 3000)!=0) //2023.4.28 2023.5.7  25秒  15
                    {
                         MotorControl_WaitTimeActive(PlateUDMotor, 50);  //2024.5.21
                         MotorControl_SetParam(PlateUDMotor, Powerstep01_1_ABS_POS, 0);
                         EncoderRst(PlateUDMotor); // 找到零点后清0编码器
                    
                     }  
                    else
                    {
                       EncoderRst(PlateUDMotor); // 找到零点后清0编码器  2023.9.15
                     } 
                }
                else
                {
                    if(MotorControl_WaitTimeActive(PlateUDMotor, 600)!=0) //2023.4.28 2023.5.7  3秒
                    {
                         MotorControl_WaitTimeActive(PlateUDMotor, 50);  //2024.5.21
                         MotorControl_SetParam(PlateUDMotor, Powerstep01_1_ABS_POS, 0);
                         EncoderRst(PlateUDMotor); // 找到零点后清0编码器
                    
                     }                  
                    else
                    {
                       EncoderRst(PlateUDMotor); // 找到零点后清0编码器  2023.9.15
                     }                 
                }  

			}
			break;

		case PlateArmMotor:// 6号电机 翻盖电机

			if ( (Tempsignal.longdata & SIGNAL14) != SIGNAL14 )
			{
				MotorControl_CmdGoUntil(PlateArmMotor,ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateArmMotor].iMotZeroSpeed);
				if(MotorControl_WaitTimeActive(PlateArmMotor, 2000)!=0) //2023.4.28  6秒
                {
                  MotorControl_WaitTimeActive(PlateArmMotor, 50);
                  MotorControl_SetParam(PlateArmMotor, Powerstep01_1_ABS_POS, 0);
                  
                }  

				//不走绝对位置，就几个脉冲 2022.4.17
				//     MotorControl_CmdMove(MotorId,FORWARD,SewTeoFileContext.SewTeoParam.iCapMotDis180);  //2022.4.15
				//     MotorControl_WaitWhileActive(MotorId);
			}
			break;
		case SewPlateMotor://7号电机 缝齿电机
			if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)  //在零位
			{
				MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[SewPlateMotor].iMotZeroSpeed*SewZeroSp);
                if(s_PowerResetState==0) //2023.7.18  
                {  
                    if(MotorControl_WaitTimeActive(SewPlateMotor, 3000)==0) //2023.4.18  5000  2023.4.28   25秒  15秒
                    {
                       Delayms(50);
                       EncoderRst(SewPlateMotor); // 找到零点后清0编码器  2023.9.15
                       Get_ExitSignal(Tempsignal.clongdata);
                
                      if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
                      {  
                        //没在零位，反向走2个 2022.8.7

                        MotorControl_CmdGoTo(SewPlateMotor, -2); //在做动作

                        }
                    }
                    else 
                    {
                        //超时
                      
                       //   
                      MotorControl_WaitTimeActive(SewPlateMotor, 50); //2024.5.21
                       MotorControl_SetParam(SewPlateMotor, Powerstep01_1_ABS_POS, 0);
                       EncoderRst(SewPlateMotor); // 找到零点后清0编码器              
                    
                    }  
                }
                else
                {
                    if(MotorControl_WaitTimeActive(SewPlateMotor, 2000)==0) //2023.4.18  5000  2023.4.28    10秒
                    {
                       Delayms(50);
                       EncoderRst(SewPlateMotor); // 找到零点后清0编码器   2023.9.15
                      Get_ExitSignal(Tempsignal.clongdata);
                
                      if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
                      {  
                        //没在零位，反向走2个 2022.8.7
               
                        MotorControl_CmdGoTo(SewPlateMotor, -2); //在做动作

                        }
                    }
                    else 
                    {
                        //超时
                      
                       //  
                       MotorControl_WaitTimeActive(SewPlateMotor, 50); //2024.5.21
                       MotorControl_SetParam(SewPlateMotor, Powerstep01_1_ABS_POS, 0);
                       EncoderRst(SewPlateMotor); // 找到零点后清0编码器              
                    
                    }                  
                
                }  
			}

			break;
		case SewingMotor:  //0号  缝头

	//		MotorControl_CmdGoUntil(SewingMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[SewingMotor].iMotZeroSpeed);// 2022.7.10  FORWARD
       
          //2023.6.17  
                      //2023.6.23  
            s_SewingModeTemp=s_SewingMode;  //2023.6.23
        //    if(s_SewingMode==0)
            {  
               s_SewingMode =YarnRun; //2022.9.22
            }
            s_CheckStatePro=0;  //2023.6.17
            
            MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置
            MotorControl_WaitTimeActive(SewingMotor, 1000);           //  5秒
            
            MotorControl_SetParam(SewingMotor, Powerstep01_1_ABS_POS, 0);  //2022.9.20 
            if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
            {
              s_CheckStatePro=0;  //2023.6.17
               MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置
               MotorControl_WaitTimeActive(SewingMotor, 1000);    // 5秒
            }          
            
            //2022.11.25
                        s_CheckStatePro=0;  //2023.6.17
             MotorControl_CmdGoTo(SewingMotor, 10); //在做动作
             MotorControl_WaitTimeActive(SewingMotor, 600);  //  3秒
             
			MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
            s_SewPinRunPro=0;//2023.12.30
            
	//		MotorControl_WaitWhileActive(SewingMotor);
            
                     
            s_SewingMode=s_SewingModeTemp; //2023.6.23
 //2023.6.17            
//            if(s_SewingMode==YarnRun)
//            {  
//               s_SewingMode =NoSewing;
//            }

			break;
		case WindMotor://风门电机


			break;

	};




	//ID = 1、5、7、8的电机反转工作，正转归零
	//	if (MotorId == PlateUDMotor)
	//	{
	//		MotorControl_CmdGoTo(MotorId, 50); //先回到 50的位置，检测信号
	//		MotorControl_WaitWhileActive(MotorId);
	//	}
	//	if (MotorId == SewPlateMotor)
	//	{
	//		MotorControl_CmdGoTo(MotorId, 50); //先回到 50的位置，检测信号
	//		MotorControl_WaitWhileActive(MotorId);
	//	}
	//	if (MotorId == PlateArmMotor)
	//	{
	//		MotorControl_CmdGoTo(MotorId, 80); //先回到 80的位置，检测信号
	//		MotorControl_WaitWhileActive(MotorId);
	//	}


	PRINTF("——————————电机以归零————————");

}
