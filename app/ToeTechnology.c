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



//??????????
SEWTEOFILECONTEXT SewTeoFileContext;


//????????????????
u8 SewingCirNum = 0;
//???????????????
u8 SewingNeedleNum = 0;

//???????????????
u8  s_SewNeedleCount;
//?????????????¦Ë??
s32 SewPlateMovePos; //= FIRSTNEEDLEPOS;
//????????????????
u16 SewPlateMoveSteps;
// ????????????????
u32  PulseNum;
u32  PulseNumAfter;
u32  PulseNumEvOd; //2025.5.20 ?????????????????????
//2022.11.24
//????????????????  ?????
u8  s_SewRunCount;
// ???????¦Ë?? 2022.11.25  
u16 iSewFirst0Pos;   //2024.9.12  ????????§³??255?????u16  u8

//?????
u16 s_SewStepTotal = 0;
//?????¦Ë01-15?????
u16 s_SewResetStepTotal = 0;

//????????????
unsigned long long ExternStandard = 0x0000000000000000;
//??????????¦Ë??
unsigned long long ExtSignBit = 0x0000000000000000;

long long CloSigErrorBit = 0x000007ffffffffff;  //???????????????????????????=0??¦Ä???? = 1??
//????????????????§»???
//??????????
u8 InitSignalState[8] = {0x6A, 0x24, 0x07, 0x55, 0xC6, 0x02, 0x00, 0x00};

static short MotorRange[8] = {400, 3000, 9870, 3030, 6470, 6200, 3100, 8082};//???????

//??????????
void GetRepeatRange(void);
extern u8 s_CheckStatePro;     // 2023.6.17
//???????????
SIGNALDATAREG SignalDataReg;     //????????????????
SIGNALDATAREG SignalStandard;    //?????????

extern u8 s_SewPinRunPro;     // 2023.12.20  ??????????

extern SEWINGMODE  s_SewingModeTemp; //2023.6.23 2024.9.20
static u8 IsTubeParallelCandidate(MOTORACTINFO MtrAct, u8 *pMotorId);
static int GetTubeParallelTargetPos(MOTORACTINFO MtrAct, u8 MotorId);
static void PrepareTubeParallelMotor(u8 MotorId, int TargetPos);
static void QueueTubeParallelGoTo(u8 MotorId, int TargetPos);
static void FinishTubeParallelMotor(u8 MotorId, int TargetPos);
static u8 RunTubeParallelMotors(MOTORACTINFO TubeLRAct, MOTORACTINFO TubeUDAct);
//???????§Ø?? ???  ????????????????????
signed char TestMotorControl_WaitTimeActive(u8 MotorId, u16 time)











{
	u16 count = 0;//?????????????
	bool value;
    //2024.5.27
    u16   RealVal; // ??????????????¦Ë??,????  RealPos,
    int  RealValComp; //2023.4.19    ?????????u16??? ????????????????¦Ë??? 
    int  iMotorPos; //2022.7.20 ??????§à??????????/?????¦Ë??
    
    int  RealValComp1; //2023.4.19  ?????????????????  
    int  iMotorPos1; //2022.7.20    ?????????§à??????????/?????¦Ë??
    
	u16 PosDevi=0;//¦Ë?????    
    
    //2024.5.27 
    //?§Ø????????????????§Ò???????
    if ((MotorId == TubeUDMotor) || (MotorId == PlateLRMotor) || (MotorId == PlateUDMotor) || (MotorId == SewPlateMotor))
    {
      
        RealVal = Get_Encoder(MotorId); // + EncMendValue[MotorId];  //????
        
    //2023.4.18   ??¦Ë?????§Ú???  ??  65532  ??-1
        if (RealVal > 0x8000)   
        { //?????
        
          RealValComp=-(0xffff-RealVal);
        }  
        else
        {
           RealValComp=RealVal;
        
         }  
        
 		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN?§Ø?????
		iMotorPos = MotorControl_GetPosition(MotorId);//??????¦Ë??
		CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN?§Ø?????           
            
    } 
	while (1)
	{
		Delayms(50); //2023.5.25   5MS
       // DelayMS(1);  //2023.5.25
        
		count++;
		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN?§Ø?????
		value = MotorControl_IsDeviceBusy(MotorId);//????????????????1??
		CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN?§Ø?????
        
        IWDG_ReloadCounter();	//¦É??   2023.4.18 
        

      
		if (value == TRUE)
		{
			if (count >= time)
			{
#ifndef NOSTEPMOTOTIMEOUT//?????§Ø????????????

				MotorControl_CmdHardStop(MotorId);//???
				BackLedLevel(s_LedLevelArr[1]);    //????
				return -1;//????????
#else
				MotorControl_CmdHardStop(MotorId);
				return 0;
#endif
			}
        //2024.5.27 
 #ifndef NOSTEPMOTOTIMEOUT           
            if ((MotorId == TubeUDMotor) || (MotorId == PlateLRMotor) || (MotorId == PlateUDMotor) || (MotorId == SewPlateMotor))
            {
               if((count%200)==0)  //0.5S ?????  2024.5.28
               {
                     RealVal = Get_Encoder(MotorId); // + EncMendValue[MotorId];  //????
                    
                //2023.4.18   ??¦Ë?????§Ú???  ??  65532  ??-1
                    if (RealVal > 0x8000)   
                    { //?????
                    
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
                       RealValComp1 = RealValComp1 * SewCLK / 1000; // 400 / 1000; //???¦Ë??  ??????400 800
                    }
                    else
                    {   
                       RealValComp1 = RealValComp1 * 10 / 25; // 400 / 1000; //???¦Ë??
                    }
            
            
                     CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN?§Ø?????
                     iMotorPos1 = MotorControl_GetPosition(MotorId);
                     CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN?§Ø?????        
                     
                     if(iMotorPos1>iMotorPos)
                     {
                       iMotorPos1=iMotorPos1-iMotorPos;
                      }  
                     else
                     {
                       iMotorPos1=iMotorPos-iMotorPos1;
                      
                     }  
                     
                    if (RealValComp1 <= iMotorPos1) //??????¦Ë????????¦Ë??=?????
                    {
                        PosDevi = iMotorPos1 - RealValComp1;//¦Ë?????
                    }
                    else//???¦Ë??§³?????¦Ë??=????
                    {
                        PosDevi = RealValComp1 - iMotorPos1;
                    }                    
                    if(PosDevi>50)
                    {
                        MotorControl_CmdHardStop(MotorId);
                        BackLedLevel(s_LedLevelArr[1]);    //????                 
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
//???????§Ø?? ???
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
		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN?§Ø?????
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
        
		CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN?§Ø?????
        
             
        
        IWDG_ReloadCounter();	//¦É??   2023.4.18 
        
		if (value == TRUE)
		{
			if (count >= time)
			{
#ifndef NOSTEPMOTOTIMEOUT
				s_SewWorkState = 3;
				Exti_TecModeBkp = s_StepTecMode;    //?????????????????????????
				s_StepTecMode = NoTeching;           //?????¡Â¨¿?????
				s_ExtiStopState = 0;  //?????????¦Ë
				s_StepStopState = 1;  // ?????????????¦Ë(??????????????????¦Ä??????ÙM?????)
				s_MotorZeroFlag = 1;
				s_MotorFaultFlag = 1;
				MotorControl_CmdHardStop(MotorId);
				BackLedLevel(s_LedLevelArr[1]);    //????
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
//??????????????
signed char TestWindMotorTimeOut(u16 time)
{
	SIGNALDATAREG TempSignal;
	u16 count = 0;

//	if (s_MotorZeroFlag == 1)  //???????????
//	{
//		s_MotorZeroFlag = 0;
//	}

	while (1)
	{
		Delayms(10);
		//????????
		Get_ExitSignal(TempSignal.clongdata);


		//?§Ø????????????????¦Ë???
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
				TIM_Cmd(TIM5, DISABLE);  //???????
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
			TIM_Cmd(TIM5, DISABLE);  //???????
			BackLedLevel(s_LedLevelArr[1]);    //????



#else


#endif
			return -1;
		}

	}
	return 0;
}
//??????????????
signed char WindMotorTimeOut(u16 time)
{
	SIGNALDATAREG TempSignal;
	u16 count = 0;

	if (s_MotorZeroFlag == 1)  //???????????
	{
		s_MotorZeroFlag = 0;
	}
	while (1)
	{
		Delayms(10);
		//????????
		Get_ExitSignal(TempSignal.clongdata);


		//?§Ø????????????????¦Ë???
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
				TIM_Cmd(TIM5, DISABLE);  //???????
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
			TIM_Cmd(TIM5, DISABLE);  //???????
			s_SewWorkState = 3;
			Exti_TecModeBkp = s_StepTecMode;    //?????????????????????????
			s_StepTecMode = NoTeching;           //?????¡Â¨¿?????
			s_ExtiStopState = 0;  //?????????¦Ë
			s_StepStopState = 1;  // ?????????????¦Ë(??????????????????¦Ä??????ÙM?????)
			s_MotorZeroFlag = 1;
			s_MotorFaultFlag = 1;
			BackLedLevel(s_LedLevelArr[1]);    //????



#else


#endif
			return -1;
		}

	}
	return 0;
}

/* 2024.4.18
//??????§Ö????????
void AllSigCheck(void)
{
	unsigned long long TempStandard = 0x0000000000000000;
	unsigned long long TempSignal   = 0x0000000000000000;

	Get_ExitSignal(SignalDataReg.clongdata); //???????

	TempSignal = SignalDataReg.longdata & CloSigErrorBit;      //???????????????¦Ë

	TempStandard =  SignalStandard.longdata & CloSigErrorBit;  //?????????????¦Ë

	if (TempSignal != TempStandard )
	{
		SignalErrorHandle(TempSignal); //???????? ????????  ???????????????????
	}
}
*/
//????????? ?? ???????
void  TecMotorAction(MOTORACTINFO MtrAct)
{
	int MotorId = 0; //???(ID)
	u16 MotorZore;  //???0?????
	u16 a = 0;
	s16 MotorValue = 0; //???¦Ë???
	u8 MotorParaNum = 0;  //????????
	int FlowerTypeValue = 0;//????????
	u16 MotorRangeValue = 0;//????????
	short iMotoSpeed = 0;     // ?????????? ?????

	int  iMotorPos; //2022.7.20//??????¦Ë??
	bool value;  //2023.3.21    
    int iBusyCount=0;
 	SIGNALDATAREG Tempsignal; //2023.3.21//SIGNALDATAREG?FLASH??????
    
	MotorValue = ParRatio * MtrAct.iMotorValue ;
	MotorId = MtrAct.cMotorID - 6 ;  //???¦Å?6???????????0????? - 6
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
	if (MotorId < 0 || MotorId > 8) //????????????????
	{
		Delayms(5);
		return;
	}
	//??????ID ==0 ?????????????
	if (MtrAct.cMotorID != 0)
	{
		s_QueryMotorID = MotorId;  //??????¦Ë???????????ID????
		//????????????
		if (MotorId != WindMotor)
		{
			/*
			if (WorkInfo.cMotoSpeedChange[MotorId] == 1)
			{
				if (SewTeoFileContext.SewTeoParam.SewMotSpeed[MotorId].iMotRunSpeed != 0)
				{
					MotorControl_SetParam(MotorId, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[MotorId].iMotRunSpeed)); //????????????
					MotorControl_WaitWhileActive(MotorId);
				}
				WorkInfo.cMotoSpeedChange[MotorId] = 0;
			}
			*/

			switch (MtrAct.cMotorMode)
			{

				case 0 :  //¦Ë????
				case 6 : // ??????

					//2022.7.19 ??????? ????
					if (MotorId == PlateLRMotor)//??????? ???§Ò???????
					{
						s_PlateLRM = 1;//??????? ????

					}

					// 1. ?????¦Ë?????? MotorValue?¦Ë???
					if (MtrAct.cMotorMode == 0)
					{
						MotorValue =  MtrAct.iMotorValue;//???? 
					}
					// 2. ????????????MotorParaNum???????,MotorParaNum??????????????0?????????1??????????????????????????????????????
					else
					{
						// 2.1 ????????????????
						MotorParaNum =  MtrAct.iMotorValue;  //??????????§Ó?????????????§Ú??
						if (MotorParaNum == 0) //?????????0  ????????????
						{
							//2022.11.24

							if (SewTeoFileContext.SewTeoParam.iSewType == 2) //?????????2??
							{
								if (s_RepeatCnt[5] == 0)
								{
									//??1?¦Ç?
									if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 0) //???
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;

									}
									else if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 1) //????
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;

									}
									else if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 2) //???  ?????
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
									//??2?¦Ç?
									if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 0) //???
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;

									}
									else if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 1) //????
									{
										MotorValue = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;

									}
									else if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 2) //???  ?????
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

							iSewFirst0Pos = MotorValue; //2022.11.25 ????????¦Ë??
						}
					//	else if (MotorParaNum == 10) //????10 ???????????????10¦Ë??
					//	{
					//		MotorValue = SewTeoFileContext.SewTeoParam.iSwingLRPos10;
					//	}
						else if ((MotorParaNum == 11)||(MotorParaNum == 19)) //????11 ??????????????-??
						{
							MotorValue = SewTeoFileContext.SewTeoParam.iCapMotDis180;
						}
						else if (MotorParaNum == 12) //????12 ????????? 2022.9.16
						{
							MotorValue = SewTeoFileContext.SewTeoParam.iSewLastNdl;
						}
						else   //????1-9 ?????????????2?§Ö??????????1¦Ë??-????????¦Ë9¦Ë??
						{
                          if ((MotorId == PlateUDMotor)) //???? 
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
                          else if (MotorId == PlateLRMotor)//????
                          {
                            if((MotorParaNum==6)||(MotorParaNum==1))
                            {
                               MotorValue = MotorParameter(6);
                             }  
                             else if((MotorParaNum==10)||(MotorParaNum==2))
                             {
                                MotorValue = SewTeoFileContext.SewTeoParam.iSwingLRPos10;
                             }   
                            else  ///3 ???????¦Ë??
                            {
                              MotorValue = SewTeoFileContext.SewTeoParam.iSwingMovePos;
                            
                             }
                            
                          }  
                           else if (MotorId == TongsMotor)//???                           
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
                           else if (MotorId == TubeUDMotor)//???????  ????1                       
                          {
                               if(MotorParaNum==1)
                               {
                                 MotorValue = SewTeoFileContext.SewTeoParam.iSlvIOPos;
                               }                           
                          }  
                          else if (MotorId == TubeLRMotor)//??????    ????1                    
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

						//MotorValue = MotorParameter(MotorParaNum);  //????FLASH?§Ø????????????¦Ë??????????
					}
					// 3. ??¦Ë??
					// ??????¦Ë??
					// 2022.10.13  ?????????????
					if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
					{
						iMotorPos = MotorControl_GetPosition(MotorId);
						StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
					}
					// 4 if(iMotorPos<=0??
                    if (s_StepTecMode == BasResetMode)   //2023.9.15  ??????¦Ë???????????
                    {
                    
                       if(iMotorPos<0)
                       {
                       
                         	break;  //???
                       
                        }   
                    
                    }  
                    /*
                  // 2023.12.13    ?????§Ó???   ?????????§Ó???8 ???????????
 					if ((MotorId == TongsMotor)&&(SewTeoFileContext.SewTeoParam.iSlvSwingMode==1)&&(MotorParaNum==8)) //
					{
                       //2023.12.13
                      if((s_SewingStep>=s_RepeatRan[0][0])&&(s_SewingStep<=s_RepeatRan[0][1]))
                      {
                        if(s_RepeatCnt[0]<8)
                        {  
                         FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[s_RepeatCnt[0]]; //????????????¦Ë??
                        }
                        else
                        {
                            FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[0];
                         }  
                       }                     
                                          
					}                   
                    */
                    // 5. ????????????¦Ë??
					StepMotoRunInfo[MotorId].MotorValueEnd = MotorValue;
                    
					// 6. ??????
					// 6.1 ??????????????????-???? ???????§Ø??????????????????
					if (MotorParaNum == 11) //????11 ??????????????-??
					{
						//???????¦Ë????????????
						MotorControl_CmdMove(MotorId, FORWARD, MotorValue); //2022.4.15
                        StepMotoRunInfo[MotorId].MotorStatus=1;
						MotorControl_WaitWhileActive(MotorId);
                        StepMotoRunInfo[MotorId].MotorStatus=0;
					}
					else // 6.2??????????????????
					{
						// 6.2.1 ????????0¦Ë?????????¦Ë??????????????¦Ë?¨²???????????¦Ë???????0
						MotorZore = Get_MotorZore();  //???????????
						a = 0x0001 << MotorId;
						//?§Ø?????????0¦Ë
						if ( (MotorZore & a ) == a )
						{
                            StepMotoRunInfo[MotorId].MotorStatus=3;
							MotorControl_CmdReleaseSw(MotorId, ACTION_RESET, FORWARD); //????0??¦Ë??

                            
							//???????????
							if (MotorControl_WaitTimeActive(MotorId, 400) != 0)   //2024.5.27
							{
								MotorControl_CmdHardStop(MotorId);
							}
							else
							{
								// MotorControl_WaitWhileActive(MotorId);
								EncoderRst(MotorId); // ?????????0??????
                                StepMotoRunInfo[MotorId].MotorStatus=0;
                                StepMotoRunInfo[MotorId].iMotorRunPos=0; 
							}
                            
						}
						//Delayms(5000);
						// 6.2.2 ??§Ö?????
                        StepMotoRunInfo[MotorId].MotorStatus=1;
						MotorControl_CmdGoTo(MotorId, MotorValue); //????????
						MotorControl_WaitWhileActive(MotorId);
                        StepMotoRunInfo[MotorId].MotorStatus=0;
						Delayms(100);
                        StepMotoRunInfo[MotorId].MotorStatus=1;
						MotorControl_CmdGoTo(MotorId, MotorValue); //????????
						MotorControl_WaitWhileActive(MotorId);
                        StepMotoRunInfo[MotorId].MotorStatus=0;
						Delayms(100);

						if ((MotorId == 7) && (MotorParaNum == 0)) //2022.4.15
						{
							//?????
							PRINTF("???????:%d", MotorValue);
						}
						// 6.2.2 ??????????
						Encoder_Handler(MotorId, MotorValue);
						s_PlateLRM = 0; //2022.7.19
					}
					break;

				case 1 : //?????
					s_PlateLRM = 0; //2022.7.19
					if (MotorValue == 1) //2022.9.20
					{
						iMotoSpeed = SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd1 ; //???????? 2022.4.22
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

						iMotoSpeed = MotorValue * 60 / 400; //???????? 2022.4.22
                        if(iMotoSpeed<5) //2025.4.19
                        {
                          iMotoSpeed=5;
                         }  
                          
					}
					if (iMotoSpeed > 0)
					{
                        
						MotorControl_SetParam(MotorId, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(iMotoSpeed)); //?????????
						MotorControl_WaitWhileActive(MotorId);

                        if(iMotoSpeed<SewTeoFileContext.SewTeoParam.SewMotSpeed[MotorId].iMotZeroSpeed)
                        {  
                            //2025.3.15 ??????§³????§³??????????§³???  ?????§³????????
                            if((MaxSpd_rmin_to_Par(iMotoSpeed)*15.25)<(MinSpd_rmin_to_Par(iMotoSpeed)*0.238))
                            {
                                  MotorControl_SetParam(MotorId, Powerstep01_1_MIN_SPEED, (MinSpd_rmin_to_Par(iMotoSpeed-2))); //????????§³???
                                  MotorControl_WaitWhileActive(MotorId);                            
                            
                            }      
                            else
                            {  
                                  MotorControl_SetParam(MotorId, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(iMotoSpeed)); //????????§³???
                                  MotorControl_WaitWhileActive(MotorId);
                            }
                        }
						WorkInfo.cMotoSpeedChange[MotorId] = 1;
                        
					}
					break;

				case 2 : // ??????
					//2022.7.19 ??????? ????
					if (MotorId == PlateLRMotor)
					{
						s_PlateLRM = 1;

					}

					MotorZore = Get_MotorZore();  //???????????  2022.4.14
					a = 0x0001 << MotorId;

					//?§Ø?????????0¦Ë
					if ( (MotorZore & a ) == a )
					{
                       StepMotoRunInfo[MotorId].MotorStatus=3;
						MotorControl_CmdReleaseSw(MotorId, ACTION_RESET, FORWARD); //????0??¦Ë??
						//???????????
						if (MotorControl_WaitTimeActive(MotorId, 400) != 0)  //2014.5.27
						{
							//????
							MotorControl_CmdHardStop(MotorId);
						}
						else
						{
							// MotorControl_WaitWhileActive(MotorId);
							EncoderRst(MotorId); // ?????????0??????
                            StepMotoRunInfo[MotorId].MotorStatus=0;
                            StepMotoRunInfo[MotorId].iMotorRunPos=0; 
						}
					}
					//??????¦Ë?? 2022.7.29
					if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
					{
						iMotorPos =  MotorControl_GetPosition(MotorId);
						StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
					}

					MotorRangeValue = SewTeoFileContext.SewTeoParam.iMotorRange[MotorId];

					StepMotoRunInfo[MotorId].MotorValueEnd = MotorRangeValue;

                    StepMotoRunInfo[MotorId].MotorStatus=1;
					MotorControl_CmdGoTo(MotorId, MotorRangeValue); //????????
					MotorControl_WaitWhileActive(MotorId);
                    StepMotoRunInfo[MotorId].MotorStatus=0;

					Encoder_Handler(MotorId, MotorRangeValue);
					s_PlateLRM = 0; //2022.7.19
					break;

				case 3 : // ??????
					//??????¦Ë?? 2022.7.29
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
					//Encoder_Handler(MotorId, MotorValue);  //???????§Ø?2022.4.16
					break;

				case 4 : // ?????

					DelayMS(MotorValue);

					break;

				case 5 : // ??????
					//??????¦Ë?? 2022.7.29
					if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
					{
						iMotorPos =  MotorControl_GetPosition(MotorId);
						StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
						StepMotoRunInfo[MotorId].MotorValueEnd = 0;
					}
                    if (MotorId == TongsMotor) //2023.3.21 
                    {  
                       StepMotoRunInfo[MotorId].MotorStatus=2;  
                      TongsMotorReset();//???????¦Ë
                      MotorControl_WaitWhileActive(MotorId);
                       StepMotoRunInfo[MotorId].MotorStatus=0;  
                    }
                    else if(MotorId==PlateArmMotor)
                    {  
                      	Get_ExitSignal(Tempsignal.clongdata);
                       //????
                      // if() //??¦Ë???
                        if((Tempsignal.longdata & SIGNAL13) != SIGNAL13)
                        {
                          
                          iBusyCount=0;//2025.10.28
                         // if (JudgeStepDir(MotorId) == 1) ???????§Ø????
                          {  
                            MotorControl_CmdMove(MotorId,FORWARD,400);  //2022.4.15     2025.10.28
                          }
//                          else
//                          {
//                            MotorControl_CmdMove(MotorId,BACKWARD,100);  //2022.4.15
//                          
//                           }  
                            CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN?§Ø?????
                            value = MotorControl_IsDeviceBusy(MotorId);
                            CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN?§Ø?????
                            
                             while (value == TRUE)
                         
                             {
                                iBusyCount++;
                                CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN?§Ø?????
                                value = MotorControl_IsDeviceBusy(MotorId);
                                CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN?§Ø?????    
                                Get_ExitSignal(Tempsignal.clongdata);
                                if(((Tempsignal.longdata & SIGNAL13) == SIGNAL13)||(iBusyCount>12000)) //2024.6.15  2000      2025.10.28  3000
                                {
                                     MotorControl_CmdHardHiZ(PlateArmMotor);
                                     break;
                                 }  
                             
                              }                                                                                                        
                          
                        }  
                    }  
                    else if(MotorId==PlateLRMotor) //2023.5.5  ??????????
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
                            CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN?§Ø?????
                            value = MotorControl_IsDeviceBusy(MotorId);
                            CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN?§Ø?????
                            
                             while (value == TRUE)
                         
                             {
                                iBusyCount++;
                                CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN?§Ø?????
                                value = MotorControl_IsDeviceBusy(MotorId);
                                CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN?§Ø?????    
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

				case 7 : // ??????
					//#ifndef  TESTMODE
					if (MotorId == TongsMotor) //??????????
					{
                      
                  // 2023.12.13    ?????§Ó???   ?????????§Ó???8 ???????????
 		//			if ((MotorId == TongsMotor)&&(SewTeoFileContext.SewTeoParam.iSlvSwingMode==1)&&(MotorParaNum==8)) //
					
                       //2023.12.13
                      if((s_SewingStep>=s_RepeatRan[0][0])&&(s_SewingStep<=s_RepeatRan[0][1])&&(SewTeoFileContext.SewTeoParam.iSlvTiltMode==1)&&(s_StepTecMode == MachTecAction))
                      {
                         //???????
                        if(s_RepeatCnt[0]<8)
                        {  
                          FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[s_RepeatCnt[0]]; //????????????¦Ë??
                        }
                        else
                        {
                              MotorValue =  MtrAct.iMotorValue ;

                            FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[7];
                         }  
                       }                     
                                          
                      else if((s_SewingStep>=s_RepeatRan[7][0])&&(s_SewingStep<=s_RepeatRan[7][1])&&(SewTeoFileContext.SewTeoParam.iSlvTiltMode==1)&&(s_StepTecMode == MachTecAction))
                      {
                        //?????
                        if(s_RepeatCnt[7]<8)
                        {  
                          FlowerTypeValue = SewTeoFileContext.SewTeoParam.iTongsTurnPos[s_RepeatCnt[7]]; //????????????¦Ë??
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
					else if (MotorId == TubeLRMotor) //??§Ò??????
					{
                      //2023.12.13
                      if((s_SewingStep>=s_RepeatRan[1][0])&&(s_SewingStep<=s_RepeatRan[1][1])&&(SewTeoFileContext.SewTeoParam.iSlvSwingMode==1)&&(s_StepTecMode == MachTecAction))  //iSlvSwingMode
                      {
                        if(s_RepeatCnt[1]<8)
                        {  
                         FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[s_RepeatCnt[1]]; //????????????¦Ë??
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
					else if (MotorId == TubeUDMotor) //???????????
					{
                        //2023.12.13
                       //2023.12.13
                      if((s_SewingStep>=s_RepeatRan[1][0])&&(s_SewingStep<=s_RepeatRan[1][1])&&(SewTeoFileContext.SewTeoParam.iSlvSwingMode==1)&&(s_StepTecMode == MachTecAction))
                      {
                        if(s_RepeatCnt[1]<8)
                        {  
                          FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvStickPos[s_RepeatCnt[1]]; //????????????¦Ë??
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
					if (MotorId == SewingMotor) //???????
					{
						if (SewTeoFileContext.SewTeoParam.iSewFrontNdl != 0)
						{
							if (s_SewingMode == BeforeSewing) //?????????
							{
                              
							}
							else
							{
								s_SewNeedleCount = 0;
								s_SewingMode = BeforeSewing; //??????¦Ë  ???  ??????
							}

							__set_PRIMASK(1);  //???§Ø?, ????????????????§Ø?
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
                            
                            iSewSingCheck=0; // ????????????? 2025.8.9
                            iSewSingSpeed=BeforeAfterSpd; // ????????							
                            __set_PRIMASK(0);  //???§Ø?, ????????????????§Ø?

                            
							PRINTF("??????:%d", SewTeoFileContext.SewTeoParam.iSewFrontNdl);
							//??????????     MotorControl_WaitTimeActive(MotorId, 5000);//???5??
                            //2024.11.23  ?§Ø???????? s_SewNeedleCount=0;,???????
							while (s_SewNeedleCount < SewTeoFileContext.SewTeoParam.iSewFrontNdl)  
							{
								if (s_SewingMode == BeforeSewing)
								{
									//????
									//???
								}
								if (s_ExtiStopState == 1) //???§Ø?????????????????
								{
									s_ExtiStopState = 0;  //??????¦Ë
									s_StepStopState = 1;  // ?????????????¦Ë??0x01???????????????¦Ë
									break;
								}
 //2025.8.8                      ???????????
                                if (s_SewPlateErrState == 2) //2023.6.9
                                {
                                    ExtiStopState = ExtiSewingStop;      //??????¦Ë?¨®????? 2023.6.25
                                     
                                    s_SpecialAlarmType = 4;  //?????????
                                    s_SewWorkState = 3;      //2023.12.27   =3 ???  2   ??????
                                    
                                    Exti_TecModeBkp = s_StepTecMode;    //?????????????????????????
                                    s_StepTecMode = NoTeching;           //?????¡Â¨¿?????
                                    s_ExtiStopState = 0;  //?????????¦Ë
                                    s_StepStopState = 1;  // ?????????????¦Ë(??????????????????¦Ä??????ÙM?????)
                                    s_MotorZeroFlag = 0;   //2022.9.14
                                    s_MotorFaultFlag = 0;  //2022.9.14           
                                    s_EncoderErrFlag = 0;  //????????????????¦Ë          
                                    s_SewPlateErrState = 0;//??????¦Ë
                                    BackLedLevel(s_LedLevelArr[1]);    //????
                                    MotorControl_CmdHardHiZ(SewingMotor); //??????????  2022.9.15      
                                    s_SewPinRunPro=0;//2023.12.30
                                    
                                    s_StopFlag = 0; //2023.12.27 ?????§Ý???????
                                    break;
                                 }     
                                //??????? 2025.8.9
                                 if (s_SewPlateErrState == 3) //2023.6.9
                                {
                                    ExtiStopState = ExtiSewingStop;      //??????¦Ë?¨®????? 2023.6.25
                                     
                                    s_SpecialAlarmType = 5;  //??????? 2025.8.9
                                    s_SewWorkState = 3;      //2023.12.27   =3 ???  2   ??????
                                    
                                    Exti_TecModeBkp = s_StepTecMode;    //?????????????????????????
                                    s_StepTecMode = NoTeching;           //?????¡Â¨¿?????
                                    s_ExtiStopState = 0;  //?????????¦Ë
                                    s_StepStopState = 1;  // ?????????????¦Ë(??????????????????¦Ä??????ÙM?????)
                                    s_MotorZeroFlag = 0;   //2022.9.14
                                    s_MotorFaultFlag = 0;  //2022.9.14           
                                    s_EncoderErrFlag = 0;  //????????????????¦Ë          
                                    s_SewPlateErrState = 0;//??????¦Ë
                                    BackLedLevel(s_LedLevelArr[1]);    //????
                                    MotorControl_CmdHardHiZ(SewingMotor); //??????????  2022.9.15      
                                    s_SewPinRunPro=0;//2023.12.30
                                    
                                    s_StopFlag = 0; //2023.12.27 ?????§Ý???????
                                    break;
                                 }                                    
                                
							}
						}
					}
					else
					{
						MotorZore = Get_MotorZore();  //???????????  2022.4.14
						a = 0x0001 << MotorId;

						//?§Ø?????????0¦Ë
						if ( (MotorZore & a ) == a )
						{
                             StepMotoRunInfo[MotorId].MotorStatus=3;  
							MotorControl_CmdReleaseSw(MotorId, ACTION_RESET, FORWARD); //????0??¦Ë??
							//???????????
							if (MotorControl_WaitTimeActive(MotorId, 400) != 0) //2024.5.27 
							{
								//????
								MotorControl_CmdHardStop(MotorId);
							}
							else
							{
								// MotorControl_WaitWhileActive(MotorId);
								EncoderRst(MotorId); // ?????????0??????
                                 StepMotoRunInfo[MotorId].MotorStatus=0;  
                                 StepMotoRunInfo[MotorId].iMotorRunPos=0;
							}
						}
						//??????¦Ë?? 2022.7.29
						if (s_SewMotorContinuFlag == 0) //1;//2022.10.13)
						{
							iMotorPos = MotorControl_GetPosition(MotorId);
							StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
							StepMotoRunInfo[MotorId].MotorValueEnd = FlowerTypeValue;
						}
                        StepMotoRunInfo[MotorId].MotorStatus=1; 
						MotorControl_CmdGoTo(MotorId, FlowerTypeValue); //????????
						MotorControl_WaitWhileActive(MotorId);
                        StepMotoRunInfo[MotorId].MotorStatus=0; 

						Encoder_Handler(MotorId, FlowerTypeValue);   //2022.4.16
					}
					//#endif
					break;
			}
		}
		//??????
		else
		{
			switch (MtrAct.cMotorMode)
			{
				case 0 :  //¦Ë????
					//SewWindPosAsk_Send(MtrAct.iMotorValue);
					StepMotoRunInfo[MotorId].MotorValueEnd = MtrAct.iMotorValue;
                    StepMotoRunInfo[MotorId].MotorStatus=1; //????
                    WriteAllPowerSaveInfo(); //2024.10.13
					WindPosCtrl(MtrAct.iMotorValue);
                    
					break;

				case 3 : // ??????
					//SewWindPosAsk_Send(0);
					StepMotoRunInfo[MotorId].MotorValueEnd = 0;
                    StepMotoRunInfo[MotorId].MotorStatus=2; //????
                    WriteAllPowerSaveInfo(); //2024.10.13
					WindSetHome();
                    
					break;

				case 6 : // ??????

					break;

				case 7 : // ??????
					MotorValue =  MtrAct.iMotorValue ;

					FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSewDprStep[MotorValue];

					StepMotoRunInfo[MotorId].MotorValueEnd = FlowerTypeValue;
                    StepMotoRunInfo[MotorId].MotorStatus=1; //????
                    WriteAllPowerSaveInfo(); //2024.10.13
					WindPosCtrl(FlowerTypeValue);
                    
					//SewWindPosAsk_Send(FlowerTypeValue);
					break;

			}

		}
	}
	WorkInfo.cEmageStop = 0;
}


//????????? ?? ????????

u8 TempSendfhn[8] = {0};
void TecValveAction(VALVESIGNALINFO ValveSignalInfo[])
{
	u8 TempSendBuf[8] = {0};         //?????????   2025.11.14
	int ValSigId = 0;     //??????
	u8  cIDTRUE; //2022.8.31
	u8 cGaoDiYa; //2022.9.8

	u8 Line = 0, Row = 0, j = 0;

	cGaoDiYa = 0;

	memcpy(TempSendBuf, s_ValveData, DevNmb);

	for (j = 0 ; j < 12 ; j++)
	{
		//?§Ø???????? 0x00??????0x01???
		if ((ValveSignalInfo[j].cValSgnType) == 0x00)  //????????
		{
			if (ValveSignalInfo[j].cValSgnID != 0)   // ????§Ø???
			{
				//2022.8.31
				if (ValveSignalInfo[j].cValSgnID == 34)   
				{
					//cIDTRUE =77;//2023.3.16  57;//??????153;
                    cIDTRUE=GasConfigInfo.GasCheckInfo[34-1].cGasCheckPort;
					cGaoDiYa = 1;
				}
				else if (ValveSignalInfo[j].cValSgnID == 75) //??????
				{
					//cIDTRUE = 67; //56;// 154;
                    cIDTRUE=GasConfigInfo.GasCheckInfo[75-1].cGasCheckPort;
					cGaoDiYa = 1;
				}
				else if (ValveSignalInfo[j].cValSgnID == 97)  //????????
				{
					//cIDTRUE = 78;//58;// 155; //
                    cIDTRUE=GasConfigInfo.GasCheckInfo[97-1].cGasCheckPort;
					cGaoDiYa = 1;
				}
				else
				{
                  
				  //2023.9.12 ????????????????	cIDTRUE = ValveSignalInfo[j].cValSgnID;
                  cIDTRUE=GasConfigInfo.GasCheckInfo[ValveSignalInfo[j].cValSgnID-1].cGasCheckPort;
                    
				}

 
				//	ValSigId = ValveSignalInfo[j].cValSgnID - 129;    //129???????????????
				ValSigId = cIDTRUE - 129;   //129???????????????
				if (ValSigId < 0) //??????????????????
				{
                   //2024.8.22  121-128 ??????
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
               //   //????????? ??????
                  // SewSewEV_Send(s_ValveData,5); //2023.2.26
                   
				}
				else
				{
					Line = ValSigId / 8 ; //?????
					Row = ValSigId % 8 ;  //?????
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
		SewSockAsk_Send(156, 2);  //????2??

	}
    */
}


//2022.7.5
void DoActionEV(unsigned char ID, unsigned char status)
{
	unsigned char IDTRUE ;
	u8 TempSendBuf[4] = {0};         //?????????
	int ValSigId = 0;     //??????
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

		Line = ValSigId / 8 ; //?????
		Row = ValSigId % 8 ;  //?????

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

//?????¦Ë????? 2022.7.22
unsigned char CheckSignalAction(unsigned char ID)
{
	u8 cID;
	unsigned long long SignalBits = 0x0000000000000000;   //???¦Ë??ï…???¦Ë?????
	unsigned long long a = 0x0000000000000001;
	SIGNALDATAREG SignalDataRegTemp; //2022.9.26 ???????????§Ø????????
	if (ID > 51)
	{
		cID = ID - 51;
		SignalBits |= ( a << cID ); //?????????????¦Ë??

		//?????????
		Get_ExitSignal(SignalDataRegTemp.clongdata);
		SignalDataRegTemp.longdata = (SignalDataRegTemp.longdata & SignalBits);
		if (SignalDataRegTemp.longdata != 0)
		{
          if(SewSensLevel[cID]==0)  //2024.4.18  ????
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
//2022.7.22  ?????¦Ë?????
void SignalActionID(unsigned char ID)
{
	u8 cID;
	unsigned long long TempStandard = 0x0000000000000000;   //?????????????
	unsigned long long SignalBits = 0x0000000000000000;   //???¦Ë??ï…???¦Ë?????
	unsigned long long a = 0x0000000000000001;
	//???????????§Õ????¦Ë=1??
	unsigned long long ErrID = 0x0000000000000001;
	unsigned char cDelyaTime = 0; //

	if (ID > 51)
	{
		cID = ID - 51;
		SignalBits |= ( a << cID ); //?????????????¦Ë??

		TempStandard |= ( a << cID);

		//????
		ExtSignBit = SignalBits; //??????????????

		//?????????
		Get_ExitSignal(SignalDataReg.clongdata);

		SignalDataReg.longdata = (SignalDataReg.longdata & SignalBits & CloSigErrorBit); //????? ??????????¦Ë????????????¦Å?¦Ë??
		TempStandard &= CloSigErrorBit ;//????????¦Å?¦Ë??

		//????
		ExternStandard = TempStandard;//????§Ø??¦Ë??  ??????????????
		//????????  ??=  ???? ????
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
				BackLedLevel(s_LedLevelArr[1]);    //????
			}
			//??????????
			ErrID = SignalDataReg.longdata ^ ExternStandard;
			WorkInfo.SingalErrID = ErrID; //???????????
			//??????
			SignalErrorHandle(ErrID);

#endif

		}

	}

}
*/
//??????????????
void TecSignalAction(VALVESIGNALINFO ValveSignalInfo[],u16 iAlarmDelay)
{
	u8 cID, i;
	unsigned long long TempStandard = 0x0000000000000000;   //?????????????
	unsigned long long SignalBits = 0x0000000000000000;   //???¦Ë??ï…???¦Ë?????
	unsigned long long a = 0x0000000000000001;
	//???????????§Õ????¦Ë=1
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
		if ((ValveSignalInfo[i].cValSgnType) != 0 ) //??0??????????????
		{
			if (ValveSignalInfo[i].cValSgnID != 0)   //?§Ø???
			{
				cID = ValveSignalInfo[i].cValSgnID - 51; //??¦Ë????51????¦Ë
				SignalBits |= ( a << cID ); //?????????????¦Ë??
				//?????cID????????§¹  -- ??§¹????0  ??0??????§¹
				if ( ValveSignalInfo[i].cValSgnState != 0 )
                {  
                   if(SewSensLevel[cID]==0)  //???? 2024.4.18
                   {  
					TempStandard |= ( a << cID);
                   }
                    
				}
                else
                {
                  if(SewSensLevel[cID]==1)  //???? 2024.4.18
                  {
                      TempStandard |= ( a << cID);
                   
                   } 
                
                }  

			}
		}
	}
	//????
	ExtSignBit = SignalBits; //??????????????

	if ((SewSensInfo[cID].cSens+iAlarmDelay1) != 0)
	{

		while ((SewSensInfo[cID].cSens+iAlarmDelay1)!= cDelyaTime) //2024.6.24
		{

			//?????????
			Get_ExitSignal(SignalDataReg.clongdata);

			SignalDataReg.longdata = (SignalDataReg.longdata & SignalBits & CloSigErrorBit); //????? ??????????¦Ë????????????¦Å?¦Ë??
			TempStandard &= CloSigErrorBit ;//????????¦Å?¦Ë??

			//????
			ExternStandard = TempStandard;//????§Ø??¦Ë??  ??????????????
			//????????  ??=  ???? ????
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
		//?????????
		Get_ExitSignal(SignalDataReg.clongdata);

		SignalDataReg.longdata = (SignalDataReg.longdata & SignalBits & CloSigErrorBit); //????? ??????????¦Ë????????????¦Å?¦Ë??
		TempStandard &= CloSigErrorBit ;//????????¦Å?¦Ë??

		//????
		ExternStandard = TempStandard;//????§Ø??¦Ë??  ??????????????
		//????????  ??=  ???? ????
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
			BackLedLevel(s_LedLevelArr[1]);    //????
		}
		//??????????
		ErrID = SignalDataReg.longdata ^ ExternStandard;
		WorkInfo.SingalErrID = ErrID; //???????????
		//??????
		SignalErrorHandle(ErrID);

#endif

	}
}

//????????????????
void SewTechAction(u8 StartId, u8 EndId)
{
	unsigned char i, cloopPro;

	if (StartId > EndId)
	{
		PRINTF("?????????????????||????");
		return;
	}
	//????¦Ë?0??????????StartId?????SewingStep
	if (s_InitStepState == 0)
	{
		s_SewingStep = StartId;    //??????§Õ??
        
        //2023.12.14  ??????????? 
		//2022.7.18 ???
		//???,???????????????????????
		cloopPro = 0;
//		if ((s_SewWorkState == 1) && (s_StopFlag == 1))
		{
			for (i = 0; i < 9; i++) //2022.11.24   2023.3.21   6  2025.8.19
			{
                //2025.3.13  ??????????????????
				if (((i == 0) || (i == 1)|| (i == 7))&&(s_RepeatRan[i][1]>(s_RepeatRan[i][0])))   //???????  ???  ?????
				{
					if (s_RepeatRan[i][2] != 0) //2022.8.29  ???????  ???????   ??2???????????????????
					{

						if (((s_RepeatRan[i][1]+1) == s_SewingStep) && (s_SewingStep != 0))//?§Ø?????????????????,s_Step!=0???????????
						{
							s_RepeatCnt[i]++;

							if (s_RepeatRan[i][0] != 0)
							{
								if (s_RepeatCnt[i] >= s_RepeatRan[i][2])  //2022.9.20
								{
									s_RepeatCnt[i] = 0;
                                     
                                    s_SewingStep = StartId;    //??????§Õ?? 2023.12.14
								}
								else
								{
									if (i == 1) //???????
									{
										DelayMS(SewTeoFileContext.SewTeoParam.iSlvWaitTime * 100); //???100????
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
						//???????? 2022.8.29
						if ((s_RepeatRan[i][0] == (s_SewingStep)) && (s_SewingStep > 0))
						{

							if (s_RepeatRan[i][1] > (s_SewingStep)) //????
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
				else  //   if(SewTeoFileContext.SewTeoParam.iSewType==2) //?????????2??
				{
                   if(s_RepeatRan[i][1]>(s_RepeatRan[i][0])) //2025.3.13  ??????????????????
                   {  
					if (((s_RepeatRan[i][1]+1) == s_SewingStep) && (s_SewingStep != 0))//?§Ø?????????????????,s_Step!=0???????????
					{
						s_RepeatCnt[i]++;

						if (s_RepeatRan[i][0] != 0)
						{
							if (s_RepeatCnt[i] >= s_RepeatRan[i][2])  //2022.9.20  1?¦Î?1??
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
          	s_SewingStep = StartId;    //??????§Õ??
        } 
//2203.12.14      
//=======================================        
        
	}

	if (s_SewWorkState != 3)
	{
		//??§Ù?????????
		SewStepAction(s_SewingStep);
	}

	if (s_StopFlag == 0)  //????§Ý?????????¦Ë??0 ????????§Ý??????????????????????????????????????
	{
		EndId = s_SewingStep;
		s_SewEndStep = s_SewingStep;
	}

	if (s_SewingStep == EndId)  //?§Ø????i?????
	{
		//???¦Ë???
		s_StepTecMode = NoTeching;
		s_InitStepState = 0;
		if (s_SewingStep == s_SewStepTotal) //?????????????????????????????????¦Ë??0
		{
			s_SewingStep = 0;
			s_SewStartStep = 0;  //???????§Ú????????????
			s_SewEndStep = 0;
			s_StopFlag = 1;  //???????????????¦Ë01-15????/?????????
			//2022.9.23
			s_SewResetState = 1;
			s_SewRreFinshStep = 0; //2022.9.23
			s_SewBigStep = 0; //2022.9.24
            
             s_PlateLRMStop=0; //2024.5.21  ?????????
         //    WorkInfo.cPowerWorkState=0x55;  //???» ????    ????????????¦Ë???????¦Ë
             WriteAllPowerSaveInfo();//2024.9.25    
		}
	}
	else
	{
		//2022.7.18 ???
		//???,???????????????????????
		cloopPro = 0;
		if ((s_SewWorkState == 1) && (s_StopFlag == 1))
		{
			for (i = 0; i < 9; i++) //2022.11.24   2023.3.21   6  2025.8.19  ?????????
			{
                //2025.3.13  ??????????????????
				if (((i == 0) || (i == 1)|| (i == 7))&&(s_RepeatRan[i][1]>(s_RepeatRan[i][0])))   //???????  ???  ?????
				{
					if (s_RepeatRan[i][2] != 0) //2022.8.29  ???????  ???????   ??2???????????????????
					{

						if ((s_RepeatRan[i][1] == s_SewingStep) && (s_SewingStep != 0))//?§Ø?????????????????,s_Step!=0???????????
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
									if (i == 1) //???????
									{
										DelayMS(SewTeoFileContext.SewTeoParam.iSlvWaitTime * 100); //???100????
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
						//???????? 2022.8.29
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
				else  //   if(SewTeoFileContext.SewTeoParam.iSewType==2) //?????????2??
				{
                  if(s_RepeatRan[i][1]>(s_RepeatRan[i][0])) //2025.3.13  ??????????????????
                  {                      
					if ((s_RepeatRan[i][1] == s_SewingStep) && (s_SewingStep != 0))//?§Ø?????????????????,s_Step!=0???????????
					{
						s_RepeatCnt[i]++;

						if (s_RepeatRan[i][0] != 0)
						{
							if (s_RepeatCnt[i] >= s_RepeatRan[i][2])  //2022.9.20  1?¦Î?1??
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
			//?????????????i???1
			if ((s_SewWorkState == 1) && (s_StopFlag == 1))
			{
				s_SewingStep++;
			}
			s_InitStepState = 1; // ??1??SewingStep++????????????¦Â???????????
		}
        
	}
}


//??§Ö?StepNum??
void SewStepAction(u8 StepNum)
{
	int i = 0;
	int iNum = 0;
	if (StepNum == 0)
	{
      	s_SewWorkState = 1;  //2023.9.8   
		return ;
	}
	for (i = 0; i < 4; i++)  //????¦Ë????????
	{
		iNum += (u16)SewTeoFileContext.SewTeoStats.SewTeoItem[i].cItemStepNum;
		if (s_SewingStep <= iNum)
		{
			s_SewBigStep = i;
			s_SewRreFinshStep = s_SewBigStep; //2022.10.13
			break;
		}
	}
	//?????????????????
	s_SewWorkState = 0;

	PRINTF("???????%d  ??????????:%d", s_StepTecMode, StepNum);
	SewingAction(SewTeoFileContext.SewTeoAct[StepNum - 1]);

	//????????????????????????§µ?????
	if ((s_SewWorkState != 2) && (s_SewWorkState != 3))
	{
		//?????????????????
		s_SewWorkState = 1;
		s_MotorFaultFlag = 0;  //????????
	}
	else
	{
		s_StopFlag = 0; //?????§Ý???????
		s_SewStartStep = StepNum;
		s_SewEndStep = StepNum;
       
	}
}



//??????? ---?????????????????????????
void  SewingAction(SEWTEOACT pSewTeoAct)
{
	//u8  ActCmd = 0 , RstCmd = 0 ; //?????????¦Ë???
	u8 i = 0;
	u8 tubeLRIndex = 0xFF;
	u8 tubeUDIndex = 0xFF;
	u8 tubeParallelEnabled = 0;
	u8 tubeParallelDone = 0;

	//ActCmd = Array->cActCmd ;      //??????? --???????????
	//RstCmd = Array->cResetCmd;     //??¦Ë??? --???????????
	//??????????

	//???????
	if (pSewTeoAct.cActCmd == 1)
	{
		//??????
		SewingBegin();

		// ?§Ø??????????????¦Ë
		if ( s_StepStopState == 1)
		{
			s_StepStopState = 0;
			return;  //????????????????????????
		}
	}
	else
	{
		//???????
		if (pSewTeoAct.cActCmd == 3)
		{
			s_FallStock = 1;
			s_FallStockCount = 0;
		}
    //17?????????
  		else if (pSewTeoAct.cActCmd == 17)
        {
              s_PlateLRMStop=1; //2024.5.21
        
        }  
        //18?????????
        else if(pSewTeoAct.cActCmd == 18)
        {
              s_PlateLRMStop=0; //2024.5.21
               
         }  
        //===== 1???????
		DelayMSRun( pSewTeoAct.iActDelay);    //2023.7.31
        
//2025.12.4  ??100ms???        
         // DelayMSRun(100);
		//2 ????????
//		TecValveAction(pSewTeoAct.ValveSignalInfo);
        
        
        
  //2023.9.2
 		//3 ??????????
        //2024.6.24   ???
        
	//	DelayMSRun( pSewTeoAct.iAlarmDelay); //2023.7.31       
        
        		//4 ?????????
		TecSignalAction(pSewTeoAct.ValveSignalInfo,pSewTeoAct.iAlarmDelay/10); //2024.6.24
        
        if(s_SigFaultFlag == 1 )   //????????????
        {
       			return;  //???????????????????????? 
        
         }
        
 		//2 ????????   2024.6.24
		TecValveAction(pSewTeoAct.ValveSignalInfo);
        
        WriteAllPowerSaveInfo();

		for (i = 0; i < 6; i++)
		{
			u8 motorId = 0;

			if (!IsTubeParallelCandidate(pSewTeoAct.MotorActInfo[i], &motorId))
			{
				continue;
			}

			if (motorId == TubeLRMotor)
			{
				tubeLRIndex = i;
			}
			else if (motorId == TubeUDMotor)
			{
				tubeUDIndex = i;
			}
		}

		if ((tubeLRIndex != 0xFF) && (tubeUDIndex != 0xFF))
		{
			tubeParallelEnabled = 1;
		}
		
		for(i = 0; i < 6; i++) // 2026.1.21
		{
			s16 MotorValue = 0;
			short iMotoSpeed = 0;     // ?????????? ?????
			MotorValue = pSewTeoAct.MotorActInfo[i].iMotorValue;
			// ???????????????????????????????????????????????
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
					iMotoSpeed = MotorValue * 60 / 400;  //???????? 2022.4.22
					if(iMotoSpeed < 5)
					{
						iMotoSpeed = 5;
					}
				}
			}
		}
		//??6?????????
		for (i = 0; i < 6; i++)
		{
			if (tubeParallelEnabled == 1)
			{
				if ((i == tubeLRIndex) || (i == tubeUDIndex))
				{
					if (tubeParallelDone == 0)
					{
						tubeParallelDone = 1;
						if (RunTubeParallelMotors(pSewTeoAct.MotorActInfo[tubeLRIndex], pSewTeoAct.MotorActInfo[tubeUDIndex]) != 0)
						{
							s_StepStopState = 0;
							return;
						}
					}
					if (s_StepStopState == 1)
					{
						s_StepStopState = 0;
						return;
					}
					continue;
				}
			}
			TecMotorAction(pSewTeoAct.MotorActInfo[i]);////????????? ?? ???????
			if (s_StepStopState == 1)
			{
				s_StepStopState = 0;
				return;  //0 ???? 1?? ??????????????????????????
			}
		}
        WriteAllPowerSaveInfo();  //2024.10.13 ???????§Õ????
		s_SewMotorContinuFlag = 0; //2022.10.13
		//??? 2022.6.24 ??????
		for (i = 0; i < 8; i++)
		{
			if (WorkInfo.cMotoSpeedChange[i] == 1)
			{
				if (SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed != 0)
				{
					MotorControl_SetParam(i, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed)); //????????????
					MotorControl_WaitWhileActive(i);
                    //2025.3.15 ??????????
 					MotorControl_SetParam(i, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotZeroSpeed)); //????????????
					MotorControl_WaitWhileActive(i);                   
                    
				}
				WorkInfo.cMotoSpeedChange[i] = 0;
			}
		}
        
		//????????
		Delayms(500);
		//??????????
//2023.9.2		DelayMSRun( pSewTeoAct.iAlarmDelay); //2023.7.31

		// ?§Ø??????????????¦Ë
		if (s_StepStopState == 1)
		{
			s_StepStopState = 0;
			return;  //????????????????????????
		}

		//?????????
//2023.9.2		TecSignalAction(pSewTeoAct.ValveSignalInfo);

		//?????????
		if (pSewTeoAct.cActCmd == 4)
		{
			s_FallStock = 0;
			//0 -?? 1-??   76-51  0  ???  2024.4.19
			if (((SewSensInfo[25].cEnable&0X0F) == 0) && (WorkInfo.cSewCurrMode == 0)) //2022.9.4  WorkInfo.cSewCurrMode  =0 ????  =1  ??????
			{
				if (s_FallStockCount < SewSensInfo[25].cSens) //
				{
					s_FallStockCount = 0;
					//?????????
					//2022.8.15            SignalActionID(76);
					//

					//          		//0 -?? 1-??   76-51  0  ???
					//                  if (SewSensInfo[25].cEnable == 0)
					//                  {
					if ( s_StepStopState == 0)
					{
						s_SewWorkState = 3;
						s_SpecialAlarmType = 1; // 2022.8.31 ??????

						BackLedLevel(s_LedLevelArr[1]);    //????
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


//??????
void  SewingBegin(void)
{
	//static int32_t PlatePos;
	//MotorControl_CmdGoTo(SewPlateMotor, FIRSTNEEDLEPOS);
	//MotorControl_WaitWhileActive(SewPlateMotor);  //????????

	s_SewNeedleCount = 0;
	WorkInfo.cSewNNum = 0;

	Get_Encoder_Single(SewPlateMotor);//?????????

	//2022.11.24
	if (SewTeoFileContext.SewTeoParam.iSewType == 2) //?????????2??
	{
		if (s_RepeatCnt[5] == 0)
		{
			//??1?¦Ç?
			if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 0) //???
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//????????

				//??????????????
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;   2025.10.7
				//??????????????

			//	PulseNum = (180 * RATIOS * SewCLK) / 360;//2022.4.21//(360 * RATIOS * 400 * SewTeoFileContext.SewTeoParam.iSewAddNdl / MachineNeedleNum + 180 * RATIOS * 400) / 360;
			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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
			else if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 1) //????
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//????????
				//??????????????
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 4 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
                
 			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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
			else if (SewTeoFileContext.SewTeoParam.iSewFirstMode == 2) //???  ?????
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos + (SewCLK * RATIOS / BasicInfo.iPinCaseAmount);; //???????? //2023.5.8
				//??????????????
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 4 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
                
 			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//????????
				//??????????????
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
				//??????????????
			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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
			//??2?¦Ç?
			if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 0) //???
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//????????
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
                
 			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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
			else if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 1) //????
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//????????
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 4 ;
 			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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
			else if (SewTeoFileContext.SewTeoParam.iSewSecondMode == 2) //???  ?????
			{
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos + (SewCLK * RATIOS / BasicInfo.iPinCaseAmount); //????????  2023.5.14
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 4 ;
 			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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
				SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//????????
				SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
 			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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
      if (SewTeoFileContext.SewTeoParam.iSewType == 1) //?????????2??  2023.12.13
      {
        s_SewRunCount = 2; //2022.11.24  2??
      }
      else
      {
        s_SewRunCount = 0; //2022.11.24
      }  
		SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//????????

		//??????????????
		SewingNeedleNum = BasicInfo.iPinCaseAmount / 2 ;//+ SewTeoFileContext.SewTeoParam.iSewAddNdl;
		//??????????????
			    //2025.10.7 ?????? ?? ?????
                //2025.10.7 ????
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

	if (SewTeoFileContext.SewTeoParam.iSewNdlWid > 10) //????  2022.9.7
	{
		PulseNumAfter = SewTeoFileContext.SewTeoParam.iSewAfterNdl * SewCLK * RATIOS / BasicInfo.iPinCaseAmount;
	}
	else
	{
		PulseNumAfter = SewTeoFileContext.SewTeoParam.iSewAfterNdl * SewCLK * RATIOS * SewTeoFileContext.SewTeoParam.iSewNdlWid / (10 * BasicInfo.iPinCaseAmount);
	}
	/*  2022.9.7
	if (SewTeoFileContext.SewTeoParam.iSewNdlWid == 0) //????
	{
		PulseNumAfter = SewTeoFileContext.SewTeoParam.iSewAfterNdl * 200 * RATIOS / (BasicInfo.iPinCaseAmount);
	}
	else
	{
		PulseNumAfter = SewTeoFileContext.SewTeoParam.iSewAfterNdl * 400 * RATIOS / BasicInfo.iPinCaseAmount;
	}
	    */
	/*
	//????????????? <  ??????????  ?????¦Ä????
	if (s_SewNeedleCount < SewTeoFileContext.SewTeoParam.iSewFrontNdl)
	{
		s_SewingMode = BeforeSewing; //??????¦Ë  ???  ??????
		MotorControl_CmdRun(SewingMotor, FORWARD, BeforeAfterSpd);
	}
	//???????????????§Ù???
	else
	{
		s_SewingMode = IsSewing; //??????¦Ë  ??? ???ing???
		MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
	}
	*/
	s_SewingMode = IsSewing; //??????¦Ë  ??? ???ing???
	WorkInfo.cSewNNumSpeed = 0;
    s_CheckStatePro=0; //2023.6.17 ???????????§¹??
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
    
    iSewSingCheck=0; // ????????????? 2025.8.9
    iSewSingSpeed=BeforeAfterSpd; // ????????			
                            
	//MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd);
    //2024.9.24
    s_QueryMotorID = SewPlateMotor; 
	Powerstep01_1_WaitReach(SewPlateMotor); //????????¦Ë
}


//?????????¦Ë
/*
void SewBasResetAction(void)
{
	//????????§Ö??????¦Ë????
	s_SewBigStep = 4;
	u8 cStepNum = SewTeoFileContext.SewTeoStats.SewTeoItem[s_SewBigStep].cItemStepNum;

	if (s_SewWorkState != 3)		//???¨¿??????,????????
	{
		SewResetStepAction(s_SewResetStep, 0);  //??§Ø?????¦Ë?????
	}
	if (s_SewWorkState == 1)	//???????????????
	{
		s_SewResetStep++;
	}

	if (s_SewResetStep > cStepNum) //?????????????????????????????????¦Ë??0
	{
		s_StepTecMode = NoTeching;
		s_SewRreFinshStep = s_SewBigStep; //2022.9.23
		s_SewBigStep = 0;
		s_SewResetStep = 0;
		s_SewingStep = 0;
		s_SewWorkState = 1;
		s_SewResetState = 1;  //?????????¦Ë????????
		s_SewStartStep = 0;
		s_SewEndStep = 0; //2022.8.3
		s_StopFlag = 1;  //2022.9.17  ??????
        
        s_SewingMode = NoSewing; //2023.6.18
        
        s_PowerResetState=1; //2023.7.18 ??§Û???????¦Ë?????????????

	}
}
*/
void SewBasResetAction(u8 StartId, u8 EndId)  //2023.12.9  ??????¦Ë???????
{

    
	//????????§Ö??????¦Ë????
	s_SewBigStep = 4;
	u8 cStepNum = SewTeoFileContext.SewTeoStats.SewTeoItem[s_SewBigStep].cItemStepNum;
      
 	if (s_InitStepState == 0)
	{
		s_SewResetStep = StartId;    //??????§Õ??
	}
	if (s_SewWorkState != 3)
	{
		SewResetStepAction(s_SewResetStep, 0);  //??§Ø?????¦Ë?????
	}
	if (s_StopFlag == 0)  //????§Ý?????????¦Ë??0 .????§Ý?????????????????????????¦Ë?????????????
	{
		EndId = s_SewResetStep;//2022.8.9 s_SewResetEndStep;
		s_SewResetEndStep = EndId; //
	}   

    
  /*  
	if (s_SewWorkState != 3)		//???¨¿??????,????????
	{
		SewResetStepAction(s_SewResetStep, 0);  //??§Ø?????¦Ë?????
	}
	if (s_SewWorkState == 1)	//???????????????
	{
		s_SewResetStep++;
	}   
	if (s_SewResetStep > cStepNum) //?????????????????????????????????¦Ë??0
	{
		s_StepTecMode = NoTeching;
		s_SewRreFinshStep = s_SewBigStep; //2022.9.23
		s_SewBigStep = 0;
		s_SewResetStep = 0;
		s_SewingStep = 0;
		s_SewWorkState = 1;
		s_SewResetState = 1;  //?????????¦Ë????????
		s_SewStartStep = 0;
		s_SewEndStep = 0; //2022.8.3
		s_StopFlag = 1;  //2022.9.17  ??????
        
        s_SewingMode = NoSewing; //2023.6.18
        
        s_PowerResetState=1; //2023.7.18 ??§Û???????¦Ë?????????????

	}
    */
	if (s_SewResetStep == EndId)  //??????? ???  ????????????????
	{
		s_StepTecMode = NoTeching;
		s_InitStepState = 0;
		if (s_SewResetStep == cStepNum) //  ?????????????????????????????????¦Ë??0
		{
			if (s_SewWorkState == 1)
			{


				s_SewResetStep = 0;
				s_SewResetStartStep = 0;  //???????§Ú????????????
				s_SewResetEndStep = 0;
				s_SewRreFinshStep = s_SewBigStep; //2022.9.23
				s_SewBigStep = 0;
				s_StopFlag = 1;   //?????????????????????/?????????

				s_SewStartStep = 0;
				s_SewEndStep = 0; //2022.8.3

				s_SewResetState = 1;  //?????????¦Ë????????      2022.9.23
                
                 s_SewingMode = NoSewing; //2023.6.18
                 //2023.7.31
                 s_SewWorkState = 1;
                 s_PowerResetState=1; //2023.7.18 ??§Û???????¦Ë?????????????  2024.2.17 
                 
                 s_PlateLRMStop=0; //2024.5.21  ?????????
                 

			}
		}
	}
	else
	{
		//??§Ñ??????????????+1
		if (s_SewResetStep == cStepNum) //?????????????????????????????????¦Ë??0
		{
			if (s_SewWorkState == 1)
			{

                    s_StepTecMode = NoTeching;
                    s_SewResetStep = 0;
                    s_SewResetStartStep = 0;  //???????§Ú????????????
                    s_SewResetEndStep = 0;
                    s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                    s_SewBigStep = 0;
                    s_StopFlag = 1;   //?????????????????????/?????????

                    s_SewStartStep = 0;
                    s_SewEndStep = 0; //2022.8.3

                    s_SewResetState = 1;  //?????????¦Ë????????      2022.9.23
                    
                    s_SewingMode = NoSewing; //2023.6.18
                    
                     //2023.7.31
                    s_SewWorkState = 1;
                    
                    s_PowerResetState=1; //2023.7.18 ??§Û???????¦Ë?????????????

			}
		}
		else
		{
			if ((s_SewWorkState == 1) && (s_StopFlag == 1))
			{
				s_SewResetStep++;
			}
			s_InitStepState = 1; // ??1??s_SewResetStep++????????????¦Â???????????
		}
	}    
}

//?????¦Ë???? ( 01-15)
void SewResetAction(u8 StartId, u8 EndId)
{
	if (s_ResetID < 1)  // 2022.9.17  1??????¦Ë???????????    2
	{
		return;
	}

	s_SewBigStep = s_ResetID + 3;//s_ResetID ?????¦ËID?? 0,?????¦Ë 1.??????¦Ë2.?????¦Ë   //2022.6.25 +3 ??+4
	s_SewResetStepTotal = SewTeoFileContext.SewTeoStats.SewTeoItem[s_SewBigStep].cItemStepNum; //????????§Ö??????¦Ë????

	if (s_InitStepState == 0)
	{
		s_SewResetStep = StartId;    //??????§Õ??
	}
	if (s_SewWorkState != 3)
	{
		SewResetStepAction(s_SewResetStep, 1);  //??§Ø?????¦Ë?????
	}
	if (s_StopFlag == 0)  //????§Ý?????????¦Ë??0 .????§Ý?????????????????????????¦Ë?????????????
	{
		EndId = s_SewResetStep;//2022.8.9 s_SewResetEndStep;
		s_SewResetEndStep = EndId; //
	}
	if (s_SewResetStep == EndId)  //??????? ???  ????????????????
	{
		s_StepTecMode = NoTeching;
		s_InitStepState = 0;
		if (s_SewResetStep == s_SewResetStepTotal) //  ?????????????????????????????????¦Ë??0
		{
			if (s_SewWorkState == 1)
			{
              if(s_SewBigStep>=24) //§µ? 2023.7.17
              {
                    s_StepTecMode = NoTeching;
                    s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                    //2022.9.23  s_SewResetState==1,??????§Ù?????
                    if ((s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
                    {
                        s_SewResetState = 1;  //?????????¦Ë????????

                    }
                   if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
                   {
                     //????§Õ??????????¦Á???
                     s_SewResetState = 1;  //?????????¦Ë????????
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
				s_SewResetStartStep = 0;  //???????§Ú????????????
				s_SewResetEndStep = 0;
				s_SewRreFinshStep = s_SewBigStep; //2022.9.23
				s_SewBigStep = 0;
				s_StopFlag = 1;   //?????????????????????/?????????

				s_SewStartStep = 0;
				s_SewEndStep = 0; //2022.8.3

				s_SewResetState = 1;  //?????????¦Ë????????      2022.9.23
                
                 s_SewingMode = NoSewing; //2023.6.18
                 //2023.7.31
                 s_SewWorkState = 1;
                 
                 s_PlateLRMStop=0; //2024.5.21  ?????????
              }

			}
		}
	}
	else
	{
		//??§Ñ??????????????+1
		if (s_SewResetStep == s_SewResetStepTotal) //?????????????????????????????????¦Ë??0
		{
			if (s_SewWorkState == 1)
			{
                if(s_SewBigStep>=24) //§µ?  2023.7.17
                {
                        s_StepTecMode = NoTeching;
                        s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                        //2022.9.23  s_SewResetState==1,??????§Ù?????
                        if ((s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
                        {
                            s_SewResetState = 1;  //?????????¦Ë????????

                        }
                       if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
                       {
                         //????§Õ??????????¦Á???
                         s_SewResetState = 1;  //?????????¦Ë????????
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
                    s_SewResetStartStep = 0;  //???????§Ú????????????
                    s_SewResetEndStep = 0;
                    s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                    s_SewBigStep = 0;
                    s_StopFlag = 1;   //?????????????????????/?????????

                    s_SewStartStep = 0;
                    s_SewEndStep = 0; //2022.8.3

                    s_SewResetState = 1;  //?????????¦Ë????????      2022.9.23
                    
                    s_SewingMode = NoSewing; //2023.6.18
                    
                     //2023.7.31
                    s_SewWorkState = 1;
                    
                    s_PlateLRMStop=0; //2024.5.21  ?????????                   
                    
                }
			}
		}
		else
		{
			if ((s_SewWorkState == 1) && (s_StopFlag == 1))
			{
				s_SewResetStep++;
			}
			s_InitStepState = 1; // ??1??s_SewResetStep++????????????¦Â???????????
		}
	}
}


//???§µ????? ( 24-35)   38 39 ?????????????
void SewCheckAction(u8 StartId, u8 EndId) //(u8 cSewBigStep)
{
 	if (s_ResetID < 1)  // 2022.9.17  1??????¦Ë???????????    2
	{
		return;
	}

	s_SewBigStep = s_ResetID;// + 3;//s_ResetID ?????¦ËID?? 0,?????¦Ë 1.??????¦Ë2.?????¦Ë   //2022.6.25 +3 ??+4
	s_SewResetStepTotal = SewTeoFileContext.SewTeoStats.SewTeoItem[s_SewBigStep].cItemStepNum; //????????§Ö??????¦Ë????

	if (s_InitStepState == 0)
	{
		s_SewResetStep = StartId;    //??????§Õ??
	}
	if (s_SewWorkState != 3)
	{
		SewResetStepAction(s_SewResetStep, 1);  //??§Ø?????¦Ë?????
	}
	if (s_StopFlag == 0)  //????§Ý?????????¦Ë??0 .????§Ý?????????????????????????¦Ë?????????????
	{
		EndId = s_SewResetStep;//2022.8.9 s_SewResetEndStep;
		s_SewResetEndStep = EndId; //
	}
	if (s_SewResetStep == EndId)  //??????? ???  ????????????????
	{
		s_StepTecMode = NoTeching;
		s_InitStepState = 0;
		if (s_SewResetStep == s_SewResetStepTotal) //  ?????????????????????????????????¦Ë??0
		{
			if (s_SewWorkState == 1)
			{
                            if(s_SewBigStep>=24) //§µ? 2023.7.17
                            {
                                  s_StepTecMode = NoTeching;
                                  s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                                  //2022.9.23  s_SewResetState==1,??????§Ù?????  2024.1.26  (s_SewBigStep == 24) ||  2024.3.21
                                  if ((s_SewBigStep == 24) || (s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
                                  {
                                      s_SewResetState = 1;  //?????????¦Ë????????

                                  }
                                 if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
                                 {
                                   //????§Õ??????????¦Á???
                                   s_SewResetState = 1;  //?????????¦Ë????????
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
                                              s_SewResetStartStep = 0;  //???????§Ú????????????
                                              s_SewResetEndStep = 0;
                                              s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                                              s_SewBigStep = 0;
                                              s_StopFlag = 1;   //?????????????????????/?????????

                                              s_SewStartStep = 0;
                                              s_SewEndStep = 0; //2022.8.3

                                              s_SewResetState = 1;  //?????????¦Ë????????      2022.9.23
                              
                                              s_SewingMode = NoSewing; //2023.6.18
                                                //2023.7.31
                                                 s_SewWorkState = 1;
                            }

			}
		}
	}
	else
	{
		//??§Ñ??????????????+1
		if (s_SewResetStep == s_SewResetStepTotal) //?????????????????????????????????¦Ë??0
		{
			if (s_SewWorkState == 1)
			{
                            if(s_SewBigStep>=24) //§µ?  2023.7.17
                            {
                                    s_StepTecMode = NoTeching;
                                    s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                                    //2022.9.23  s_SewResetState==1,??????§Ù?????  2024.1.26   (s_SewBigStep == 24) ||  2024.3.21
                                    if ( (s_SewBigStep == 24) ||(s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
                                    {
                                        s_SewResetState = 1;  //?????????¦Ë????????

                                    }
                                   if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
                                   {
                                     //????§Õ??????????¦Á???
                                     s_SewResetState = 1;  //?????????¦Ë????????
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
                                s_SewResetStartStep = 0;  //???????§Ú????????????
                                s_SewResetEndStep = 0;
                                s_SewRreFinshStep = s_SewBigStep; //2022.9.23
                                s_SewBigStep = 0;
                                s_StopFlag = 1;   //?????????????????????/?????????

                                s_SewStartStep = 0;
                                s_SewEndStep = 0; //2022.8.3

                                s_SewResetState = 1;  //?????????¦Ë????????      2022.9.23
                                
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
			s_InitStepState = 1; // ??1??s_SewResetStep++????????????¦Â???????????
		}
	} 
  
  
  
  /*
	//????????§Ö??????¦Ë????
	s_SewBigStep = cSewBigStep;
	u8 cStepNum = SewTeoFileContext.SewTeoStats.SewTeoItem[cSewBigStep].cItemStepNum;

	if (s_SewWorkState != 3)		//???¨¿??????,????????
	{
		SewResetStepAction(s_SewResetStep, 1);  //??§Ø?????¦Ë?????
	}
	if (s_SewWorkState == 1)	//???????????????
	{
		s_SewResetStep++;
	}

	if (s_SewResetStep > cStepNum) //?????????????????????????????????¦Ë??0
	{
		s_StepTecMode = NoTeching;
		s_SewRreFinshStep = s_SewBigStep; //2022.9.23
		//2022.9.23  s_SewResetState==1,??????§Ù?????
		if ((s_SewBigStep == 25) || (s_SewBigStep == 27) || (s_SewBigStep == 29) || (s_SewBigStep == 31) || (s_SewBigStep == 33) || (s_SewBigStep == 35) || (s_SewBigStep == 37))
		{
			s_SewResetState = 1;  //?????????¦Ë????????

		}
       if((s_SewBigStep==38)||(s_SewBigStep==39)) //2023.6.17
       {
         //????§Õ??????????¦Á???
         s_SewResetState = 1;  //?????????¦Ë????????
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


//??§Ù????¦Ë01-15???????¦Ë??StepNum??
void SewResetStepAction(u8 StepNum, u8 cMode)
{
  //2023.9.8 
  
  	if (StepNum == 0)  
	{
      	s_SewWorkState = 1;  //2023.9.8   
		return ;
	}
    
	//?????????????????
	s_SewWorkState = 0;

	PRINTF("???????%d  ???????????:%d-%d", s_StepTecMode, s_SewBigStep, StepNum);
	if (cMode == 0)
	{
		SewingReset(SewTeoFileContext.SewBasReset[StepNum - 1]);
	}
	else
	{
		SewingReset(SewTeoFileContext.SewReset[StepNum - 1]);
	}

	//?????????????????????????????§µ?????
	if ((s_SewWorkState != 3) && (s_SewWorkState != 2))
	{
		//?????????????????
		s_SewWorkState = 1;
		s_MotorFaultFlag = 0;  //????????
	}
    //2024.2.17
    else
    {
  		s_StopFlag = 0; //?????§Ý???????

    }  
}

//?????????¦Ë???? ---?????????????????????????
void  SewingReset(SEWRESET pSewReset)
{
	u8 i = 0;

    

//============================    
	//??????????
	DelayMS( pSewReset.iActDelay);
	//????????
//2024.6.24	TecValveAction(pSewReset.ValveSignalInfo);
    
    
 	//??????????
//2024.6.24	DelayMS( pSewReset.iAlarmDelay);     //2023.9.2
	//?????????
	TecSignalAction(pSewReset.ValveSignalInfo,pSewReset.iAlarmDelay/10);   //2023.9.2
     if(s_SigFaultFlag == 1 )   //????????????
    {
        return;  //???????????????????????? 
    
     }
     
	//????????   2024.6.24
	TecValveAction(pSewReset.ValveSignalInfo);
         
    WriteAllPowerSaveInfo();   
	//??6?????????
	for (i = 0; i < 6; i++)
	{
		TecMotorAction(pSewReset.MotorActInfo[i]);
		if ( s_StepStopState == 1)
		{
			s_StepStopState = 0;
			return;  //????????????????????????
		}
	}
	s_SewMotorContinuFlag = 0; //2022.10.13
	// ??????
	for (i = 0; i < 8; i++)
	{
		if (WorkInfo.cMotoSpeedChange[i] == 1)
		{
          
			if (SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed != 0)
			{
				MotorControl_SetParam(i, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed)); //????????????
				MotorControl_WaitWhileActive(i);
                
                     //2025.3.15 ??????????
 				MotorControl_SetParam(i, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotZeroSpeed)); //????????????
				MotorControl_WaitWhileActive(i);                    
			}
			WorkInfo.cMotoSpeedChange[i] = 0;
		}
	}

    
    
	//????????
	Delayms(500);
	//??????????
//2023.9.2	DelayMS( pSewReset.iAlarmDelay);

	// ?§Ø??????????????¦Ë
	if ( s_StepStopState == 1)
	{
		s_StepStopState = 0;
		return;  //????????????????????????
	}

	//?????????
//2023.9.2	TecSignalAction(pSewReset.ValveSignalInfo);
}


/*
00H ?·Ú??  01
01H-0FH     ?????
10H-11H     ???????    400H,??¦Ë???????????????????????
12H-1FH     ???    14???
20H-85H     ???????    51??????????????2????????????
86H-9FH     ???    26?????
A0H-22FH    ???????  ????????????32???
230H-???¦Â ??????  ??????128?????
*/

//?????????????????
void ReadToeFileContext(void)
{
	int i = 0;

	//????????§Ó???
	memset((void *)(&SewTeoFileContext), 0, sizeof(SEWTEOFILECONTEXT));

	ReadToeFileHead();//???????????

	ReadToeParam();//?????????????

	ReadToeSta();//???????????

	if (SewTeoFileContext.cVersion == 4)
	{
		GetSewTeoItemLen(SewTeoFileContext.SewTeoStats, SewTeoFileContext.iStepItemLenArr);//???????????????§³
	}

	ReadToeAction();//?????????????

	ReadToeBasReset();//?????????????¦Ë??????

	ReadToeReset(5);//?????????¦Ë??????


	//????????????
	s_SewStepTotal = 0;
	for (i = 0; i < 4; i++)
	{
		s_SewStepTotal += (u16)SewTeoFileContext.SewTeoStats.SewTeoItem[i].cItemStepNum;
	}

	// ???????2022.7.16
	GetRepeatRange();
}

//???????????
void ReadToeFileHead(void)
{
	int i = 0;
	u8 bTempContext[32] = {0};

	DB_FlashReadUserData(SewToeFileHeadAddr, bTempContext, sizeof(bTempContext));

	//?·Ú??
	SewTeoFileContext.cVersion = bTempContext[i];
	i++;

	//?????
	memcpy(SewTeoFileContext.cFileName, &bTempContext[i], 15);
	i += 15;

	//??????? 10H-11H
	SewTeoFileContext.iActAddr = bytes2IntegerA(bTempContext + 0x10);
	//???????? 12H13H
	SewTeoFileContext.iActLength = bytes2IntegerA(bTempContext + 0x12);
	//??????????	??????????????????? - ????·Ú??§¹ 14H15H16H17H
	SewTeoFileContext.lngActNameAddr = bytes2UnIntegerA(bTempContext + 0x14);

	//???  14???    12H-1FH
	//PrintToeFileHead();

}

//??????????????
//void PrintToeFileHead(void)
//{
//  PRINTF("================???????????================\n");
//  PRINTF("?·Ú??:%d\n \
//          ?????:%s\n \
//          ???????:%d\n",
//          SewTeoFileContext.cVersion,
//          SewTeoFileContext.cFileName,
//          SewTeoFileContext.iActAddr);
//}

//?????????????
void ReadToeParam(void)
{
	int i = 0, k = 0;
	u8 bTempContext[512] = {0};

	DB_FlashReadUserData(SewToeFileParamAddr, bTempContext, sizeof(bTempContext));

	SewTeoFileContext.SewTeoParam.iSewType = bytes2IntegerA(bTempContext + i); // ???????
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewAddNdl = bytes2IntegerA(bTempContext + i); // ???????????
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd = bytes2IntegerA(bTempContext + i); // ?????????
	i += 2;
	SewTeoFileContext.SewTeoParam.iSuctionType = bytes2IntegerA(bTempContext + i); // ????????
	i += 2;
	SewTeoFileContext.SewTeoParam.iParamFive = bytes2IntegerA(bTempContext + i); // ????5  ??????????
	i += 2;
	SewTeoFileContext.SewTeoParam.iParamSix = bytes2IntegerA(bTempContext + i); // ????6  ?????????¦Ë??
	i += 2;
	SewTeoFileContext.SewTeoParam.iParamEight = bytes2IntegerA(bTempContext + i); // ????8 ?????????¦Ë??
	i += 2;
	SewTeoFileContext.SewTeoParam. iPrsPlateNum = bytes2IntegerA(bTempContext + i); //   ?????ŽD?????  2022.8.29
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewTeoPrsNum = bytes2IntegerA(bTempContext + i); // ?????????
	i += 2;

	//???????8?? -400??400 ???¦Ë1????????
	for (k = 0 ; k < 8 ; k++ )
	{
		SewTeoFileContext.SewTeoParam.iSewDprStep[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("???????%d??:%d\n",k,SewTeoFileContext.SewTeoParam.iSewDprStep[k]);
	}

	SewTeoFileContext.SewTeoParam.iSlvWaitTime = bytes2IntegerA(bTempContext + i); // ???????????  
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvTiltPos = bytes2IntegerA(bTempContext + i); // ???????§Ò¦Ë??    ??????????1
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvIOPos = bytes2IntegerA(bTempContext + i); //?????????¦Ë??      ????¦Ë??  ??????????1
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvTiltMode = bytes2IntegerA(bTempContext + i); //  ???????§Ò??	0????? 1?????
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvSwingMode = bytes2IntegerA(bTempContext + i); //??????????	0????? 1?????
	i += 2;
	SewTeoFileContext.SewTeoParam.iSlvSwingNum = bytes2IntegerA(bTempContext + i); //????????????	0??8   f
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewFrontNdl = bytes2IntegerA(bTempContext + i); //???????????
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewAfterNdl = bytes2IntegerA(bTempContext + i); //???????????
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewTurnNum = bytes2IntegerA(bTempContext + i); //??????????   f
	i += 2;
	SewTeoFileContext.SewTeoParam.iSwingMovePos = bytes2IntegerA(bTempContext + i); //???????¦Ë??
	i += 2;


	for (k = 0 ; k < 8 ; k++ ) //??????¦Ë??8??
	{
		SewTeoFileContext.SewTeoParam.iTongsTurnPos[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("??????¦Ë??%d??:%d\n",k,SewTeoFileContext.SewTeoParam.iTongsTurnPos[k]);
	}
	for (k = 0 ; k < 8 ; k++ ) //????????¦Ë??8??
	{
		SewTeoFileContext.SewTeoParam.iSlvSwingPos[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("????????¦Ë??%d??:%d\n",k,SewTeoFileContext.SewTeoParam.iSlvSwingPos[k]);
	}
	for (k = 0 ; k < 8 ; k++ ) //????????¦Ë??8??
	{
		SewTeoFileContext.SewTeoParam.iSlvStickPos[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("????????¦Ë??%d??:%d\n",k,SewTeoFileContext.SewTeoParam.iSlvStickPos[k]);
	}
	SewTeoFileContext.SewTeoParam.iSewCutNum = bytes2IntegerA(bTempContext + i);   //??????????	0~99
	i += 2;     //??????????  21.1.9
	SewTeoFileContext.SewTeoParam.iSewRollNum = bytes2IntegerA(bTempContext + i);    //  ?????????	0~99   f
	i += 2;       //?????????
	SewTeoFileContext.SewTeoParam.iSewingAdjMode = bytes2IntegerA(bTempContext + i); // ?????§µ???	0????   1????
	i += 2;     //01.?????§µ???
	SewTeoFileContext.SewTeoParam.iSewDecSpeed = bytes2IntegerA(bTempContext + i); //?????????????	-400~+400
	i += 2;       //02.?????????????
	SewTeoFileContext.SewTeoParam.iSewMotGearsNum = bytes2IntegerA(bTempContext + i); //
	i += 2;    //03.????????????
	SewTeoFileContext.SewTeoParam.iSlvGearsNum = bytes2IntegerA(bTempContext + i);
	i += 2;     //04.????????????
	SewTeoFileContext.SewTeoParam.iSewNdlWid = bytes2IntegerA(bTempContext + i);  //????????????	0~99 ??10???????
	i += 2;     //05.????????????--??10???????
	SewTeoFileContext.SewTeoParam.iSewFirst0Pos = bytes2IntegerA(bTempContext + i); //?????1??0¦Ë??	0~999

	iSewFirst0Pos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos; //2022.11.25

	i += 2;        //06.?????1??0¦Ë??
	//07.??????????1¦Ë??
	//08.??????????2¦Ë??
	//09.??????????3¦Ë??
	//10.??????????4¦Ë??
	//11.??????????5¦Ë??
	//12.?????????6¦Ë??
	//13.?????????7¦Ë??
	//14.??????¡¤???8¦Ë??
	//15.????????¦Ë9¦Ë??

	for (k = 0; k < 9; k++)
	{
		SewTeoFileContext.SewTeoParam.iSwingGetPos[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
		//PRINTF("??????????%d¦Ë??:%d\n",k,SewTeoFileContext.SewTeoParam.iSwingGetPos[k]);
	}
	//memcpy(&SewTeoFileContext.SewTeoParam.iSwingGetPos[0], iTempSave, 9 * 2);

	SewTeoFileContext.SewTeoParam.iSewStopAdj = bytes2IntegerA(bTempContext + i);
	i += 2;   //16.??????????????--??10???????
	SewTeoFileContext.SewTeoParam.iSewStopErr = bytes2IntegerA(bTempContext + i);
	i += 2;   //17.?????????????--??10???????
	SewTeoFileContext.SewTeoParam.iSwingLRPos10 = bytes2IntegerA(bTempContext + i);
	i += 2;     //18.???????????10¦Ë??
	SewTeoFileContext.SewTeoParam.iNdlAdj = bytes2IntegerA(bTempContext + i);
	i += 2;      //19.??????????????--??10???????
	SewTeoFileContext.SewTeoParam.iSewActFast = bytes2IntegerA(bTempContext + i);
	i += 2;       //20.?????????????
	SewTeoFileContext.SewTeoParam.iSewFirstNdl = bytes2IntegerA(bTempContext + i);
	i += 2;     //????????
	SewTeoFileContext.SewTeoParam.iSewLastNdl = bytes2IntegerA(bTempContext + i);
	i += 2;    //?????????
	SewTeoFileContext.SewTeoParam.iSwingUDDis = bytes2IntegerA(bTempContext + i);
	i += 2;     //???????????
	SewTeoFileContext.SewTeoParam.iSlvUDDis = bytes2IntegerA(bTempContext + i);
	i += 2;       //???????????
	SewTeoFileContext.SewTeoParam.iCapMotDis180 = bytes2IntegerA(bTempContext + i);
	i += 2;       //????????????
	SewTeoFileContext.SewTeoParam.iCapMotDis0 = bytes2IntegerA(bTempContext + i);
	i += 2;       //????????????
	for (k = 0 ; k < 9 ; k++ ) //???????9??  ???????????
	{
		SewTeoFileContext.SewTeoParam.iMotorRange[k] = bytes2IntegerA(bTempContext + i);
		i += 2;
	}
	for (k = 0 ; k < 9 ; k++ ) //??????????????????9??  ???????????????????????   ???¦Æ? 2022.04.20
	{
		SewTeoFileContext.SewTeoParam.SewMotSpeed[k].iMotRunSpeed = bytes2IntegerA(bTempContext + i);
		i += 2;
		SewTeoFileContext.SewTeoParam.SewMotSpeed[k].iMotZeroSpeed = bytes2IntegerA(bTempContext + i);
		i += 2;
	}
	SewTeoFileContext.SewTeoParam.iSewNRange = bytes2IntegerA(bTempContext + i);
	i += 2;       //?????n??¦¶
	SewTeoFileContext.SewTeoParam.iSewNNum = bytes2IntegerA(bTempContext + i);
	i += 2;       //?????n?????
	//22.8.20
	SewTeoFileContext.SewTeoParam.iPosiHeelStopPos = bytes2Short(bTempContext + i);//?????????????¦Ë??
	i += 2;
	SewTeoFileContext.SewTeoParam.iNegHeelStopPos = bytes2Short(bTempContext + i);//?????????????¦Ë??
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewDropSckBlowTime = bytes2Short(bTempContext + i);//????????????
	i += 2;
	SewTeoFileContext.SewTeoParam.iSewCatchSckDoorPos = bytes2Short(bTempContext + i);//????????????
	i += 2;
	SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd1 = bytes2Short(bTempContext + i);//?????????????1
	i += 2;
	SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd2 = bytes2Short(bTempContext + i);//?????????????2
	i += 2;
	SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd3 = bytes2Short(bTempContext + i);//?????????????3
	i += 2;
	SewTeoFileContext.SewTeoParam.iGrabArmsMotorSpd4 = bytes2Short(bTempContext + i);//?????????????4
	i += 2;
	SewTeoFileContext.SewTeoParam.iDropSockTime = bytes2Short(bTempContext + i);//?????????
	i += 2; //2022.11.25
	//22.10.26
	SewTeoFileContext.SewTeoParam.iSewFirstMode = bytes2Short(bTempContext + i);
	i += 2;       //??????¦Ç????
	SewTeoFileContext.SewTeoParam.iStichFirstNum = bytes2Short(bTempContext + i);
	i += 2;       //?????????????
	SewTeoFileContext.SewTeoParam.iSewSecondMode = bytes2Short(bTempContext + i);
	i += 2;       //??????¦Ç????
	SewTeoFileContext.SewTeoParam.iStichSecondNum = bytes2Short(bTempContext + i);
	i += 2;       //?????????????

	//???????????????????§Ö???
	//????????????????????§Ö???
	//????????????????????§Ö???
	//????????????????????§Ö???
	//????????????????????§Ö???
	//????????????????????§Ö???
	//???????????????????§Ö???
	//??????????????????§Ö???
	//????????????????????§Ö???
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

//????????????
//void PrintToeParam(void)
//{
//  PRINTF("================?????????================\n");
//  PRINTF(" \
//                        ???????:%d\r\n \
//                        ???????????:%d\r\n \
//                        ?????????:%d\r\n \
//                        ????????:%d\r\n \
//                        ????5:%d\r\n \
//                        ????6:%d\r\n \
//                        ?????ŽD?????:%d\r\n \
//                        ????8:%d\r\n \
//                        ?????????:%d\r\n \
//                        ???????????:%d\r\n \
//                        ???????§Ò¦Ë??:%d\r\n \
//                        ?????????¦Ë??:%d\r\n \
//                        ???????§Ò??:%d\r\n \
//                        ??????????:%d\r\n \
//                        ????????????:%d\r\n \
//                        ???????????:%d\r\n \
//                        ???????????:%d\r\n \
//                        ??????????:%d\r\n \
//                        ???????¦Ë??:%d\r\n \
//                        ??????????:%d\r\n \
//                        ?????????:%d\r\n \
//                        ?????§µ???:%d\r\n \
//                        ?????????????:%d\r\n \
//                        ????????????:%d\r\n \
//                        ????????????:%d\r\n \
//                        ????????????:%d\r\n \
//                        ?????1??0¦Ë??:%d\r\n \
//                        ??????????????:%d\r\n \
//                        ?????????????:%d\r\n \
//                        ???????????10¦Ë??:%d\r\n \
//                        ??????????????:%d\r\n \
//                        ?????????????:%d\r\n \
//                        ????????:%d\r\n \
//                        ?????????:%d\r\n \
//                        ???????????:%d\r\n \
//                        ???????????:%d\r\n \
//                        ????????????:%d\r\n \
//                        ????????????:%d\r\n",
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

//???????????
void ReadToeSta(void)
{
	int i = 0, k;
	u8 bTempContext[1282] = {0}; //32*40+2

	DB_FlashReadUserData(SewToeFileStaAddr, bTempContext,   sizeof(bTempContext)); //??????????????bTempContext

	SewTeoFileContext.SewTeoStats.cStepTotal = bytes2Short(&bTempContext[i]);   //?????
	i = i + 2;
	for (k = 0 ; k < 40 ; k++ )  //?????? 24??
	{
		SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemID =  bTempContext[i++]; //??????
		SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemStepNum = bTempContext[i++]; //?????????
		if (SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemStepNum > 100)  //??????
		{
			SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemStepNum = 100;
		}
		//memcpy( SewTeoFileContext.SewTeoStats.SewTeoItem[k].cItemName, &bTempContext[i], 30);  //???????
		i += 30;
	}
	// 3A2H~ 3FFH ???
}

//??????????
void GetRepeatRange(void)
{
	/*???????	0-18??0??,1???, 7????????,8????????????9???????10?????????11???????
	12?????????13??????14??????,15?????âì???16???????????25 ???? 26 ?????? */
    //27-??????? 28-????????  29-?????? 30-???????  31-??????,32????????  33-????????? 34-??????????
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
			case 7://7?????
				s_RepeatRan[0][0] = i;//SewTeoFileContext.SewTeoAct[i - 1].cStepNO;
				s_RepeatRan[0][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 8://8???????
				s_RepeatRan[0][1] = i;
				break;
			case 9://9?????
				s_RepeatRan[1][0] = i;
				s_RepeatRan[1][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 10://10???????
				s_RepeatRan[1][1] = i;
				break;
			case 11://11?????
				//s_RepeatRan[2][0] = i;
				//s_RepeatRan[2][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 12://12???????
				//s_RepeatRan[2][1] = i;
				break;
			case 13://13????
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
			case 14://14??????
                if(s_RepeatRan[3][1]!=0) //2023.12.22
                {
                  s_RepeatRan[2][1] = i;
                }
                else
                {  
                    s_RepeatRan[3][1] = i;
                }
				break;
			case 15://15?????âì?
				s_RepeatRan[4][0] = i;
				s_RepeatRan[4][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 16://16?????????
				s_RepeatRan[4][1] = i;
				break;
			case 25://25????
				s_RepeatRan[5][0] = i;
				s_RepeatRan[5][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;   // ????2??
				break;
			case 26://26??????
				s_RepeatRan[5][1] = i;
				break;
  			case 27://27??????
				s_RepeatRan[6][0] = i;
				s_RepeatRan[6][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;   // ????2??
				break;
			case 28://28???????
				s_RepeatRan[6][1] = i;
				break;              
			case 31://7 ??????
				s_RepeatRan[7][0] = i;//SewTeoFileContext.SewTeoAct[i - 1].cStepNO;
				s_RepeatRan[7][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;
				break;
			case 32://8 ????????
				s_RepeatRan[7][1] = i;
                break;
			case 33://13????

                    s_RepeatRan[8][0] = i;
                    s_RepeatRan[8][3] = SewTeoFileContext.SewTeoAct[i - 1].cIsRepeat;    			
                    break;                
			case 34://13??????

                    s_RepeatRan[8][1] = i;
			
                    break; 
                
			default:
				break;
		}
	}
	s_RepeatRan[0][2] = SewTeoFileContext.SewTeoParam.iSewRollNum;//2022.9.1 iSewTurnNum;  ??????  //????????????????????????????????  ??????????
	s_RepeatRan[1][2] = SewTeoFileContext.SewTeoParam.iSlvSwingNum;   //??????????????????????????????????  ??????????  
	s_RepeatRan[2][2] = SewTeoFileContext.SewTeoParam.iSewTeoPrsNum;   //???????????????????????????????  ?????????? ???????2  2023.12.22
	s_RepeatRan[3][2] = SewTeoFileContext.SewTeoParam.iSewTeoPrsNum;   //???????????????????????????????  ?????????? ???????1
	s_RepeatRan[4][2] = SewTeoFileContext.SewTeoParam.iPrsPlateNum;   //?????????????????????????ŽD???????  ??????????
    s_RepeatRan[7][2] = SewTeoFileContext.SewTeoParam.iSewTurnNum;   //????????
    s_RepeatRan[8][2] = SewTeoFileContext.SewTeoParam.iSlvUDDis;   //??????????  2025.8.19
    


	if (SewTeoFileContext.SewTeoParam.iSewType == 2) //?????????2??
	{
		s_RepeatRan[5][2] = 2; //2022.11.24
	}
	else
	{
		s_RepeatRan[5][2] = 1; //2022.11.24
	}
     s_RepeatRan[6][2] = SewTeoFileContext.SewTeoParam.iSewCutNum;   //2023.3.21 ???????
    
}


//???????????????§³
int GetSewTeoItemLen(SEWTEOSTATS SewTeoStats, u16 iItemLenArr[])
{
	int k = 0, j = 0;
	u8 cItemStepNum = 0;
	u16 iItemStepLen = 0;	//??????????
	int iMotorActCount = 0;
	int iAirSigCount = 0;
	long lngAddstart = 0;

	unsigned char bTempContext[100 * 80] = {0};
	int iContextLen = sizeof(bTempContext);

	//?????? 40??
	for (k = 0; k < 40; k++)
	{
		DB_FlashReadUserData(SewToeFileActAddr + lngAddstart, bTempContext,  iContextLen);

		iItemStepLen = 0;
		cItemStepNum = SewTeoStats.SewTeoItem[k].cItemStepNum; //?????????
		for (j = 0; j < cItemStepNum; j++)
		{
			//0E	???????????
			iMotorActCount = bTempContext[iItemStepLen + 0x0e];
			if (iMotorActCount > 6)
			{
				return 1;
			}
			//0F	???? / ??????
			iAirSigCount = bTempContext[iItemStepLen + 0x0f];
			if (iAirSigCount > 12)
			{
				return 2;
			}
			//????
			iItemStepLen += 16 + iMotorActCount * 4 + iAirSigCount * 3 + 2;
		}
		iItemLenArr[k] = iItemStepLen;
		lngAddstart += iItemStepLen;
	}
	return 0;
}

//????????????? ????????128????? --??25K???????¦Í???2K(16??????)????13??
void ReadToeAction(void)
{
	u16 i, j, m, n;
	u8 a = 0;
	u8 p = 0;
	u32  SewToeReadAddr = 0;

	u8 iMotorActCount;	//???????????	???????4?????????6????????›¥
	u8 iAirSigCount;		//???? ??????	??????? / ???3?????????12????????›¥

	u8 bTempContext[128] = {0};

	SewToeReadAddr = SewToeFileActAddr;

	PRINTF("================?????????================\n");
	for (m = 0; m < 4; m++) //????§Ù?????????????????????????? 4?????????4?????
	{
		a = SewTeoFileContext.SewTeoStats.SewTeoItem[m].cItemStepNum;  //??????????a????a?

		for (j = 0; j < a; j++)
		{
			DB_FlashReadUserData(SewToeReadAddr, bTempContext,  sizeof(bTempContext));
			i = 0;
			SewTeoFileContext.SewTeoAct[p].cProjectID = bTempContext[i++];  //?????
			SewTeoFileContext.SewTeoAct[p].cStepNO = bTempContext[i++];  //???¦Ê?1~200

			if (SewTeoFileContext.cVersion == 4)
			{
				i += 2;		//02 - 03H	???
			}
			else
			{
				//memcpy(SewTeoFileContext.SewTeoAct[p].cStepName, &bTempContext[i], 32);   //????????
				i += 32; //???????????32
			}


			SewTeoFileContext.SewTeoAct[p].iAlarmDelay = bytes2IntegerA(bTempContext + i);//???????
			i += 2;
			SewTeoFileContext.SewTeoAct[p].iActDelay = bytes2IntegerA(bTempContext + i); //???????
			i += 2;
			SewTeoFileContext.SewTeoAct[p].cActCmd = bTempContext[i++];//???????
			SewTeoFileContext.SewTeoAct[p].cResetCmd = bTempContext[i++]; //??¦Ë???
			SewTeoFileContext.SewTeoAct[p].cIsRepeat = bTempContext[i++]; //??????
			SewTeoFileContext.SewTeoAct[p].cStockAssor = bTempContext[i++]; //??????
			SewTeoFileContext.SewTeoAct[p].cStockNum = bTempContext[i++]; //???????


			if (SewTeoFileContext.cVersion == 4)
			{
				//0DH 	???
				i++;
				//0E	???????????	???????4?????????6????????›¥
				iMotorActCount = SewTeoFileContext.SewTeoAct[p].iMotorActCount = bTempContext[i++];
				//0F	???? / ??????		??????? / ???3?????????12????????›¥
				iAirSigCount = SewTeoFileContext.SewTeoAct[p].iAirSigCount = bTempContext[i++];

				//?????????? 6??
				for (n = 0; n < iMotorActCount; n++)
				{
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //???????
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //?????
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//????
					i += 2 ;
				}
				//????/????????? 12??
				for (n = 0; n < iAirSigCount; n++)
				{
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //????
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //??
				}
				//§µ????
				i += 2 ;

				p++;
				if (p >= 200) return;
				SewToeReadAddr += i ;
			}
			else
			{
				i += 5; //??????

				iMotorActCount = 6;
				iAirSigCount = 12;

				//?????????? 6??
				for (n = 0; n < iMotorActCount; n++)
				{
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //???????
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //?????
					SewTeoFileContext.SewTeoAct[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//????
					i += 2 ;
				}
				i += 8 ;//???8???
				//????/????????? 12??
				for (n = 0; n < iAirSigCount; n++)
				{
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //????
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
					SewTeoFileContext.SewTeoAct[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //??
				}
				i += 10;//???10???
				i += 2; //§µ????

				p++;
				if (p >= 200) return;
				SewToeReadAddr += 128 ;
			}
		}
	}

}

//?????????????¦Ë ????????128?????
void ReadToeBasReset(void)
{
	u16 i, j, n;
	u8 a = 0;
	u8 p = 0;

	u32  SewToeReadAddr = 0;
	u8 iMotorActCount;	//???????????
	u8 iAirSigCount;		//???? ??????

	u8 bTempContext[128] = {0};

	PRINTF("================?????????¦Ë??????================\n");
	//????????????
	int iSewStepTotal = 0;


	if (SewTeoFileContext.cVersion == 4)
	{
		for (i = 0; i < 4; i++)
		{
			iSewStepTotal += SewTeoFileContext.iStepItemLenArr[i];
		}
		SewToeReadAddr = SewToeFileActAddr + iSewStepTotal ;//?????????¦Ë??????
	}
	else
	{
		for (i = 0; i < 4; i++)
		{
			iSewStepTotal += (u16)SewTeoFileContext.SewTeoStats.SewTeoItem[i].cItemStepNum;
		}
		SewToeReadAddr = SewToeFileActAddr + (iSewStepTotal * 128);//?????????¦Ë??????
	}

	a = SewTeoFileContext.SewTeoStats.SewTeoItem[4].cItemStepNum;  //??????????a????a?

	for (j = 0; j < a; j++)
	{
		DB_FlashReadUserData(SewToeReadAddr, bTempContext,  sizeof(bTempContext));

		i = 0;
		SewTeoFileContext.SewBasReset[p].cResetID = bTempContext[i++];  //?????
		SewTeoFileContext.SewBasReset[p].cResetStepNO = bTempContext[i++];  //???¦Ê?1-16


		if (SewTeoFileContext.cVersion == 4)
		{
			i += 2;		//02 - 03H	???
		}
		else
		{
			//memcpy(SewTeoFileContext.SewBasReset[p].cStepName, &bTempContext[i], 32);   //????????
			i += 32; //???32
		}
		SewTeoFileContext.SewBasReset[p].iAlarmDelay = bytes2IntegerA(bTempContext + i); //???????
		i += 2; //???????????2
		SewTeoFileContext.SewBasReset[p].iActDelay = bytes2IntegerA(bTempContext + i); //???????
		i += 2; //???????????2
		SewTeoFileContext.SewBasReset[p].cActCmd = bTempContext[i++];//???????
		SewTeoFileContext.SewBasReset[p].cResetCmd = bTempContext[i++]; //??¦Ë???
		SewTeoFileContext.SewBasReset[p].cIsRepeat = bTempContext[i++]; //??????
		SewTeoFileContext.SewBasReset[p].cStockAssor = bTempContext[i++]; //??????
		SewTeoFileContext.SewBasReset[p].cStockNum = bTempContext[i++]; //???????


		if (SewTeoFileContext.cVersion == 4)
		{
			//0DH 	???
			i++;
			//0E	???????????	???????4?????????6????????›¥
			iMotorActCount = SewTeoFileContext.SewBasReset[p].iMotorActCount = bTempContext[i++];
			//0F	???? / ??????		??????? / ???3?????????12????????›¥
			iAirSigCount = SewTeoFileContext.SewBasReset[p].iAirSigCount = bTempContext[i++];

			//?????????? 6??
			for (n = 0; n < iMotorActCount; n++)
			{
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //???????
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //?????
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//????
				i += 2 ;
			}
			//????/????????? 12??
			for (n = 0; n < iAirSigCount; n++)
			{
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //????
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //??
			}
			//§µ????
			i += 2 ;

			p++;
			if (p >= 16) return;
			SewToeReadAddr += i ;
		}
		else
		{
			i += 5; //??????

			iMotorActCount = 6;
			iAirSigCount = 12;

			//?????????? 6??
			for (n = 0; n < iMotorActCount; n++)
			{
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //???????
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //?????
				SewTeoFileContext.SewBasReset[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//????
				i += 2 ;
			}
			i += 8 ;//???8???
			//????/????????? 12??
			for (n = 0; n < iAirSigCount; n++)
			{
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //????
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
				SewTeoFileContext.SewBasReset[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //??
			}
			i += 10;//???10???
			i += 2; //§µ????

			p++;
			if (p >= 16) return;
			SewToeReadAddr += 128 ;
		}
	}
}


//?????????¦Ë?????? ????????128?????
void ReadToeReset(u8 cStep)
{
	u16 i, j, n;
	u8 a = 0;
	u8 p = 0;
	u16 iSewStepTotal = 0;
	u32  SewToeReadAddr = 0;
	u8 iMotorActCount;	//???????????
	u8 iAirSigCount;		//???? ??????

	u8 bTempContext[128] = {0};

	PRINTF("================?????¦Ë??????================\n");

	if (SewTeoFileContext.cVersion == 4)
	{
		for (i = 0; i < cStep; i++)
		{
			iSewStepTotal += SewTeoFileContext.iStepItemLenArr[i];
		}
		SewToeReadAddr = SewToeFileActAddr + iSewStepTotal ;//?????????¦Ë??????
	}
	else
	{
		for (i = 0; i < cStep; i++)
		{
			iSewStepTotal += (u16)SewTeoFileContext.SewTeoStats.SewTeoItem[i].cItemStepNum;
		}
		SewToeReadAddr = SewToeFileActAddr + (iSewStepTotal * 128);//?????¦Ë??????
	}


	PRINTF("================?????¦Ë??????================\n");

	a = SewTeoFileContext.SewTeoStats.SewTeoItem[cStep].cItemStepNum;  //??????????a????a?
	p = 0;


	for (j = 0; j < a; j++)
	{
		memset(&SewTeoFileContext.SewReset[p], 0x00, sizeof(SEWRESET)); //2022.7.30

		DB_FlashReadUserData(SewToeReadAddr, bTempContext,  sizeof(bTempContext));
		i = 0;
		SewTeoFileContext.SewReset[p].cResetID = bTempContext[i++];  //?????
		SewTeoFileContext.SewReset[p].cResetStepNO = bTempContext[i++];  //???¦Ê?1~48

		if (SewTeoFileContext.cVersion == 4)
		{
			i += 2;		//02 - 03H	???
		}
		else
		{
			//memcpy(SewTeoFileContext.SewReset[p].cStepName, &bTempContext[i], 32);   //????????
			i += 32; //???32
		}

		SewTeoFileContext.SewReset[p].iAlarmDelay = bytes2IntegerA(bTempContext + i); //???????
		i += 2; //???????????2
		SewTeoFileContext.SewReset[p].iActDelay = bytes2IntegerA(bTempContext + i); //???????
		i += 2; //???????????2
		SewTeoFileContext.SewReset[p].cActCmd = bTempContext[i++];//???????
		SewTeoFileContext.SewReset[p].cResetCmd = bTempContext[i++]; //??¦Ë???
		SewTeoFileContext.SewReset[p].cIsRepeat = bTempContext[i++]; //??????
		SewTeoFileContext.SewReset[p].cStockAssor = bTempContext[i++]; //??????
		SewTeoFileContext.SewReset[p].cStockNum = bTempContext[i++]; //???????

		if (SewTeoFileContext.cVersion == 4)
		{
			//0DH 	???
			i++;
			//0E	???????????	???????4?????????6????????›¥
			iMotorActCount = SewTeoFileContext.SewReset[p].iMotorActCount = bTempContext[i++];
			//0F	???? / ??????		??????? / ???3?????????12????????›¥
			iAirSigCount = SewTeoFileContext.SewReset[p].iAirSigCount = bTempContext[i++];

			//?????????? 6??
			for (n = 0; n < iMotorActCount; n++)
			{
				SewTeoFileContext.SewReset[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //???????
				SewTeoFileContext.SewReset[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //?????
				SewTeoFileContext.SewReset[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//????
				i += 2 ;
			}
			//????/????????? 12??
			for (n = 0; n < iAirSigCount; n++)
			{
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //????
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //??
			}
			//§µ????
			i += 2 ;

			p++;
			if (p >= 48) return;
			SewToeReadAddr += i ;
		}
		else
		{
			i += 5; //??????

			iMotorActCount = 6;
			iAirSigCount = 12;

			//?????????? 6??
			for (n = 0; n < iMotorActCount; n++)
			{
				SewTeoFileContext.SewReset[p].MotorActInfo[n].cMotorID =   bTempContext[i++]; //???????
				SewTeoFileContext.SewReset[p].MotorActInfo[n].cMotorMode =  bTempContext[i++]; //?????
				SewTeoFileContext.SewReset[p].MotorActInfo[n].iMotorValue = bytes2IntegerA(bTempContext + i);//????
				i += 2 ;
			}
			i += 8 ;//???8???
			//????/????????? 12??
			for (n = 0; n < iAirSigCount; n++)
			{
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnType =  bTempContext[i++]; //????
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnID =  bTempContext[i++]; //ID
				SewTeoFileContext.SewReset[p].ValveSignalInfo[n].cValSgnState =  bTempContext[i++]; //??
			}
			i += 10;//???10???
			i += 2; //§µ????

			p++;
			if (p >= 48) return;
			SewToeReadAddr += 128 ;
		}


	}

}


//?§Ø??????§Ö????
void ExitMotorAction(SEWTEOACT *pSewAction)
{
	u8 i, MotorIds;

	for (i = 0; i < 6; i++)
	{
		if ( pSewAction->MotorActInfo[i].cMotorID != 0) //?§Ö??????
		{
			MotorIds = pSewAction->MotorActInfo[i].cMotorID - 6;
		}
	}
}

//?§Ø???????????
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
//?????????
void EncoderErrorHandle(u16 Error)
{

	//Error??1-4¦ËID
	//       5-12¦Ë???????
	//       13-16¦Ë???????? --1????? 2?????? 3???????? 4:????

	u16 ErrorType; //???????????
	u32 ErrorData;     //????????
	u16 Enc_Err_Num;   //????????????
	u8  Enc_Err_MtoerID;     //?????????????ID

	errexit = 1;

	ErrorType  = (Error & 0xF000);   //???????????
	ErrorData  = (Error & 0x0FFF);  //???????????

	Enc_Err_MtoerID = (u8)(ErrorData & 0x000F);    //?????????????????ID
	Enc_Err_Num = (u16)((ErrorData & 0x0FF0) >> 4);   //???????????????????

	if ( ErrorType == VALVE_ERRORFLAG) //????????
	{
	}
	if ( ErrorType == MOTOR_ERRORFLAG) //??????????
	{
		if ( Enc_Err_MtoerID == TubeUDMotor) //??????????
		{
			if (Enc_Err_Num == 30) //??30??????????????????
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
		if ( Enc_Err_MtoerID == PlateLRMotor) //?????????
		{
		}
		if ( Enc_Err_MtoerID == PlateUDMotor) //??????????
		{
		}
		if ( Enc_Err_MtoerID == SewPlateMotor) //??????
		{
		}
	}

	if ( ErrorType == OTHER_ERRORFLAG) //????????
	{
	}

	/*??????? ???áÃ?????*/

}

//???????????? ??????????? -> ???????? -> ?????? -> ????
void SignalErrorHandle(unsigned long long Error)
{
	u8 cErrSigID[64] = {0}; //????????ID ??????8?????????  ???64 ???????8??
	//SIGNALDATAREG ErrorInfo; //???????-- ??¦Ë??????????¦Ë 0??????¦Ë?????  1??????¦Ë????
	u8 loop = 0;
	u8 IdNum = 0;

	s_SigCorrectState = 0;

	//????????????

	//????????
	for (loop = 0; loop < 64; loop++)
	{
		//????????¦Ë??1  ????????¦Ë????
		if ((Error >> loop ) == 0x0000000000000001)
		{
			cErrSigID[IdNum] = loop + 1;
			IdNum++;
		}
	}

#ifndef  TESTMODE

	//??????????? ????¦Ë???????????
	SignAlarmCmd_Send(IdNum, cErrSigID);

#endif

}

//2022.9.2
//????????????
void SignalErrorID(unsigned char ID)
{
	u8 cErrSigID[64] = {0}; //????????ID ??????8?????????  ???64 ???????8??
	//SIGNALDATAREG ErrorInfo; //???????-- ??¦Ë??????????¦Ë 0??????¦Ë?????  1??????¦Ë????
	u8 IdNum = 0;

	s_SigCorrectState = 0;

	//????????????

	//????????
	cErrSigID[0] = ID - 51;

#ifndef  TESTMODE

	//??????????? ????¦Ë???????????
	SignAlarmCmd_Send(IdNum, cErrSigID);

#endif

}

//?????????????? 2024.9.20
void MotorGoHome(u8 MotorId)
{
	//ID = 2??3??4????????????????????
	//	if ((MotorId == TubeUDMotor) || (MotorId == TongsMotor) || (MotorId == PlateLRMotor))

	SIGNALDATAREG Tempsignal;
	Get_ExitSignal(Tempsignal.clongdata);


	//  	if (MotorId == TubeLRMotor)
	//	{
	//		MotorControl_CmdGoTo(MotorId, -20); //???? 10??¦Ë?????????
	//		MotorControl_WaitWhileActive(MotorId);
	//                PRINTF("??????????????????????????????????????????");
	//	}
	//    else
	//	{
	//		MotorControl_CmdGoTo(MotorId, -20);   //???? -50 ??¦Ë???????
	//		MotorControl_WaitWhileActive(MotorId);
	//	}

	//       MotorControl_CmdGoTo(MotorId, 0);
	//        MotorControl_WaitWhileActive(MotorId);

	// ????????
	switch (MotorId)
	{
		case TubeLRMotor://// 1????   ??§Ò?????????????
			if ( (Tempsignal.longdata & SIGNAL19) != SIGNAL19 ) //????????????¦Ë
			{

				//      MotorControl_CmdGoTo(MotorId, 0);
				//      MotorControl_WaitWhileActive(MotorId);

				MotorControl_CmdGoUntil(TubeLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeLRMotor].iMotZeroSpeed);
				//    MotorControl_WaitWhileActive(TubeLRMotor);
				//????????????
                if(s_PowerResetState==0) //2023.7.18 
                {  
                    if(MotorControl_WaitTimeActive(TubeLRMotor, 2000)!=0) //2023.4.28            25??    10??
                    {
                       MotorControl_WaitTimeActive(TubeLRMotor, 50);//2024.5.21
                       MotorControl_SetParam(TubeLRMotor, Powerstep01_1_ABS_POS, 0);   
                    }  
                }
                else
                {
                    if(MotorControl_WaitTimeActive(TubeLRMotor, 600)!=0) // 2023.7.18  ???????????  10?? 2023.8.16  3??
                    {
                       MotorControl_WaitTimeActive(TubeLRMotor, 50);//2024.5.21
                       MotorControl_SetParam(TubeLRMotor, Powerstep01_1_ABS_POS, 0);   
                       
                    }                  
                
                 }  

			}

			break;

		case TubeUDMotor:  //// 2????   ???????
			if ( (Tempsignal.longdata & SIGNAL27) != SIGNAL27 )  //????????????¦Ë
			{
				MotorControl_CmdGoUntil(TubeUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeUDMotor].iMotZeroSpeed);////?????????????
                
                if(s_PowerResetState==0) //2023.7.18 
                {                     
                    if(MotorControl_WaitTimeActive(TubeUDMotor, 3000)==0) //2022.9.25    25??  15??
                    {
                       EncoderRst(TubeUDMotor); // ?????????0??????    2023.9.15
                      Get_ExitSignal(Tempsignal.clongdata);              //??????????¦Ë
                      if ((Tempsignal.longdata & SIGNAL27) != SIGNAL27 )
                      {
                         //???????
                          MotorControl_CmdGoTo(TubeUDMotor, -3);  //??????3??
                      
                       }  
                    
                     }  
                    else
                    {
                         MotorControl_WaitTimeActive(TubeUDMotor, 50);//2024.5.21
                         MotorControl_SetParam(TubeUDMotor, Powerstep01_1_ABS_POS, 0);
                         EncoderRst(TubeUDMotor); // ?????????0??????               
                    
                    
                     }   
                }
                else
                {
                     if(MotorControl_WaitTimeActive(TubeUDMotor, 600)==0) //2022.9.25  
                    {
                      EncoderRst(TubeUDMotor); // ?????????0??????    2023.9.15
                      Get_ExitSignal(Tempsignal.clongdata);              //??????????¦Ë
                      if ((Tempsignal.longdata & SIGNAL27) != SIGNAL27 )
                      {
                         //???????
                          MotorControl_CmdGoTo(TubeUDMotor, -3);  //??????3??
                      
                       }  
                    
                     }  
                    else
                    {
                         MotorControl_WaitTimeActive(TubeUDMotor, 50);//2024.5.21
                         MotorControl_SetParam(TubeUDMotor, Powerstep01_1_ABS_POS, 0);
                         EncoderRst(TubeUDMotor); // ?????????0??????               
                    
                    
                     }                  
                
                
                 }  

			}

			break;
		case TongsMotor://// 3????  ???????
			if ( (Tempsignal.longdata & SIGNAL39) != SIGNAL39 )    //????????????¦Ë  ???????¦Ë
			{
				MotorControl_CmdGoUntil(TongsMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TongsMotor].iMotZeroSpeed);
                if(s_PowerResetState==0) //2023.7.18     
                {  
                    if(MotorControl_WaitTimeActive(TongsMotor, 2000)!=0) //2023.4.28  25??    10??
                    {
                      MotorControl_WaitTimeActive(TongsMotor, 50);//2024.5.21
                      MotorControl_SetParam(TongsMotor, Powerstep01_1_ABS_POS, 0);
                    
                    }  
                }
                else
                {
                    if(MotorControl_WaitTimeActive(TongsMotor, 600)!=0) //2023.4.28   3??
                    {
                      MotorControl_WaitTimeActive(TongsMotor, 50);//2024.5.21
                      MotorControl_SetParam(TongsMotor, Powerstep01_1_ABS_POS, 0);
                    
                    }                 
                
                 }  
			}

			break;
		case PlateLRMotor://// 4???? ??????? 2022.6.25
			//????????????¦Ë
   //          MotorControl_SetParam(PlateLRMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(120)); //????????????
    //          MotorControl_WaitWhileActive(PlateLRMotor);
          
			if ( (Tempsignal.longdata & SIGNAL18) != SIGNAL18 )
			{
				MotorControl_CmdGoUntil(PlateLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotZeroSpeed);
                if(s_PowerResetState==0) //2023.7.18     
                {  
				   if(MotorControl_WaitTimeActive(PlateLRMotor, 3000)!=0) //2023.4.18      25??      15??
                    { 
                      //???
                      
                       //  
                      MotorControl_WaitTimeActive(PlateLRMotor, 50);//2024.5.21
                       MotorControl_SetParam(PlateLRMotor, Powerstep01_1_ABS_POS, 0);
                       EncoderRst(PlateLRMotor); // ?????????0??????
                    }  
                    else
                    {
                            //2022.8.9 
                           Delayms(50);
                        EncoderRst(PlateLRMotor); // ?????????0??????   2023.9.15
                        Get_ExitSignal(Tempsignal.clongdata);
                        if ( (Tempsignal.longdata & SIGNAL18) != SIGNAL18 ) 
                        {
                        
                          MotorControl_CmdGoTo(PlateLRMotor, -5);  //??0¦Ë
                          MotorControl_WaitWhileActive(PlateLRMotor);
                        
                        }                  
                    
                     }  
                }
                else
                {
                    if(MotorControl_WaitTimeActive(PlateLRMotor, 600)!=0) //2023.4.18  3??
                    { 
                      //???
                      
                       //   
                       MotorControl_WaitTimeActive(PlateLRMotor, 50);//2024.5.21
                       MotorControl_SetParam(PlateLRMotor, Powerstep01_1_ABS_POS, 0);
                       EncoderRst(PlateLRMotor); // ?????????0??????
                    }  
                    else
                    {
                            //2022.8.9 
                           Delayms(50);
                         EncoderRst(PlateLRMotor); // ?????????0??????   2023.9.15
                         Get_ExitSignal(Tempsignal.clongdata);
                        if ( (Tempsignal.longdata & SIGNAL18) != SIGNAL18 ) 
                        {
                        
                          MotorControl_CmdGoTo(PlateLRMotor, -5);  //??0¦Ë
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
            

            MotorControl_SetParam(PlateLRMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotRunSpeed)); //????????????
            
			break;

		case PlateUDMotor://// 5???? ???????
			if ( (Tempsignal.longdata & SIGNAL17) != SIGNAL17 )
			{
				MotorControl_CmdGoUntil(PlateUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateUDMotor].iMotZeroSpeed);
                if(s_PowerResetState==0) //2023.7.18  
                {  
                    if(MotorControl_WaitTimeActive(PlateUDMotor, 3000)!=0) //2023.4.28 2023.5.7  25??  15
                    {
                         MotorControl_WaitTimeActive(PlateUDMotor, 50);  //2024.5.21
                         MotorControl_SetParam(PlateUDMotor, Powerstep01_1_ABS_POS, 0);
                         EncoderRst(PlateUDMotor); // ?????????0??????
                    
                     }  
                    else
                    {
                       EncoderRst(PlateUDMotor); // ?????????0??????  2023.9.15
                     } 
                }
                else
                {
                    if(MotorControl_WaitTimeActive(PlateUDMotor, 600)!=0) //2023.4.28 2023.5.7  3??
                    {
                         MotorControl_WaitTimeActive(PlateUDMotor, 50);  //2024.5.21
                         MotorControl_SetParam(PlateUDMotor, Powerstep01_1_ABS_POS, 0);
                         EncoderRst(PlateUDMotor); // ?????????0??????
                    
                     }                  
                    else
                    {
                       EncoderRst(PlateUDMotor); // ?????????0??????  2023.9.15
                     }                 
                }  

			}
			break;

		case PlateArmMotor:// 6???? ??????

			if ( (Tempsignal.longdata & SIGNAL14) != SIGNAL14 )
			{
				MotorControl_CmdGoUntil(PlateArmMotor,ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateArmMotor].iMotZeroSpeed);
				if(MotorControl_WaitTimeActive(PlateArmMotor, 2000)!=0) //2023.4.28  6??
                {
                  MotorControl_WaitTimeActive(PlateArmMotor, 50);
                  MotorControl_SetParam(PlateArmMotor, Powerstep01_1_ABS_POS, 0);
                  
                }  

				//???????¦Ë???????????? 2022.4.17
				//     MotorControl_CmdMove(MotorId,FORWARD,SewTeoFileContext.SewTeoParam.iCapMotDis180);  //2022.4.15
				//     MotorControl_WaitWhileActive(MotorId);
			}
			break;
		case SewPlateMotor://7???? ?????
			if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)  //????¦Ë
			{
				MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[SewPlateMotor].iMotZeroSpeed*SewZeroSp);
                if(s_PowerResetState==0) //2023.7.18  
                {  
                    if(MotorControl_WaitTimeActive(SewPlateMotor, 3000)==0) //2023.4.18  5000  2023.4.28   25??  15??
                    {
                       Delayms(50);
                       EncoderRst(SewPlateMotor); // ?????????0??????  2023.9.15
                       Get_ExitSignal(Tempsignal.clongdata);
                
                      if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
                      {  
                        //?????¦Ë????????2?? 2022.8.7

                        MotorControl_CmdGoTo(SewPlateMotor, -2); //????????

                        }
                    }
                    else 
                    {
                        //???
                      
                       //   
                      MotorControl_WaitTimeActive(SewPlateMotor, 50); //2024.5.21
                       MotorControl_SetParam(SewPlateMotor, Powerstep01_1_ABS_POS, 0);
                       EncoderRst(SewPlateMotor); // ?????????0??????              
                    
                    }  
                }
                else
                {
                    if(MotorControl_WaitTimeActive(SewPlateMotor, 2000)==0) //2023.4.18  5000  2023.4.28    10??
                    {
                       Delayms(50);
                       EncoderRst(SewPlateMotor); // ?????????0??????   2023.9.15
                      Get_ExitSignal(Tempsignal.clongdata);
                
                      if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
                      {  
                        //?????¦Ë????????2?? 2022.8.7
               
                        MotorControl_CmdGoTo(SewPlateMotor, -2); //????????

                        }
                    }
                    else 
                    {
                        //???
                      
                       //  
                       MotorControl_WaitTimeActive(SewPlateMotor, 50); //2024.5.21
                       MotorControl_SetParam(SewPlateMotor, Powerstep01_1_ABS_POS, 0);
                       EncoderRst(SewPlateMotor); // ?????????0??????              
                    
                    }                  
                
                }  
			}

			break;
		case SewingMotor:  //0??  ???

	//		MotorControl_CmdGoUntil(SewingMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[SewingMotor].iMotZeroSpeed);// 2022.7.10  FORWARD
       
          //2023.6.17  
                      //2023.6.23  
            s_SewingModeTemp=s_SewingMode;  //2023.6.23
        //    if(s_SewingMode==0)
            {  
               s_SewingMode =YarnRun; //2022.9.22
            }
            s_CheckStatePro=0;  //2023.6.17
            
            MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //????0??¦Ë??
            MotorControl_WaitTimeActive(SewingMotor, 1000);           //  5??
            
            MotorControl_SetParam(SewingMotor, Powerstep01_1_ABS_POS, 0);  //2022.9.20 
            if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
            {
              s_CheckStatePro=0;  //2023.6.17
               MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //????0??¦Ë??
               MotorControl_WaitTimeActive(SewingMotor, 1000);    // 5??
            }          
            
            //2022.11.25
                        s_CheckStatePro=0;  //2023.6.17
             MotorControl_CmdGoTo(SewingMotor, 10); //????????
             MotorControl_WaitTimeActive(SewingMotor, 600);  //  3??
             
			MotorControl_CmdHardHiZ(SewingMotor); //??????????  2022.4.16
            s_SewPinRunPro=0;//2023.12.30
            
	//		MotorControl_WaitWhileActive(SewingMotor);
            
                     
            s_SewingMode=s_SewingModeTemp; //2023.6.23
 //2023.6.17            
//            if(s_SewingMode==YarnRun)
//            {  
//               s_SewingMode =NoSewing;
//            }

			break;
		case WindMotor://??????


			break;

	};




	//ID = 1??5??7??8????????????????????
	//	if (MotorId == PlateUDMotor)
	//	{
	//		MotorControl_CmdGoTo(MotorId, 50); //???? 50??¦Ë?????????
	//		MotorControl_WaitWhileActive(MotorId);
	//	}
	//	if (MotorId == SewPlateMotor)
	//	{
	//		MotorControl_CmdGoTo(MotorId, 50); //???? 50??¦Ë?????????
	//		MotorControl_WaitWhileActive(MotorId);
	//	}
	//	if (MotorId == PlateArmMotor)
	//	{
	//		MotorControl_CmdGoTo(MotorId, 80); //???? 80??¦Ë?????????
	//		MotorControl_WaitWhileActive(MotorId);
	//	}


	PRINTF("??????????????????????????????????????????");

}

static u8 IsTubeParallelCandidate(MOTORACTINFO MtrAct, u8 *pMotorId)
{
	int MotorId = 0;

	if (MtrAct.cMotorID == 0)
	{
		return 0;
	}

	MotorId = MtrAct.cMotorID - 6;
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

	if ((MotorId != TubeLRMotor) && (MotorId != TubeUDMotor))
	{
		return 0;
	}

	if ((MtrAct.cMotorMode != 0) && (MtrAct.cMotorMode != 6) && (MtrAct.cMotorMode != 7))
	{
		return 0;
	}

	if (pMotorId != 0)
	{
		*pMotorId = (u8)MotorId;
	}
	return 1;
}

static int GetTubeParallelTargetPos(MOTORACTINFO MtrAct, u8 MotorId)
{
	u8 MotorParaNum = 0;
	int FlowerTypeValue = 0;
	int MotorValue = MtrAct.iMotorValue;

	if (MtrAct.cMotorMode == 0)
	{
		return MtrAct.iMotorValue;
	}

	if (MtrAct.cMotorMode == 6)
	{
		MotorParaNum = MtrAct.iMotorValue;
		if ((MotorId == TubeUDMotor) && (MotorParaNum == 1))
		{
			return SewTeoFileContext.SewTeoParam.iSlvIOPos;
		}
		if ((MotorId == TubeLRMotor) && (MotorParaNum == 1))
		{
			return SewTeoFileContext.SewTeoParam.iSlvTiltPos;
		}
		return 0;
	}

	if (MtrAct.cMotorMode == 7)
	{
		if (MotorId == TubeLRMotor)
		{
			if ((s_SewingStep >= s_RepeatRan[1][0]) && (s_SewingStep <= s_RepeatRan[1][1]) && (SewTeoFileContext.SewTeoParam.iSlvSwingMode == 1) && (s_StepTecMode == MachTecAction))
			{
				if (s_RepeatCnt[1] < 8)
				{
					FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[s_RepeatCnt[1]];
				}
				else
				{
					FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[7];
				}
			}
			else
			{
				FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvSwingPos[MotorValue];
			}
		}
		else if (MotorId == TubeUDMotor)
		{
			if ((s_SewingStep >= s_RepeatRan[1][0]) && (s_SewingStep <= s_RepeatRan[1][1]) && (SewTeoFileContext.SewTeoParam.iSlvSwingMode == 1) && (s_StepTecMode == MachTecAction))
			{
				if (s_RepeatCnt[1] < 8)
				{
					FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvStickPos[s_RepeatCnt[1]];
				}
				else
				{
					FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvStickPos[7];
				}
			}
			else
			{
				FlowerTypeValue = SewTeoFileContext.SewTeoParam.iSlvStickPos[MotorValue];
			}
		}
		return FlowerTypeValue;
	}

	return 0;
}

static void PrepareTubeParallelMotor(u8 MotorId, int TargetPos)
{
	u16 MotorZore;
	u16 a;
	int iMotorPos;

	if (s_SewMotorContinuFlag == 0)
	{
		iMotorPos = MotorControl_GetPosition(MotorId);
		StepMotoRunInfo[MotorId].MotorValueStart = iMotorPos;
	}
	StepMotoRunInfo[MotorId].MotorValueEnd = TargetPos;

	MotorZore = Get_MotorZore();
	a = 0x0001 << MotorId;
	if ((MotorZore & a) == a)
	{
		StepMotoRunInfo[MotorId].MotorStatus = 3;
		MotorControl_CmdReleaseSw(MotorId, ACTION_RESET, FORWARD);
		if (MotorControl_WaitTimeActive(MotorId, 400) != 0)
		{
			MotorControl_CmdHardStop(MotorId);
		}
		else
		{
			EncoderRst(MotorId);
			StepMotoRunInfo[MotorId].MotorStatus = 0;
			StepMotoRunInfo[MotorId].iMotorRunPos = 0;
		}
	}
}

static void QueueTubeParallelGoTo(u8 MotorId, int TargetPos)
{
	StepMotoRunInfo[MotorId].MotorStatus = 1;
	BSP_MotorControl1_QueueCommands(MotorId, Powerstep01_1_GO_TO, TargetPos);
}

static void FinishTubeParallelMotor(u8 MotorId, int TargetPos)
{
	MotorControl_WaitWhileActive(MotorId);
	StepMotoRunInfo[MotorId].MotorStatus = 0;
	Encoder_Handler(MotorId, TargetPos);
}

static u8 RunTubeParallelMotors(MOTORACTINFO TubeLRAct, MOTORACTINFO TubeUDAct)
{
	u8 deviceId;
	int tubeLRTarget;
	int tubeUDTarget;
	int repeatCount;

	tubeLRTarget = GetTubeParallelTargetPos(TubeLRAct, TubeLRMotor);
	tubeUDTarget = GetTubeParallelTargetPos(TubeUDAct, TubeUDMotor);

	PrepareTubeParallelMotor(TubeLRMotor, tubeLRTarget);
	PrepareTubeParallelMotor(TubeUDMotor, tubeUDTarget);

	for (repeatCount = 0; repeatCount < 2; repeatCount++)
	{
		for (deviceId = 0; deviceId < MAX_NUMBER1_OF_DEVICES; deviceId++)
		{
			BSP_MotorControl1_QueueCommands(deviceId, Powerstep01_1_NOP, 0);
		}
		QueueTubeParallelGoTo(TubeLRMotor, tubeLRTarget);
		QueueTubeParallelGoTo(TubeUDMotor, tubeUDTarget);
		BSP_MotorControl1_SendQueuedCommands();
		FinishTubeParallelMotor(TubeLRMotor, tubeLRTarget);
		FinishTubeParallelMotor(TubeUDMotor, tubeUDTarget);
		if (repeatCount == 0)
		{
			Delayms(100);
		}
		if (s_StepStopState == 1)
		{
			return 1;
		}
	}

	return 0;
}
