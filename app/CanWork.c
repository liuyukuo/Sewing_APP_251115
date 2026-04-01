/*******************************************************************************
* Copyright 2021, 杭州飞邦数控科技有限公司
* All right reserved
*
* 文件名称：CanWork.c
*
* 文件标识：CanWork.c
* 摘    要：CAN总线业务模块
*
*
* 当前版本：V1.0
* 作    者：wcp
* 完成日期：2021/2/16
* 编译环境：C:\Program Files (x86)\IAR Systems\Embedded Workbench 7.0\arm
*
* 历史信息：
*******************************************************************************/

#include "Public.h"
#include "Bsp.h"
#include "main.h"
#include "Flash.h"
#include "Interrupt.h"
#include "stm32f10x_it.h"
#include "stm32f10x_can.h"
#include "CanWork.h"
#include "DataFlash.h"
#include "MotorTest.h"
#include "SPI3.h"
#include "fsmc.h"
#include "motorcontrol.h"
#include "powerstep.h"
#include "MotorTest.h"
#include "led.h"
#include "DeviceCtrl.h"
#include "ToeTechnology.h"
#include "FM24CL04.h"
#include "iic.h"
#include "exti.h"


u8 s_Cmd; //大指令类型
u8 s_Type;  //  1-应用程序数据文件 2-缝头头参数数据文件 3-缝头数据文件
u8 s_ActionType;
u8 s_ActionTypeSec; //2023.6.16
u8 s_FileType;  //  1-应用程序数据文件 2-缝头头参数数据文件 3-缝头数据文件4-缝头灵敏度数据

//文件大小
u32 s_Size;
//当前文件包ID
u32 s_DataPkgID;
//CRC16
u16 s_CRC16;
//数据异常标记
u8 s_DataExceptionFlag;
//设备版本号
u8 s_DevAppVer[3];

//电机测试中的电机初始ID
u8 s_RevMotorID = 0;

//缝头步序 = 从第一步开始
u8 s_SewingStep = 0;
//缝头大步号(回复主机时)
u8 s_SewBigStep = 0;
//步序循环当前步号
u8 s_CycleCurStep = 0;

//缝头复位ID号       1是基本复位       2是缝头复位       01依次类推...
u8 s_ResetID = 0;
//缝头工艺自动切单步标志位   。0-切换单步  ，1-不切换自动
u8 s_StopFlag = 1;

u8 s_DevSID[6] = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66 };

u8 s_cRecvDataBuf[16] = {0};              //收到的具体报文内容
u8 s_SewTecData[16] = {0};              //收到的缝头工艺数据
u8 s_SewResetTecData[16] = {0};            //收到的缝头复位工艺数据
u8 s_SewCtrlData[16] = {0};            //收到的缝头控制数据
u8 s_SewCheckCtrlData[16] = {0};            //收到的缝头校准控制数据

SEWINGMODE  s_SewingModeTemp; //2023.6.23
//编码器值处理
extern int8_t Encoder_CHeck(u8 MotorId, int16_t Pos); //2022.9.4
extern u8 s_SewPinRunPro;     // 2023.12.20  缝齿电机可以转

extern unsigned int iSewSingCheck; // 缝头机探头检测时间
extern unsigned int iSewSingSpeed; // 缝头机速度

//11bit(标准ID状态位) 高5bit为设备地址 11111 低6bit为协议Cmd 111111
//18bit(数据位,高2bit预留)  11 1111 1111 1111 1111


#define CMD_DEVHEART  1      	//设备心跳
#define CMD_DEVREG   2     		//设备注册
#define CMD_DEVCTRL  3      	//设备控制指令
#define CMD_ALARM 4  			//机器报警处理指令
#define CMD_SEWRESET 5     		//缝头复位
#define CMD_EMSTOP_REC  6     	//软件启停紧急停止和恢复
#define CMD_SWITCHMODE    7     //模式切换 自动 单步
#define CMD_POWETROFF  8      	//缝头掉电指令
#define CMD_SEWQUERY  9      	//缝头查询指令
#define CMD_SEWTEC    10     	//缝头工艺指令

#define CMD_SENDFILE_START  11      //发送文件数据开始
#define CMD_SENDFILE_ON     12     //发送文件数据
#define CMD_SENDFILE_END    13     //发送文件数据结束

#define CMD_SEWCTRL     14      //缝头动作控制  -绕线，照明
#define CMD_SEWPARA    15     //缝头参数下发
#define CMD_SEWFAILHAND    16     //缝头故障处理1.重新开始0.继续进行


#define CMD_SENDCMD_START  21      //发送长指令开始
#define CMD_SENDCMD_ON       22     //发送长指令
#define CMD_SENDCMD_END    23     //发送长指令结束

#define CMD_SENDPARA_START  31      //发送工作参数开始
#define CMD_SENDPARA_ON    32     //发送工作参数
#define CMD_SENDPARA_END  33     //发送工作参数结束

#define CMD_SENDPDPARA_START  41      //发送获取掉电参数开始
#define CMD_SENDPDPARA_ON    42     //发送获取掉电参数
#define CMD_SENDPDPARA_END  43     //发送获取掉电参数结束

#define CMD_SEWALARM  49     //报警



/**********************************************函数定义*****************************************************
* 函数名称: void CAN_Recv_Process(CANRECVINFO CanRecvDataInfo)
* 输入参数: CANRECVINFO CanRecvDataInfo
* 返回参数: void
* 功    能: CAN接收数据处理
* 作    者: by wcp
* 日    期: 2021/2/16
************************************************************************************************************/
void CAN_Recv_Process(CANRECVINFO CanRecvDataInfo)
{
	u16 iCANIDBit = 0;    //29位扩展帧的高11位
	u16 iCANDataBit = 0;
	u8 cCanDevID = 0;   //设备地址 1-缝头电机板 2-HUB转接板 3-8路气阀板
	u8 cCmd = 0;    //设备指令 1-心跳 2-发送文件开始 3-发送文件数据 4-发送文件结束
	//11-设备异常反馈(从机主动)
	//u8 cReserve = 0;//预留
	u8 cRecvData[16] = {0};

	//解析CAN口数据 扩展帧 11bit(标准ID状态位)+18bit(数据位)
	//11bit(标准ID状态位) 高5bit为设备地址 11111 低6bit为协议Cmd 111111
	iCANIDBit = (CanRecvDataInfo.iID & 0x1ffc0000) >> 18;   //11bit(标准ID状态位)=高5bit（设备地址）+低6bit（设备Cmd） 0001 1111 1111 1100
	cCanDevID = (iCANIDBit & 0x07c0) >> 6;          //设备地址
	cCmd = (iCANIDBit & 0x003f);            //设备命令

	iCANDataBit = (CanRecvDataInfo.iID & 0x0003ffff);   //18bit(数据位,高2bit预留)  11 1111 1111 1111 1111
	//cReserve = (iCANDataBit & 0x030000) >> 16;  //预留  2022.03.19
	cRecvData[0] = iCANDataBit & 0x00ff;
	cRecvData[1] = (iCANDataBit & 0xff00) >> 8;

	memcpy(cRecvData + 2, CanRecvDataInfo.cRecData, CanRecvDataInfo.cLen);

	//上位机调试使用，最高位作为上位机数据识别标记
	//cRecvData[0] = (cRecvData[0]&0x7f);

	//判断发送的设备id是否和接收的一致
	if (WorkInfo.cCanDevID != cCanDevID)
	{
		PRINTF("(APP)CANID不一致:%d", cCanDevID);
		//return;
	}

	LED5 = !LED5;
	//接收全部的数据到缓冲区
	memcpy(s_cRecvDataBuf, cRecvData, 10);

	//查询指令 不必在乎上一条指令是否已经完成
	/* 因为18位的数据位预留了2位，此时上位机应该发0x0124比如此处
	   0x09 = 00 1001  因为后面预留了2位，要加上，所以变成 0010 0100  也就是上位机要发0x24
	   但是0010 0100最后两位可以任意，不一定是00，也可能是01,10,11 */

	//处理接收到的数据
	TreatRecvBuf(cCmd);

}

//处理接收到的报文

void TreatRecvBuf(u8 cCmdData)
{
	int iRet = 0;
	int iDataPkgID = 0;

	int iMotorPos;
	int iMotorEdPos;
	int iMotorPosf;

	s_Cmd = cCmdData;
	CanDataInfo.cRecvState = cCmdData;


	/*
	u8 n = 0, i = 0;
	u8 loop = 0;
	u8 SigStatus = 0;//信号状态--0:正常 1：错误
	u8 bSendBuf[16] = { 0 };
	u8 cTempSigID[64] = {0};

	SIGNALDATAREG TempQueSgn; //存放外部读取的状态
	unsigned long long TempErrID = 0x0000000000000001;
	*/


	//根据不同的命令代码进行处理
	switch (cCmdData)
	{
		case CMD_DEVHEART:  // 1 - 设备心跳

			DevHeartBeat_Send();
			break;

		case CMD_DEVREG:  // 2 - 设备注册

			DevRegistert_Send();
			break;

		case CMD_DEVCTRL:  // 3 - 设备控制指令
		
			//指令类型
			s_Type = s_cRecvDataBuf[0];
			memcpy(s_SewCtrlData, s_cRecvDataBuf, 10);
            if (s_Type == 0x01)    //判断控制类型是否为0x03  --气阀状态更新
			{
         
                s_ValveData[0] = ~s_SewCtrlData[1];
                s_ValveData[1] = ~s_SewCtrlData[2];
                s_ValveData[2] = ~s_SewCtrlData[3];
                s_ValveData[3] = ~s_SewCtrlData[4]; //2022.6.23     
                memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25             
              
            }
			if (s_Type == 0x03)    //判断控制类型是否为0x03  --报警信号测试
			{
				Get_ExitSignal(s_ExitSignalData);
			}
			if (s_Type == 0x06)    //判断控制类型是否为0x03  --袜机气阀控制，气阀送时间要确认
			{
              /*  2025.11.14    袜机步需要控制
				s_ValveData[3] = ~s_SewCtrlData[1]; //2022.6.23

				//	TestSaveBuf[3] = ~s_SewCtrlData[1];    //光控制最后8个，前面24个保持
				//	PRINTF("====== SEW APP  设备控制指令为电磁阀控制======");
				//      SetValveData(Translate, 4); //2022.8.25
				//      ChangeValveByData(Translate, 4); //2022.6.23

				if (s_EVAction == 0)
				{
					s_EVCanAction = 0;
	//				DataWrite(s_ValveData, Receive, SPIDevNum);
					memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
				}
				else
				{
					s_EVCanAction = 1;
				}
                 */
                
                
			}
			DevControlCmd_Send();

			break;

		case CMD_ALARM:  //4 -机器故障修复指令

			s_Type = s_cRecvDataBuf[0];
			if (s_Type == 0x01) //0x01 信号错误处理
			{}
			else if (s_Type == 0x02)//0x02 编码器错误处理
			{}
			else if (s_Type == 0x03)//0x03 其他错误处理
			{}
			break;

		case CMD_SEWRESET:  //5 - 缝头复位指令

			s_Type = s_cRecvDataBuf[0];
			memcpy(s_SewResetTecData, s_cRecvDataBuf, 10);
			iRet = SewResetTechAck();
			if (iRet == 0)
			{
				SewResetAck_Send(0);//缝头复位正常应答
			}
			else
			{
				SewResetAck_Send(1);  //发生错误，向上位机回复
			}
			break;

		case CMD_EMSTOP_REC:	// 6 - 软件启停紧急停止和恢复

			s_Type = s_cRecvDataBuf[0];
			if (s_Type == 1)
			{
				Exti_HardStop();	//上位机停止
			}
			else if (s_Type == 2)
			{
                    //2023.2.17  急停在弹出状态才可以用 2023.7.29
              if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开
              {
                   if(WorkInfo.cPowerSucces==1) //2024.9.17  掉电恢复状态
                   {
                     Exti_TecModeBkp=WorkInfo.PD_TecModeBkp;
                     ExtiStopState=WorkInfo.PDStopState;
                     Exti_StopRun();   //掉电复位
                     s_CheckStatePro=0; //2024.9.24
          //           s_SewPinRunPro=0;//2024.9.24   缝齿电机可以转
                   }
                   else
                   {  
                     
                      Exti_StopRun();   //上位机恢复
                   }
                    
                    if(s_cRecvDataBuf[1]==1)
                    {
                       s_StopFlag = 1; //2023.2.17 故障切换到自动
                    } 
                    else
                    {
                       s_StopFlag = 0;
                     }  
                        
              }
			}
			AutoSendAck();

			break;

		case CMD_SWITCHMODE:// 7 - 模式切换 自动 单步

			s_Type = s_cRecvDataBuf[0];
			if (s_Type == 1)  //单步模式
			{
				s_StopFlag = 0;   // 模式标志位 0是单步
				BackLedLevel(s_LedLevelArr[1]);   //灯亮 2022.9.5
			}
			else if (s_Type == 2)
			{
				s_StopFlag = 1;   // 模式标志位 1是自动
				BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.9.5
			}
			SewModeAsk_Send();// 当前的模式返回给上位机

			break;

		case CMD_POWETROFF:// 8 - 掉电测试

			s_Type = s_cRecvDataBuf[0];
			Exti_HardStop();				//先停止当前动作
			WorkInfo.cPowerWorkState = 1;  //再标志位置位
			AutoSendAck();
			break;

		case CMD_SEWQUERY:  //9 - 查询指令

			s_Type = s_cRecvDataBuf[0];
			//查询当前步序，完成情况
			if (s_Type == 1)
			{
				SewStepInfoAsk_Send();
			}
			//查询电机信息
			if (s_Type == 2)
			{
				//查询电机位置
				s_RevMotorID = s_cRecvDataBuf[1];
				if (s_RevMotorID != 0)
				{
					SewMotorPosAsk_Send(s_RevMotorID);
				}
				else
				{
					SewMotorPosAsk_Send(s_QueryMotorID); //得到步进ID
				}
			}
			//信号报警编号查询
			else if (s_Type == 3)
			{
				SewSigAlarmAsk_Send();
			}
			//编码器状态查询
			else if (s_Type == 4)
			{
				SewValAlarmAsk_Send();
			}
			//气阀状态回复
			else if (s_Type == 5)
			{
				SewAirValAsk_Send();
			}
			break;

		case CMD_SEWTEC:  //10 - 缝头工艺指令

			s_Type = s_cRecvDataBuf[0];//类型
			memcpy(s_SewTecData, s_cRecvDataBuf, 10);
			if (s_Type == 7)	//缝头工艺综合
			{
				iRet = SewTechAck();
				if (iRet == 0)
				{
					SewTechAsk_Send(0);	//成功
				}
				else
				{
					SewTechAsk_Send(1);  //发生错误，向上位机回复
				}
			}
			break;

		case CMD_SEWCTRL:	// 14 -缝头动作控制

			/*
			0.缝头LED控制	0 LED灭 1 LED亮
			1.缝头穿线	0 缝头机 进 1 退
			2.缝头电机(耗时操作，结束有标记)缝头圈数 1字节
			3.缝头剪刀（控制缝头剪刀剪线）*/
			s_Type = s_cRecvDataBuf[0];
			memcpy(s_SewCheckCtrlData, s_cRecvDataBuf, 10);
			WorkInfo.cSewActionState = 1;
            
            //2023.9.8  照明放中断里面
            if (s_Type == 0)
            {
                // 1.缝头LED控制	0 LED灭 1 LED亮
                if (s_cRecvDataBuf[1] == 0)
                    BackLedLevel(s_LedLevelArr[0]);   //灯灭
                else
                    BackLedLevel(s_LedLevelArr[1]);    //灯亮
            }            
            
			AutoSendAck();
			break;

		case CMD_SEWPARA:	// 15 - 缝头参数下发

			s_Type = s_cRecvDataBuf[0];
			if (s_Type == 0) //针筒针数
			{
				//针筒针数 1字节
				BasicInfo.iPinCaseAmount = s_cRecvDataBuf[1];
			}
			else if (s_Type == 1)//缝头模式
			{
				WorkInfo.cSewCurrMode = s_cRecvDataBuf[1];
			}
			AutoSendAck();
			break;

		case CMD_SEWFAILHAND:	// 16 - 缝头故障处理

			//0x10-缝头故障处理
			/*
			故障类型s_Type
			0.电机故障
			1.信号故障
			2.特殊故障（落袜）
			3.特殊故障（摆臂保护）
			4.特殊故障（缝头机位置不对）

			动作类型cActionType
			0.继续进行 1.重新开始
			*/
			s_Type = s_cRecvDataBuf[0];
			s_ActionType = s_cRecvDataBuf[1];
            s_ActionTypeSec=s_cRecvDataBuf[2]; //2023.6.16  缝头张力故障用 
			if (s_Type == 0)//0.电机故障
			{
				if (s_ActionType == 1)// 1.重新开始
				{
					//失步，编码器故障   //s_SewResetStep 基本复位和 测试校准
					if ((s_MotorOutFlag == 1) || (s_EncoderErrFlag == 1)) //归零超时  s_EncoderErrFlag=1
					{
						//获取当前位置
						iMotorPosf =  MotorControl_GetPosition(s_QueryMotorID);
						MotorControl_WaitWhileActive(s_QueryMotorID);
						//编码器数据读取
						iMotorEdPos = Get_Encoder(s_QueryMotorID) + EncMendValue[s_QueryMotorID]; //65532

                        
                        if(iMotorEdPos>0x8000)  //2023.4.18
                        {
                          iMotorEdPos=-(0xffff-iMotorEdPos);
                        
                         }  
						//继续进行  当前的重新做
						//编码器的值送到位置
						//获取当前位置
                        if(s_QueryMotorID==SewPlateMotor)  //2023.3.16
                        {
						    if (JudgeStepDir(s_QueryMotorID) == 1)
                            {                          
                                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (-iMotorEdPos * SewCLK / 1000));
                            }
                            else
                            {
                                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (iMotorEdPos * SewCLK / 1000));
                            }                        
                        
                        }  
                        else
                        {
						    if (JudgeStepDir(s_QueryMotorID) == 1)
                            {                          
                                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (-iMotorEdPos * 10 / 25)); //-65532
                            }
                            else
                            {
                                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (iMotorEdPos * 10 / 25));
                            }
                        }
						//MotorControl_SetParam(s_QueryMotorID,Powerstep01_1_ABS_POS,(iMotorEdPos*10/25));
						MotorControl_WaitWhileActive(s_QueryMotorID);
						iMotorPosf =  MotorControl_GetPosition(s_QueryMotorID);

						//恢复到初始位置  2022.7.29
						//获取当前位置 2022.7.29
						//	iMotorPos = (int16_t)( MotorControl_GetPosition(MotorID));
						//     StepMotoRunInfo[MotorId].MotorValueStart=iMotorPos;

						MotorControl_CmdGoTo(s_QueryMotorID, StepMotoRunInfo[s_QueryMotorID].MotorValueStart); //在做动作
						MotorControl_WaitWhileActive(s_QueryMotorID);
						//2022.9.14

						if ((s_EncoderErrFlag == 1) && (s_QueryMotorID == SewPlateMotor))
						{
							//缝齿电机 编码器故障
							s_MotorOutFlag = 0;
							s_EncoderErrFlag = 0;
							s_MotorFaultFlag = 0;
							//	s_InitStepState = 0; //重新赋值步序标志位 直接送
							s_MotorZeroFlag = 0; //2022.9.4
							s_StopFlag = 0;   // 模式标志位 0是单步  1-       ???

							if (s_SewingMode == IsSewing ) //如果现在正在缝
							{
								//2022.9.17
								MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
								MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2); //速度恢复 2023.4.18  先慢速
							    s_SewPinRunPro=1;//2023.12.30
                                iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2; // 缝头机速度
                            }
							//恢复缝头模式
							s_StepTecMode = MachTecAction;
							s_SewMotorWaitFlag = 1;

						}
						else
						{
							if (s_StepTecModeBack == MachTecAction)
							{
								s_MotorOutFlag = 0;
								s_EncoderErrFlag = 0;
								s_MotorFaultFlag = 0;
								s_InitStepState = 0; //重新赋值步序标志位 直接送


								if (s_SewingStep > 1) //2024.2.17
								{
									s_SewStartStep = s_SewingStep - 1; //返回上一步
									s_SewingStep = s_SewStartStep; //2022.8.7
									s_SewEndStep = s_SewingStep - 1;
                                    
                                    s_StepTecMode = NoTeching;//MachTecAction;	//将模式设置成 联合（自动）
								}
								else
								{
									s_SewStartStep = 1; //返回上一步
									s_SewEndStep = 1;
                                     s_StepTecMode=s_StepTecModeBack;
								}
								s_StopFlag = 0;   // 模式标志位 0是单步
						//		s_StepTecMode = NoTeching;//MachTecAction;	//将模式设置成 联合（自动）

								//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
								if (s_SpecialAlarmType == 2)
								{
									s_SpecialAlarmType = 0;
								}

								//         if((s_SigFaultFlag==0)&&(s_SpecialAlarmType==0))//2022.10.14
								{
									s_SewWorkState = 1;
								}
							}
							else
							{
								s_MotorOutFlag = 0;
								s_EncoderErrFlag = 0;
								s_MotorFaultFlag = 0;
								s_InitStepState = 0; //重新赋值步序标志位 直接送
								s_MotorZeroFlag = 0; //2022.9.4
								if (s_SewResetStep > 1)  //2024.2.17
								{
									//s_SewStartStep = s_SewResetStep - 1; //返回上一步   2024.2.17 fhn
									//s_SewingStep = s_SewResetStep - 1; //2022.8.7
									//s_SewEndStep = s_SewResetStep - 1;
                                    
                                    s_SewResetStartStep=s_SewResetStep - 1;
                                    s_SewResetEndStep=s_SewResetStep - 1;
                                    s_SewResetStep = s_SewResetStep - 1; 
                                    s_StepTecMode = NoTeching;//s_StepTecModeBack;	//将模式设置成 联合（自动）

								}
								else
								{
									//s_SewStartStep = 0; //返回上一步
									//s_SewEndStep = 0;
                                    
                                    s_SewResetStartStep=1;
                                    s_SewResetEndStep=1;
                                    s_StepTecMode=s_StepTecModeBack;
								}
								s_StopFlag = 0;   // 模式标志位 0是单步
						//		s_StepTecMode = NoTeching;//s_StepTecModeBack;	//将模式设置成 联合（自动）

								if (s_SpecialAlarmType == 2)
								{
									s_SpecialAlarmType = 0;
								}
								//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
								//     if((s_SigFaultFlag==0)&&(s_SpecialAlarmType==0))//2022.10.14
								{
									s_SewWorkState = 1;
								}

							}
						}
					}
					else if (s_MotorZeroFlag == 1) //归零超时故障
					{
						s_MotorZeroFlag = 0; //2022.9.4

						if (s_StepTecModeBack == MachTecAction)
						{
							s_MotorOutFlag = 0;
							s_EncoderErrFlag = 0;
							s_MotorFaultFlag = 0;
							s_InitStepState = 0; //重新赋值步序标志位 直接送
							s_MotorZeroFlag = 0; //2022.9.4
							s_SewStartStep = s_SewingStep;
							s_SewEndStep = s_SewingStep;
							s_StopFlag = 0;   // 模式标志位 0是单步
							s_StepTecMode = MachTecAction;	//将模式设置成 联合（自动）
							s_SewWorkState = 0;

							//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
						}
						else
						{
							s_MotorOutFlag = 0;
							s_EncoderErrFlag = 0;
							s_MotorFaultFlag = 0;
							s_InitStepState = 0; //重新赋值步序标志位 直接送
						//	s_SewStartStep = s_SewResetStep;
						//	s_SewEndStep = s_SewResetStep;
                            
                                                            //2024.2.17
                                s_SewResetStartStep=s_SewResetStep;
                                s_SewResetEndStep=s_SewResetStep;
							s_StopFlag = 0;   // 模式标志位 0是单步
							s_StepTecMode = s_StepTecModeBack;	//将模式设置成 联合（自动）
							s_SewWorkState = 0;

							//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
						}

					}
				}
				else  //继续
				{
					//失步，编码器故障   //s_SewResetStep 基本复位和 测试校准   归零超时
					if ((s_MotorOutFlag == 1) || (s_EncoderErrFlag == 1))// || (s_MotorZeroFlag == 1))
					{
						//获取当前位置
						iMotorPosf =  MotorControl_GetPosition(s_QueryMotorID);
						MotorControl_WaitWhileActive(s_QueryMotorID);
						//编码器数据读取
						iMotorEdPos = Get_Encoder(s_QueryMotorID) + EncMendValue[s_QueryMotorID];
                        
                        if(iMotorEdPos>0x8000)  //2023.4.18
                        {
                          iMotorEdPos=-(0xffff-iMotorEdPos);
                        
                         }  
						//继续进行  当前的重新做
						//编码器的值送到位置
						//获取当前位置

                        if(s_QueryMotorID==SewPlateMotor)  //2023.3.16
                        {
						    if (JudgeStepDir(s_QueryMotorID) == 1)
                            {                          
                                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (-iMotorEdPos * SewCLK / 1000));
                            }
                            else
                            {
                                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (iMotorEdPos * SewCLK / 1000));
                            }                        
                        
                        }  
                        else   
                        {  
                            if (JudgeStepDir(s_QueryMotorID) == 1)
                            {
                                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (-iMotorEdPos * 10 / 25));
                            }
                            else
                            {
                                MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (iMotorEdPos * 10 / 25));
                            }
                        }
						//MotorControl_SetParam(s_QueryMotorID,Powerstep01_1_ABS_POS,(iMotorEdPos*10/25));
						MotorControl_WaitWhileActive(s_QueryMotorID);
						iMotorPosf =  MotorControl_GetPosition(s_QueryMotorID);

						//2022.9.14
						//缝齿电机 编码器故障
						if ((s_EncoderErrFlag == 1) && (s_QueryMotorID == SewPlateMotor))
						{
							//缝齿电机 编码器故障
							s_MotorOutFlag = 0;
							s_EncoderErrFlag = 0;
							s_MotorFaultFlag = 0;
							//	s_InitStepState = 0; //重新赋值步序标志位 直接送
							s_MotorZeroFlag = 0; //2022.9.4
							s_StopFlag = 0;   // 模式标志位 0是单步  1-       ???

							if (s_SewingMode == IsSewing ) //如果现在正在缝
							{
								//2022.9.17
								MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
								MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2); //速度恢复 2023.4.18
                                s_SewPinRunPro=1;//2023.12.30
                                iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2; // 缝头机速度                              
							}
							//恢复缝头模式
							s_StepTecMode = MachTecAction;
							s_SewMotorWaitFlag = 1;
							s_SewMotorContinuFlag = 1; //2022.10.13


						}
						else
						{
							if (s_StepTecModeBack == MachTecAction)
							{
								s_MotorOutFlag = 0;
								s_EncoderErrFlag = 0;
								s_MotorFaultFlag = 0;
								s_InitStepState = 0; //重新赋值步序标志位 直接送
								s_MotorZeroFlag = 0; //2022.9.4
								s_SewStartStep = s_SewingStep;
								s_SewEndStep = s_SewingStep;
								s_StopFlag = 0;   // 模式标志位 0是单步
								s_StepTecMode = MachTecAction;	//将模式设置成 联合（自动）
								s_SewWorkState = 0;
								if (s_SpecialAlarmType == 2)
								{
									s_SpecialAlarmType = 0;
								}
								//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
								s_SewMotorContinuFlag = 1; //2022.10.13

							}
							else
							{
								s_MotorOutFlag = 0;
								s_EncoderErrFlag = 0;
								s_MotorFaultFlag = 0;
								s_InitStepState = 0; //重新赋值步序标志位 直接送
						//		s_SewStartStep = s_SewResetStep;
						//		s_SewEndStep = s_SewResetStep;
                                
                                //2024.2.17
                                s_SewResetStartStep=s_SewResetStep;
                                s_SewResetEndStep=s_SewResetStep;
								s_StopFlag = 0;   // 模式标志位 0是单步
								s_StepTecMode = s_StepTecModeBack;	//将模式设置成 联合（自动）
								s_SewWorkState = 0;
								if (s_SpecialAlarmType == 2)
								{
									s_SpecialAlarmType = 0;
								}
								//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
								s_SewMotorContinuFlag = 1; //2022.10.13

							}
						}
					}
					else if (s_MotorZeroFlag == 1) //归零超时故障
					{
						s_MotorZeroFlag = 0; //2022.9.4


						if (s_StepTecModeBack == MachTecAction)
						{
							s_MotorOutFlag = 0;
							s_EncoderErrFlag = 0;
							s_MotorFaultFlag = 0;
							s_InitStepState = 0; //重新赋值步序标志位 直接送
							s_MotorZeroFlag = 0; //2022.9.4
							s_SewStartStep = s_SewingStep;
							s_SewEndStep = s_SewingStep;
							s_StopFlag = 0;   // 模式标志位 0是单步
							s_StepTecMode = MachTecAction;	//将模式设置成 联合（自动）
							s_SewWorkState = 0;

							//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31

						}
						else
						{
							s_MotorOutFlag = 0;
							s_EncoderErrFlag = 0;
							s_MotorFaultFlag = 0;
							s_InitStepState = 0; //重新赋值步序标志位 直接送
					//		s_SewStartStep = s_SewResetStep;
					//		s_SewEndStep = s_SewResetStep;
                            
                                                            //2024.2.17
                                s_SewResetStartStep=s_SewResetStep;
                                s_SewResetEndStep=s_SewResetStep;
							s_StopFlag = 0;   // 模式标志位 0是单步
							s_StepTecMode = s_StepTecModeBack;	//将模式设置成 联合（自动）
							s_SewWorkState = 0;

							//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31

						}

					}
				}
			}
			else if (s_Type == 1)// 1.信号故障
			{
                //2023.9.2  重新开始，信号检测放在最前面
                if (s_StepTecModeBack == MachTecAction)
                {
						s_MotorOutFlag = 0;
						s_EncoderErrFlag = 0;
						s_MotorFaultFlag = 0;
						s_InitStepState = 0; //重新赋值步序标志位 直接送
						s_MotorZeroFlag = 0; //2022.9.4
                        s_SigFaultFlag = 0;  //2023.9.2  信号故障清零
						s_SewStartStep = s_SewingStep;
						s_SewEndStep = s_SewingStep;
						s_StopFlag = 0;   // 模式标志位 0是单步
						s_StepTecMode = MachTecAction;	//将模式设置成 联合（自动）     
                        s_SewWorkState=0;
                }
                else
                {
						s_MotorOutFlag = 0;
						s_EncoderErrFlag = 0;
						s_MotorFaultFlag = 0;
						s_InitStepState = 0; //重新赋值步序标志位 直接送
					    s_SewResetStartStep	= s_SewResetStep;    //s_SewStartStep = s_SewResetStep;  2023.11.13
					    s_SewResetEndStep= s_SewResetStep;	//s_SewEndStep = s_SewResetStep;
						s_StopFlag = 0;   // 模式标志位 0是单步
                        s_SigFaultFlag = 0; //2023.9.2  信号故障清零
						s_StepTecMode = s_StepTecModeBack;	//将模式设置成 联合（自动）
						s_SewWorkState = 0;                
                
                }  
				/*
				  //获取外部信号
				  Get_ExitSignal(TempQueSgn.clongdata);

				  //将从外部读取的信号处理
				  TempQueSgn.longdata   = (TempQueSgn.longdata & ExtSignBit & CloSigErrorBit); //外部信号 取出需要检查的位数，再去除屏蔽的位号
				  //TempQueSgn.longdata = 0x01;
				  //外部信号  与  标准信号比较
				  if (TempQueSgn.longdata  !=  ExternStandard)
				  {
				      s_SewWorkState = 3;
				      BackLedLevel(s_LedLevelArr[1]);    //灯亮
				      TempErrID = TempQueSgn.longdata ^ ExternStandard; //去异或，不同的位=1
				      for (loop = 0; loop < 64; loop++)
				      {
				          //找出来哪一位是1  即找出哪一位错了
				          if ((TempErrID >> loop ) == 0x0000000000000001  )
				          {
				              cTempSigID[i] = loop;	//是否会数组溢出 cTempSigID[8]?
				              SigStatus++; // 异常
				              i++;
				          }
				      }
				      WorkInfo.SingalErrID=TempErrID;
				  }
				  else
				  {
				      WorkInfo.SingalErrID = 0;
				      SigStatus = 0;
				      s_SigCorrectState = 1;
				      s_SewWorkState = 1;
				      s_SigFaultFlag = 0;
				      memset(cTempSigID, 0, sizeof(cTempSigID) );

				      //BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
				  }
				*/


			}
			else if (s_Type == 2)//
			{
				/*
				if (s_ActionType == 0)// 0.继续进行
				{
					s_SpecialAlarmType = 0;
					s_SewWorkState = 1;


				}
				else// 1.重新开始
				{
					s_SpecialAlarmType = 0;
					s_SewWorkState = 1;
				}
				*/
			}
			else if (s_Type == 3)// 3.特殊故障（摆臂保护）
			{

				if (s_ActionType == 0)  //正常
				{
					s_SpecialAlarmType = 0;

					if ((s_MotorFaultFlag == 0) && (s_SigFaultFlag == 0)) //2022.10.14 &&(s_SpecialAlarmType==0))
					{
						s_SewWorkState = 1;
					}
				}

				if (s_ActionType == 1) // 落袜
				{
					s_SpecialAlarmType = 0;
					if ((s_MotorFaultFlag == 0) && (s_SigFaultFlag == 0)) //2022.10.14 &&(s_SpecialAlarmType==0))
					{
						s_SewWorkState = 1;
					}
					s_FallStockCount = SewSensInfo[25].cSens; //2022.9.19


				}
				if ((s_ActionType == 2))//摆臂保护   || (s_ActionType ==1))
				{
                  
                  //2024.5.19
                  if (s_ActionTypeSec == 1)// 1.重新开始
				 { //2024.5.19
                  
 					s_SpecialAlarmType = 0;  //2022.9.21
					//     if((s_MotorFaultFlag==0)&&(s_SigFaultFlag==0))//2022.10.14 &&(s_SpecialAlarmType==0))
					{
						s_SewWorkState = 1;
					}

					//获取当前位置
					iMotorPosf =  MotorControl_GetPosition(PlateLRMotor);
					MotorControl_WaitWhileActive(PlateLRMotor);
					//编码器数据读取
					iMotorEdPos = Get_Encoder(PlateLRMotor) + EncMendValue[PlateLRMotor];

					//继续进行  当前的重新做
					//编码器的值送到位置
					//获取当前位置
                    if(s_QueryMotorID==SewPlateMotor)  //2023.3.16
                   {
                        if (JudgeStepDir(s_QueryMotorID) == 1)
                        {                          
                            MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (-iMotorEdPos * SewCLK / 1000));
                        }
                        else
                        {
                            MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (iMotorEdPos * SewCLK / 1000));
                        }                        
                        
                    }  
                    else
                    {  
                        if (JudgeStepDir(PlateLRMotor) == 1)
                        {
                            MotorControl_SetParam(PlateLRMotor, Powerstep01_1_ABS_POS, (-iMotorEdPos * 10 / 25));
                        }
                        else
                        {
                            MotorControl_SetParam(PlateLRMotor, Powerstep01_1_ABS_POS, (iMotorEdPos * 10 / 25));
                        }
                    }
 					MotorControl_WaitWhileActive(PlateLRMotor);                   
					iMotorPosf =  MotorControl_GetPosition(PlateLRMotor);

						//恢复到初始位置  2022.7.29
						//获取当前位置 2022.7.29
						//	iMotorPos = (int16_t)( MotorControl_GetPosition(MotorID));
						//     StepMotoRunInfo[MotorId].MotorValueStart=iMotorPos;

					MotorControl_CmdGoTo(s_QueryMotorID, StepMotoRunInfo[PlateLRMotor].MotorValueStart); //在做动作
					MotorControl_WaitWhileActive(PlateLRMotor);   
                    
 							if (s_StepTecModeBack == MachTecAction)
							{
								s_MotorOutFlag = 0;
								s_EncoderErrFlag = 0;
								s_MotorFaultFlag = 0;
								s_InitStepState = 0; //重新赋值步序标志位 直接送


								if (s_SewingStep > 1) //2024.2.17
								{
									s_SewStartStep = s_SewingStep - 1; //返回上一步
									s_SewingStep = s_SewStartStep; //2022.8.7
									s_SewEndStep = s_SewingStep - 1;
                                    
                                    s_StepTecMode = NoTeching;//MachTecAction;	//将模式设置成 联合（自动）
								}
								else
								{
									s_SewStartStep = 1; //返回上一步
									s_SewEndStep = 1;
                                     s_StepTecMode=s_StepTecModeBack;
								}
								s_StopFlag = 0;   // 模式标志位 0是单步
						//		s_StepTecMode = NoTeching;//MachTecAction;	//将模式设置成 联合（自动）

								//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
								if (s_SpecialAlarmType == 2)
								{
									s_SpecialAlarmType = 0;
								}

								//         if((s_SigFaultFlag==0)&&(s_SpecialAlarmType==0))//2022.10.14
								{
									s_SewWorkState = 1;
								}
							}
							else
							{
								s_MotorOutFlag = 0;
								s_EncoderErrFlag = 0;
								s_MotorFaultFlag = 0;
								s_InitStepState = 0; //重新赋值步序标志位 直接送
								s_MotorZeroFlag = 0; //2022.9.4
								if (s_SewResetStep > 1)  //2024.2.17
								{
									//s_SewStartStep = s_SewResetStep - 1; //返回上一步   2024.2.17 fhn
									//s_SewingStep = s_SewResetStep - 1; //2022.8.7
									//s_SewEndStep = s_SewResetStep - 1;
                                    
                                    s_SewResetStartStep=s_SewResetStep - 1;
                                    s_SewResetEndStep=s_SewResetStep - 1;
                                    s_SewResetStep = s_SewResetStep - 1; 
                                    s_StepTecMode = NoTeching;//s_StepTecModeBack;	//将模式设置成 联合（自动）

								}
								else
								{
									//s_SewStartStep = 0; //返回上一步
									//s_SewEndStep = 0;
                                    
                                    s_SewResetStartStep=1;
                                    s_SewResetEndStep=1;
                                    s_StepTecMode=s_StepTecModeBack;
								}
								s_StopFlag = 0;   // 模式标志位 0是单步
						//		s_StepTecMode = NoTeching;//s_StepTecModeBack;	//将模式设置成 联合（自动）

								if (s_SpecialAlarmType == 2)
								{
									s_SpecialAlarmType = 0;
								}
								//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
								//     if((s_SigFaultFlag==0)&&(s_SpecialAlarmType==0))//2022.10.14
								{
									s_SewWorkState = 1;
								}

							}                   
                    
                  
                  
                  
                }
                else //s_ActionTypeSec=0 ,继续
                {  
					s_SpecialAlarmType = 0;  //2022.9.21
					//     if((s_MotorFaultFlag==0)&&(s_SigFaultFlag==0))//2022.10.14 &&(s_SpecialAlarmType==0))
					{
						s_SewWorkState = 1;
					}

					//获取当前位置
					iMotorPosf =  MotorControl_GetPosition(PlateLRMotor);
					MotorControl_WaitWhileActive(PlateLRMotor);
					//编码器数据读取
					iMotorEdPos = Get_Encoder(PlateLRMotor) + EncMendValue[PlateLRMotor];

					//继续进行  当前的重新做
					//编码器的值送到位置
					//获取当前位置
                    if(s_QueryMotorID==SewPlateMotor)  //2023.3.16
                   {
                        if (JudgeStepDir(s_QueryMotorID) == 1)
                        {                          
                            MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (-iMotorEdPos * SewCLK / 1000));
                        }
                        else
                        {
                            MotorControl_SetParam(s_QueryMotorID, Powerstep01_1_ABS_POS, (iMotorEdPos * SewCLK / 1000));
                        }                        
                        
                    }  
                    else
                    {  
                        if (JudgeStepDir(PlateLRMotor) == 1)
                        {
                            MotorControl_SetParam(PlateLRMotor, Powerstep01_1_ABS_POS, (-iMotorEdPos * 10 / 25));
                        }
                        else
                        {
                            MotorControl_SetParam(PlateLRMotor, Powerstep01_1_ABS_POS, (iMotorEdPos * 10 / 25));
                        }
                    }
					//MotorControl_SetParam(s_QueryMotorID,Powerstep01_1_ABS_POS,(iMotorEdPos*10/25));
					MotorControl_WaitWhileActive(PlateLRMotor);
					iMotorPosf =  MotorControl_GetPosition(PlateLRMotor);

					if (s_StepTecModeBack == MachTecAction)
					{
						s_MotorOutFlag = 0;
						s_EncoderErrFlag = 0;
						s_MotorFaultFlag = 0;
						s_InitStepState = 0; //重新赋值步序标志位 直接送
						s_MotorZeroFlag = 0; //2022.9.4
						s_SewStartStep = s_SewingStep;
						s_SewEndStep = s_SewingStep;
						s_StopFlag = 0;   // 模式标志位 0是单步
						s_StepTecMode = MachTecAction;	//将模式设置成 联合（自动）
						s_SewWorkState = 0;

						//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31

						s_SewMotorContinuFlag = 1; //2022.10.13

					}
					else
					{
						s_MotorOutFlag = 0;
						s_EncoderErrFlag = 0;
						s_MotorFaultFlag = 0;
						s_InitStepState = 0; //重新赋值步序标志位 直接送
						s_SewStartStep = s_SewResetStep;
						s_SewEndStep = s_SewResetStep;
						s_StopFlag = 0;   // 模式标志位 0是单步
						s_StepTecMode = s_StepTecModeBack;	//将模式设置成 联合（自动）
						s_SewWorkState = 0;

						//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
						s_SewMotorContinuFlag = 1; //2022.10.13

					}
                  }

				}
				else if (s_ActionType == 3)  //缝头机保护 缝头机位置
				{

					s_SpecialAlarmType = 0;
					if ((s_MotorFaultFlag == 0) && (s_SigFaultFlag == 0)) //2022.10.14 &&(s_SpecialAlarmType==0))
					{
						s_SewWorkState = 1;
					}

					//      if((s_SewWorkState ==1)&&(s_SewBigStep ==0)&&(s_SewingStep==0)&&(s_StepTecMode==NoTeching))   //
					//    {


					//    }

				}
				else if (s_ActionType == 4)  //缝头断线 2023.6.14
                {
                  	s_SpecialAlarmType = 0;
                 //   if(s_SewingMode!=NoSewing)  //2023.12.27   不在缝头状态，不设置为急停
                    //2025.8.10
                      if((s_SewingMode!=NoSewing)&&(s_SewBigStep<4)) 
                    {  
                      s_SewWorkState = 2; //停机 2023.6.18
                    }
                    else
                    {
                      if((s_SewWorkState==3)||(s_SewWorkState==2))
                      {  
                        if ((s_MotorFaultFlag == 0) && (s_SigFaultFlag == 0)) //2022.10.14 &&(s_SpecialAlarmType==0))
                        {
                            s_SewWorkState = 1;
                        }    
                      }
                     }  

                    /*
 							//缝齿电机 编码器故障
							s_MotorOutFlag = 0;
							s_EncoderErrFlag = 0;
							s_MotorFaultFlag = 0;
							//	s_InitStepState = 0; //重新赋值步序标志位 直接送
							s_MotorZeroFlag = 0; //2022.9.4
							s_StopFlag = 0;   // 模式标志位 0是单步  1-       ???

							if (s_SewingMode == IsSewing ) //如果现在正在缝
							{
								//2022.9.17
								MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
								MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2); //速度恢复 2023.4.18  先慢速
							}
							//恢复缝头模式
							s_StepTecMode = MachTecAction;
							s_SewMotorWaitFlag = 1;               
                       */     
//
                       if(s_ActionTypeSec==1)  //继续缝头
                       {  
                         
                            if ((s_MotorFaultFlag == 0) && (s_SigFaultFlag == 0)) //2022.10.14 &&(s_SpecialAlarmType==0))
                            {
                                s_SewWorkState = 1;
                            }                             
                            							//缝齿电机 编码器故障
							s_MotorOutFlag = 0;
							s_EncoderErrFlag = 0;
							s_MotorFaultFlag = 0;
							//	s_InitStepState = 0; //重新赋值步序标志位 直接送
							s_MotorZeroFlag = 0; //2022.9.4
							s_StopFlag = 0;   // 模式标志位 0是单步  1-       ???

							if (s_SewingMode == IsSewing ) //如果现在正在缝
							{
								//2022.9.17
								MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewCLKMul * SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd));  //缝齿电机的速度值 = 3 * 缝头电机
								MotorControl_CmdRun(SewingMotor, FORWARD, SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2); //速度恢复 2023.4.18
                                s_SewPinRunPro=1;//2023.12.30
                                iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                                iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2; // 缝头机速度
							}
							//恢复缝头模式
							s_StepTecMode = MachTecAction;
							s_SewMotorWaitFlag = 1;
							s_SewMotorContinuFlag = 1; //2022.10.13
                            //2023.12.27  
                       }
                
                }  
 				else if (s_ActionType == 5)  //缝头零位探头         
                {
                
                   	s_SpecialAlarmType = 0;
                    iSewSingCheck=0;//2025.8.10
           //2025.8.10         if(s_SewingMode!=NoSewing)  //2023.12.27   不在缝头状态，不设置为急停
                    //2025.8.10
                      if((s_SewingMode!=NoSewing)&&(s_SewBigStep<4)) //2023.12.27   不在缝头状态，不设置为急停
                    {  
                      s_SewWorkState = 2; //停机 2023.6.18
                    }
                    else
                    {
                      if((s_SewWorkState==3)||(s_SewWorkState==2))
                      {  
                        if ((s_MotorFaultFlag == 0) && (s_SigFaultFlag == 0)) //2022.10.14 &&(s_SpecialAlarmType==0))
                        {
                            s_SewWorkState = 1;
                        }    
                      }
                    }                 
                }  
                
                
			}
			else if (s_Type == 4)
			{
				/*
				if (s_ActionType == 0)// 0.继续进行
				{
					s_SpecialAlarmType = 0;
					s_SewWorkState = 1;
				}
				else// 1.重新开始
				{
					s_SpecialAlarmType = 0;
					s_SewWorkState = 1;
				}
				*/
			}


			AutoSendAck();
			break;

		case CMD_SENDFILE_START:  //11 - 发送文件数据开始(接收)

			//文件类型     1.应用程序升级文件
			s_Type = s_cRecvDataBuf[0];
			//文件大小
			s_Size = s_cRecvDataBuf[1] + s_cRecvDataBuf[2] * 256 + s_cRecvDataBuf[3] * 256 * 256;
			//版本号(3B)
			memcpy(s_DevAppVer, s_cRecvDataBuf + 4, 3);
			s_DataPkgID = 0;     //ID备份清零
			s_DataExceptionFlag = 0;     //无异常
			break;

		case CMD_SENDFILE_ON:  // 12 - 发送文件数据(接收)

			//当前包号(2B)+文件数据(8B)
			iDataPkgID = s_cRecvDataBuf[0] + s_cRecvDataBuf[1] * 256; //包号
			if (iDataPkgID > 0)
			{
				if ((s_DataPkgID + 1) != iDataPkgID)
				{
					//数据异常
					s_DataExceptionFlag = 1;
					return;
				}
			}
			//接收到的数据为2048时写入片内flash，此时回复信息给主机
			memcpy(g_FileBuf + 8 * (iDataPkgID % 256), s_cRecvDataBuf + 2, 8); //对接收到的数据文件进行处理（将数据存入缓存数组）
			s_DataPkgID = iDataPkgID;
			break;

		case CMD_SENDFILE_END:  // 13 - 发送文件数据结束(接收)

			//文件类型(1B) + 文件大小(3B) + 版本号(3B) + CRC16(2B) + 预留(1B)
			//文件类型(1B)
			s_Type = s_cRecvDataBuf[0];
			//文件大小(3B)
			s_Size = s_cRecvDataBuf[1] + s_cRecvDataBuf[2] * 256 + s_cRecvDataBuf[3] * 256 * 256;
			//版本号(3B)
			memcpy(s_DevAppVer, s_cRecvDataBuf + 4, 3);
			// CRC16(2B)
			s_CRC16 = s_cRecvDataBuf[7] + s_cRecvDataBuf[8] * 256;
			//预留(1B)

			break;

		default:
			break;

	}

}

//CAN接收数据主处理
void RecvMassageHand(void)
{
	int iRet = 0;
	int i;

	switch (CanDataInfo.cRecvState)
	{
		case CMD_DEVHEART:  //设备心跳（回复主机）

			PRINTF("====== SEW APP  接收到心跳，回复====== ");
			break;

		case CMD_DEVREG:  //2-设备注册（回复主机）

			PRINTF("====== SEW APP  设备注册（回复主机）====== ");
			break;

		case CMD_DEVCTRL:  //设备控制指令（回复主机）

			PRINTF("====== SEW APP  设备控制指令（回复主机）======");
			SewCtrlWork();

			break;

		case CMD_ALARM:  //机器故障修复指令（回复主机）
			PRINTF("====== SEW APP  信号报警处理开始（回复主机）======");

			break;

		case CMD_SEWRESET:
			PRINTF("====== SEW APP  缝头复位（回复主机）======");

			break;

		case CMD_EMSTOP_REC://紧急停止、恢复、复位

			break;

		case CMD_SEWQUERY: //查询信息

			//PRINTF("======查询信息======");
			break;

		case CMD_SEWTEC:   //缝头工艺指令

			PRINTF("======缝头工艺指令======");
			break;


		case CMD_SEWCTRL:   //缝头动作控制

			PRINTF("======缝头动作控制======");

			/*
			0.缝头LED控制	0 LED灭 1 LED亮
			1.缝头穿线	0 缝头机 进 1 退
			2.缝头电机(耗时操作，结束有标记)缝头圈数 1字节
			3.缝头剪刀（控制缝头剪刀剪线）*/
			//缝头校准动作控制
			SewCheckCtrlWork();
			//缝头校准动作结束
			WorkInfo.cSewActionState = 0;
			break;

		case CMD_SEWPARA:	// 15 - 缝头参数下发

			//针筒针数 1字节
			//BasicInfo.iPinCaseAmount = s_cRecvDataBuf[1];
			if (s_Type == 0)
			{
				//写缝头参数到存储
				WriteBasicInfo(&BasicInfo);
			}
			break;


		case CMD_SENDFILE_START:    //发送文件数据开始 （回复主机）
			PRINTF("====== SEW APP  发送文件数据开始 （回复主机）======");
			WorkInfo.lngTimeCnt = OS_TimeMS;
			if (s_Type == 1)
			{
				PRINTF("======接收到应用程序文件，重启进入引导程序升级======");
                //2024.9.19  掉电无效
                WorkInfo.cPowerWorkState=0x55;
                WriteAllPowerSaveInfo(); 
				s_CpuReset = 1;
				DevSendFileStart_Send();
				IWDG_Sys_Reset_Secend(10);
			}
			else
			{
				PRINTF("======接收到数据类型:%d 文件 ======", s_Type);
				DevSendFileStart_Send();
			}
			break;

		case CMD_SENDFILE_ON:   //发送文件数据 （回复主机）
			if (s_Type == 1)
			{
				PRINTF("======接收到应用程序文件，退出======");
				break;
			}
			else if (s_Type == 2)   //缝头头参数
			{
				//短数据包在发送文件结束后写数据,上位机不等待接收数据
			}
			else if (s_Type == 3)   //缝头数据
			{
				if ((s_DataPkgID + 1) % 256 == 0)
				{
					PRINTF("====== SEW APP  发送文件数据 (数据包id:%d) （回复主机）缝头数据到达2048======", s_DataPkgID);
					//将数据写入FLASH
					iRet = WriteSewingFileData((s_DataPkgID + 1) / 256, g_FileBuf, 2048);
					DevSendFileData_Send(iRet, s_DataPkgID);
				}
			}
			else if (s_Type == 4)   //本地缝头灵敏度数据
			{
				//短数据包在发送文件结束后写数据,上位机不等待接收数据
			}
			else if (s_Type == 5)   //本地气阀配置数据
			{
				//短数据包在发送文件结束后写数据,上位机不等待接收数据
			}
			else
			{
				if ((s_DataPkgID + 1) % 256 == 0)
				{
					PRINTF("====== SEW APP  发送文件数据 (数据包id:%d) （回复主机）数据到达2048======", s_DataPkgID);
					//将数据写入FLASH
					iRet = WriteAllDataInfo(s_Type, (s_DataPkgID + 1) / 256, g_FileBuf, 2048);
					DevSendFileData_Send(iRet, s_DataPkgID);
				}
			}
			if (s_DataExceptionFlag == 1)//有数据异常中断
			{
				PRINTF("====== SEW APP  发送文件数据 （回复主机）有数据异常中断====== \n");
				s_DataExceptionFlag = 0;
				DevSendFileData_Send(1, s_DataPkgID);
			}
			break;

		case CMD_SENDFILE_END:  //发送文件数据结束（回复主机）
			PRINTF("====== SEW APP  发送文件数据结束 （回复主机）======");
			if (s_Type == 1)
			{
				PRINTF("======接收到应用程序文件，退出======");
				break;
			}
			else if (s_Type == 2)   //缝头头参数
			{
				PRINTF("======接收到缝头头参数结束======");
				//写缓存数据到Flash   31*8=248
				//if ((s_DataPkgID + 1) == 31) {}

				PRINTF("====== SEW APP  发送文件数据 (数据包id:%d) （回复主机）缝头头文件发送完毕======", s_DataPkgID);
				//将数据写入FLASH
				iRet = WriteSewingHeadData(g_FileBuf, sizeof(SEWTOEPARAM) + 0x20);
				DevSendFileData_Send(iRet, s_DataPkgID);
			}
			else if (s_Type == 3)   //缝头数据
			{
				if ((s_DataPkgID + 1) % 256 != 0)   //原本是(s_DataPkgID + 1) % 256 == 0 （错误）2022.01.05
				{
					//将剩余数据写入FLASH
					PRINTF("====== SEW APP  剩余缝头数据 DataPkgID:%d======", (s_DataPkgID + 1) % 256);
					iRet = WriteSewingFileData(((s_DataPkgID + 1) / 256) + 1, g_FileBuf, ((s_DataPkgID + 1) % 256) * 8);
					DevSendFileData_Send(iRet, s_DataPkgID);
				}
			}
			else if (s_Type == 4)   //缝头灵敏度参数
			{
				PRINTF("======接收到缝头灵敏度参数结束======");
				//if ((s_DataPkgID + 1) == 13){}   	//13*8=104

				PRINTF("====== SEW APP  发送文件数据 (数据包id:%d) （回复主机）缝头灵敏度文件发送完毕======", s_DataPkgID);
				//将数据写入FLASH
				iRet = WriteSewSensData(g_FileBuf, 256);
				DevSendFileData_Send(iRet, s_DataPkgID);
			}
			else if (s_Type == 5)   //气阀配置参数
			{
				PRINTF("======接收到气阀配置参数结束======");

				PRINTF("====== SEW APP  发送文件数据 (数据包id:%d) （回复主机）气阀配置参数文件发送完毕======", s_DataPkgID);
				//将数据写入FLASH
				iRet = WriteGasConfigData(g_FileBuf, 2048);
				DevSendFileData_Send(iRet, s_DataPkgID);
			}
			else
			{
				//将剩余数据写入FLASH
			}

			//判断数据是否正确 判断长度和CRC
			if (s_Size == (s_DataPkgID + 1) * 8)
			{
				PRINTF("======(APP)数据长度正确s_Size:%d======", s_Size);
				//判断数据CRC16
				if (s_CRC16 == GetParaCRC16(s_Type, s_Size))
				{
					PRINTF("======数据CRC正确======");
					iRet = 0;
				}
				else
				{
					PRINTF("======数据CRC不正确 s_CRC16:%d======", s_CRC16);
					iRet = 2;
				}
			}
			else
			{
				PRINTF("======数据长度不正确 s_Size:%d======", s_Size);
				iRet = 1;
			}
			//从片内flash读出数据进行CRC16校验
			if (iRet == 0)
			{
				PRINTF("====== SEW APP  发送文件数据结束（回复主机） 成功====== \n");
				DevSendFileEnd_Send(0);

				if (s_Type == 2)//缝头参数
				{
					ReadToeFileHead();//解析缝头文件头
					ReadToeParam();//解析缝头参数表
					//2022.8.30
					s_RepeatRan[0][2] = SewTeoFileContext.SewTeoParam.iSewRollNum; //2022.9.1 iSewTurnNum;   //缝头文件读取的循环参数（缝前翻袜次数）  需要循环几次
					s_RepeatRan[1][2] = SewTeoFileContext.SewTeoParam.iSlvSwingNum;   //缝头文件读取的循环参数（接袜筒摆动次数）  需要循环几次
			//2023.12.22		s_RepeatRan[2][2] = 0;
                    s_RepeatRan[2][2] = SewTeoFileContext.SewTeoParam.iSewTeoPrsNum;   //缝头文件读取的循环参数（缝头压袜次数）  需要循环几次 压环次数1  2023.12.22
					s_RepeatRan[3][2] = SewTeoFileContext.SewTeoParam.iSewTeoPrsNum;   //缝头文件读取的循环参数（缝头压袜次数）  需要循环几次
					s_RepeatRan[4][2] = SewTeoFileContext.SewTeoParam.iPrsPlateNum;   //缝头文件读取的循环参数（下筒压板顶袜次数）  需要循环几次
                    s_RepeatRan[7][2] = SewTeoFileContext.SewTeoParam.iSewTurnNum;   //缝后翻袜次数 2023.12.14
                    s_RepeatRan[8][2] = SewTeoFileContext.SewTeoParam.iSlvUDDis;   //缝后压环次数  2025.8.19    2025.8.21               
                    
                    
                    if(SewTeoFileContext.SewTeoParam.iSewType==2) //如果是盲缝就2次   2023.2.14
                    {
                        s_RepeatRan[5][2]=2; //2022.11.24
                    }
                    else
                    {  
                        s_RepeatRan[5][2]=1; //2022.11.24
                    }
                    
                    s_RepeatRan[6][2] = SewTeoFileContext.SewTeoParam.iSewCutNum;   //2023.3.21 剪线次数
                    
					//电机速度设定
					for (i = 0; i < 8; i++) //送最大速度，最小速度
					{
                       if((i==SewPlateMotor)&&(SewCLK==800))
                      {
                        if (SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed != 0)
                        {
                            MotorControl_SetParam(i, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed)); //设置电机默认速度  ？为什么不*SewZeroSp
                            MotorControl_WaitWhileActive(i);
                        }
                        MotorControl_SetParam(i, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotZeroSpeed*SewZeroSp)); //设置电机默认速度
                        MotorControl_WaitWhileActive(i);

                        WorkInfo.cMotoSpeedChange[i] = 0;      
                        
                      }
                      else
                      {
                            if (SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed != 0)
                            {
                                MotorControl_SetParam(i, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed)); //设置电机默认速度
                                MotorControl_WaitWhileActive(i);
                            }
                            MotorControl_SetParam(i, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotZeroSpeed)); //设置电机默认速度
                            MotorControl_WaitWhileActive(i);

                            WorkInfo.cMotoSpeedChange[i] = 0;
					    }
					}

				}
				else if (s_Type == 3)
				{
					ReadToeFileContext();//解析缝头所有数据
				}
				else if (s_Type == 4)	//缝头灵敏度参数
				{
					ReadSewSensInfo(SewSensInfo);	//读缝头灵敏度50组数据
				}
				else if (s_Type == 5)	//气阀配置参数
				{
					ReadGasConfigInfo(&GasConfigInfo);	//读气阀配置参数
				}
				CheckSewSysState();//判断系统文件是否完整
			}
			else
			{
				PRINTF("====== SEW APP  发送文件数据结束（回复主机） CRC16 错误====== \n");
				DevSendFileEnd_Send(iRet);
			}
			PRINTF("======== SEW APP  发送文件大小为:%d 的数据耗时:%d=========\n", s_Size, (OS_TimeMS - WorkInfo.lngTimeCnt));

			s_DataPkgID = 0;
			s_DataExceptionFlag = 0;

			break;

		default:
			break;

	}

	//将接收信息保存一份用于工艺判断
	CanDataInfo.cRecvState = 0;
}


//CAN通信处理
void ScanCanWork(void)
{
	//------------------------- 接收报文处理-------------------------//
	//关中断
	CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);
	//接收处理
	RecvMassageHand();
	//开中断
	CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);

	//缝头工艺处理
	SewTecWork();
}

//缝头工艺处理
void SewTecWork(void)
{
	//---------------------------接收的工艺报文处理----------------------//


	//如果需要等待缝头电机停止，这里只有绿色按钮按下，也就是启动的时候才置位
	if (s_SewMotorWaitFlag == 1)
	{
		s_SewMotorWaitFlag = 0;
		Powerstep01_1_WaitReach(SewPlateMotor); //等待电机到位

		if (s_StepTecMode != NoTeching) //单步 按急停会重做，恢复的时候状态还恢复 出问题
		{
			if (s_SewingStep == s_SewEndStep)
			{
				s_StepTecMode = NoTeching;
				s_SewWorkState = 1;		//将机器状态恢复空闲状态
				s_MotorFaultFlag = 0;  	//电机无故障
			}
		}
		return;
	}

	//缝头综合工艺动作
	if (s_StepTecMode == MachTecAction)
	{
        WorkInfo.cPowerWorkState=0xAA;  //掉电有效
		s_StepTecModeBack = MachTecAction;
		SewTechAction(s_SewStartStep, s_SewEndStep);
	}
	else if (s_StepTecMode == BasResetMode)
	{
        WorkInfo.cPowerWorkState=0x55;  //掉电无效
		s_StepTecModeBack = BasResetMode;
		//缝头基本复位动作
//		SewBasResetAction();
        SewBasResetAction(s_SewResetStartStep, s_SewResetEndStep); //2023.12.9
	}
	else if (s_StepTecMode == SewResetMode)
	{
        WorkInfo.cPowerWorkState=0x55;  //掉电无效
		s_StepTecModeBack = SewResetMode;
		//缝头复位 (01-15)动作
		ReadToeReset(s_ResetID + 3);
		SewResetAction(s_SewResetStartStep, s_SewResetEndStep);
	}
	else if (s_StepTecMode == SewCheckMode)
	{
        WorkInfo.cPowerWorkState=0x55;  //掉电无效
		s_StepTecModeBack = SewCheckMode;
		//缝头校准(24-36)动作
		ReadToeReset(s_ResetID );
	//	SewCheckAction(s_ResetID);  //2023.7.17
        SewCheckAction(s_SewResetStartStep, s_SewResetEndStep);
        
	}
/*
	if (WorkInfo.cPowerWorkState == 1)
	{
		WorkInfo.cPowerWorkState = 0;
		PowerDownSave();  //掉电保存
	}
*/
	//	if (s_StopFlag == 1) //在忙状态就灭
	//	{
	//		BackLedLevel(s_LedLevelArr[0]);   //灯灭
	//	}
}


//缝头复位工艺应答
int SewResetTechAck(void)
{
	u8 cType = s_SewResetTecData[0];
	u8 cResetID = s_SewResetTecData[1];	//缝头复位（大步号01-15）
	u8 cStep = s_SewResetTecData[2];//步序
	u8 cSewResetStartStep = s_SewResetTecData[2];//复位开始步序
	u8 cSewResetEndStep = s_SewResetTecData[3];//复位结束步序

	if (cType  == 1) // 1 代表复位正常动作
	{
    //  if(cResetID<=15) //2023.6.18  
      {  
		if ((cSewResetStartStep == (s_SewResetStep + 1)) || (cSewResetStartStep == 0))
		{
			s_StepTecMode = SewResetMode;
			s_ResetID = cResetID;	//对具体执行哪个缝头复位进行赋值
			s_SewResetStartStep = cSewResetStartStep; // 缝头复位开始步序赋值
			s_SewResetEndStep = cSewResetEndStep;	 // 缝头复位结束步序赋值
			s_SewStartStep = 0;  // 缝头复位01-15 把缝头工艺连续的开始步序清零
			s_SewEndStep = 0;	  // 缝头复位01-15 把缝头工艺连续的结束步序清零
			s_SewingStep = 0; 	  // 缝头复位01-15 把缝头工艺连续的步序清零
			s_InitStepState = 0; //重新赋值步序标志位 直接送

			s_SewResetState = 2;//2022.9.23

			if (s_SewResetStartStep == s_SewResetEndStep)
			{
				s_StopFlag = 0;
			}
			else
			{
				s_StopFlag = 1;
			}
            
		}
		else
		{
			return 1;
		}
        
        
      }
    //  else
    //  {
    //     return 1;
        
    //   }  
	}
	else if (cType  == 2) // 2 基本复位正常动作
	{          
      
		if ((cSewResetStartStep == (s_SewResetStep + 1)) || (cSewResetStartStep == 0))
		{
			s_StepTecMode = BasResetMode;
			s_ResetID = 0;	//对具体执行哪个缝头复位进行赋值
            
			s_SewResetStartStep = cSewResetStartStep; // 缝头复位开始步序赋值
			s_SewResetEndStep = cSewResetEndStep;	 // 缝头复位结束步序赋值
			s_SewStartStep = 0;  // 缝头复位01-15 把缝头工艺连续的开始步序清零
			s_SewEndStep = 0;	  // 缝头复位01-15 把缝头工艺连续的结束步序清零
			s_SewingStep = 0; 	  // 缝头复位01-15 把缝头工艺连续的步序清零
			s_InitStepState = 0; //重新赋值步序标志位 直接送
            
            
            
            s_SewWorkState = 1;  // 当前工作状态置成空闲             
            s_SigFaultFlag = 0;	//信号报警取消
            s_MotorFaultFlag = 0; //电机故障清除
            s_MotorZeroFlag = 0;  //电机超时故障清除
            s_MotorOutFlag = 0;  //电机失步故障取消
            s_EncoderErrFlag = 0; //电机编码器故障清除
            s_SpecialAlarmType = 0;	    //特殊故障报警
			s_SewResetState = 2;//2022.9.23
            
            

			if (s_SewResetStartStep == s_SewResetEndStep)
			{
				s_StopFlag = 0;
			}
			else
			{
				s_StopFlag = 1;
			}
            
		}
		else
		{
			return 1;
		}
        
        
 
      /*
 		if (cStep == (s_SewResetStep + 1))
		{
          	s_SewResetStepTotal = SewTeoFileContext.SewTeoStats.SewTeoItem[4].cItemStepNum; //当前步序中的动作复位步序
			if (cStep == (s_SewResetStepTotal + 1))
			{
				s_StepTecMode = NoTeching;
				s_SewResetStep = 0;		  // 把复位步序清零
				s_SewResetStartStep = 0;  //在执行时有赋值，结束清零
				s_SewResetEndStep = 0;

				s_SewBigStep = 0;  //  大步号清零
				s_SewResetState = 1;//2022.9.23
				s_SewRreFinshStep = cResetID; //2022.9.23
			}
			else
			{
				s_StepTecMode = BasResetMode;
				s_SewResetStartStep = cSewResetStartStep;
				s_SewResetEndStep = cSewResetEndStep;
				s_InitStepState = 0; //重新赋值步序标志位
				s_SewResetState = 2;//2022.9.23
			}
            
			s_SewWorkState = 1;  // 当前工作状态置成空闲
			s_SigFaultFlag = 0;	//信号报警取消
			s_MotorFaultFlag = 0; //电机故障清除
			s_MotorZeroFlag = 0;  //电机归零超时故障清除
			s_MotorOutFlag = 0;  //电机失步故障取消
			s_EncoderErrFlag = 0; //电机编码器故障清除
			s_SpecialAlarmType = 0;	    //特殊故障报警
		}
		else
		{
			return 1;
		}  
        */
      /*
		s_StepTecMode = BasResetMode;
		s_SewResetStep = cStep;                                
		s_SewWorkState = 1;  // 当前工作状态置成空闲
		s_SigFaultFlag = 0;	//信号报警取消
		s_MotorFaultFlag = 0; //电机故障清除
		s_MotorZeroFlag = 0;  //电机超时故障清除
		s_MotorOutFlag = 0;  //电机失步故障取消
		s_EncoderErrFlag = 0; //电机编码器故障清除
		s_SpecialAlarmType = 0;	    //特殊故障报警

		s_SewResetState = 2;//2022.9.23
      */
	}
	else if (cType  == 3) // 3 在复位过程中出现故障，跳过当步指令
	{
		if (cStep == (s_SewResetStep + 1))
		{   //2023.12.9
           	s_SewResetStepTotal = SewTeoFileContext.SewTeoStats.SewTeoItem[cResetID+3].cItemStepNum; //当前步序中的动作复位步序
			if (cStep == (s_SewResetStepTotal + 1))
			{
				s_StepTecMode = NoTeching;
				s_SewResetStep = 0;		  // 把复位步序清零
				s_SewResetStartStep = 0;  //在执行时有赋值，结束清零
				s_SewResetEndStep = 0;

				s_SewBigStep = 0;  //  大步号清零
				s_SewResetState = 1;//2022.9.23
				s_SewRreFinshStep = cResetID; //2022.9.23
			}
			else
			{
				s_StepTecMode = SewResetMode;
				s_SewResetStartStep = cSewResetStartStep;
				s_SewResetEndStep = cSewResetEndStep;
				s_InitStepState = 0; //重新赋值步序标志位
				s_SewResetState = 2;//2022.9.23
			}
            
			s_SewWorkState = 1;  // 当前工作状态置成空闲
			s_SigFaultFlag = 0;	//信号报警取消
			s_MotorFaultFlag = 0; //电机故障清除
			s_MotorZeroFlag = 0;  //电机归零超时故障清除
			s_MotorOutFlag = 0;  //电机失步故障取消
			s_EncoderErrFlag = 0; //电机编码器故障清除
			s_SpecialAlarmType = 0;	    //特殊故障报警
		}
		else
		{
			return 1;
		}
	}
	else if (cType  == 4) // 4 在复位过程重当步指令 4代表重复当步
	{
		if (cStep == s_SewResetStep)
		{
			s_StepTecMode = SewResetMode;
			s_SewResetStartStep = cSewResetStartStep;
			s_SewResetEndStep = cSewResetEndStep;
			s_StopFlag = 0;	 //缝头复位指令单步（回复上位机）
			s_InitStepState = 0; //重新赋值步序标志位 直接送

			s_SewResetState = 2;//2022.9.23
		}
		else
		{
			return 1;
		}
	}
 //====================================   
    
	else if (cType  == 5) // 5 缝头校准动作大步号（24-36）
	{
      /*
		s_StepTecMode = SewCheckMode;
		s_ResetID = cResetID;


		s_SewWorkState = 1;  // 当前工作状态置成空闲

		//2022.7.5
		s_SewResetStep = 1;
		s_SigFaultFlag = 0;	//信号报警取消
		s_MotorFaultFlag = 0; //电机故障清除
		s_MotorZeroFlag = 0;  //电机超时故障清除
		s_MotorOutFlag = 0;  //电机失步故障取消
		s_EncoderErrFlag = 0; //电机编码器故障清除
		s_SpecialAlarmType = 0;	    //特殊故障报警

		s_SewResetState = 2;//2022.9.23
        */
      
 		if ((cSewResetStartStep == (s_SewResetStep + 1)) || (cSewResetStartStep == 0))
		{
			s_StepTecMode = SewCheckMode;
			s_ResetID = cResetID;	//对具体执行哪个缝头复位进行赋值
			s_SewResetStartStep = cSewResetStartStep; // 缝头复位开始步序赋值
			s_SewResetEndStep = cSewResetEndStep;	 // 缝头复位结束步序赋值
	//		s_SewStartStep = 0;  // 缝头复位01-15 把缝头工艺连续的开始步序清零
	//		s_SewEndStep = 0;	  // 缝头复位01-15 把缝头工艺连续的结束步序清零
	//		s_SewingStep = 0; 	  // 缝头复位01-15 把缝头工艺连续的步序清零
			s_InitStepState = 0; //重新赋值步序标志位 直接送

			s_SewResetState = 2;//2022.9.23

			if (s_SewResetStartStep == s_SewResetEndStep)
			{
				s_StopFlag = 0;
			}
			else
			{
				s_StopFlag = 1;
			}
		}
		else
		{
			return 1;
		}     
      
	}

	return 0;

}


//缝头工艺应答
int SewTechAck(void)
{
	/*
	0 - 0x07-工艺综合(单步/自动)
	1 - 开始步序号
	2 - 结束步序号
	3 - 动作类型 0.正常工艺 1.故障跳过 2.重做当步
	4 - 循环结束标记		  0.不循环	1.循环
	*/
	//解析数据
	u8 cStepStart = s_SewTecData[1];//开始步序号
	u8 cStepEnd = s_SewTecData[2];//结束步序号
	u8 cActionType = s_SewTecData[3]; //动作类型
	u8 cCycleEndState = s_SewTecData[4]; //循环结束标记

	if (s_SewResetState == 1)
	{
		if (cStepStart != 1) //
		{
			return 1;
		}
		//		s_SewResetState = 0;
	}
	//循环结束标记 0.不循环 1.循环
	// 如果收到循环结束标记并且当前步序等于收到的结束步序 那么就是循环指令，可直接赋值
	if ((cCycleEndState == 1) && (cStepEnd == s_SewingStep))
	{
		s_StepTecMode = MachTecAction;//将模式设置成 联合（自动）
		s_SewStartStep = cStepStart;   //开始步序
		s_SewEndStep = cStepEnd;	  //结束步序
		s_InitStepState = 0; //重新赋值步序标志位 直接送

		s_SewResetState = 2;//2022.9.23
	}
	else
	{
		//2022.7.19 s_SewContiNun 结束可以连续位置·  s_SewEndStep   (s_SewEndStep + 1)  2022.8.7
		if ((cStepStart == s_SewingStep) || (cStepStart == (s_SewingStep + 1) || (s_SewingStep == s_SewContiNun)))
		{
			if (cActionType == 1) //出现故障，跳过当步时，把故障取消
			{
				s_SewWorkState = 1;  // 当前工作状态置成空闲
				s_SigFaultFlag = 0;	//信号报警取消
				s_MotorFaultFlag = 0; //电机故障清除
				s_MotorZeroFlag = 0;  //电机归零超时故障清除
				s_MotorOutFlag = 0;  //电机失步故障取消
				s_EncoderErrFlag = 0; //电机编码器故障清除
				s_SpecialAlarmType = 0;	    //特殊故障报警
			}
			s_StepTecMode = MachTecAction;	//将模式设置成 联合（自动）
			s_SewStartStep = cStepStart;   	//开始步序
			s_SewEndStep = cStepEnd;	  	//结束步序
			s_InitStepState = 0; //重新赋值步序标志位 直接送

			s_SewResetState = 2;//2022.9.23

			if (s_SewStartStep != s_SewEndStep) //切换到自动
			{
				s_StopFlag = 1;	// 模式标志位 1是自动

				BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.9.5
			}
		}
		else
		{
			return 1;
		}
	}
	return 0;
}

//缝头控制指令动作
void SewCtrlWork(void)
{
	int32_t value1 = 0 ;

	u8 cType = 0;
	u16 iTemp = 0;
	u8 cMotorId = 0;
	u8 cRevMtrCmd = 0;
	s16 iTargetPos = 0;
	u16 iMotorZoreState = 0;  //电机零位状态信息
	u8 Translate[4] = {0};//缝头气阀SPI通信数据发送数组 2022.6.24
	int iMotorPosf; //2023.5.7
    int iBusyCount=0;
    	bool value;  //2023.3.21    
      SIGNALDATAREG Tempsignal;
	//类型
	cType = s_SewCtrlData[0];

	//判断设备控制指令
	if (cType == 0x01)    // 1-电磁阀控制  2023.3.16 光数据更新
	{
	//	Translate[0] = ~s_SewCtrlData[1];
	//	Translate[1] = ~s_SewCtrlData[2];
	//	Translate[2] = ~s_SewCtrlData[3];
	//	Translate[3] = ~s_SewCtrlData[4]; //2022.6.23

		PRINTF("====== SEW APP  设备控制指令为电磁阀控制======");
//2023.3.16 		ChangeValveByData(Translate, 4); //2022.6.23
        
	}
	else if (cType == 0x02)	// 2-步进电机控制  要备份位置指令等
	{
		MotorWorkParSave();  //将电机工作速度备份
		MotorTestParSet();	 //写入新的速度 用于测试

		//低四位为具体命令 0x01正转-- 0x02反转-- 0x03归零-- 0x04往复-- 0x05启动-- 0x06停止-- 0x07零位
		s_RevMotorID = s_SewCtrlData[1] ;	   //电机ID
		cRevMtrCmd =  s_SewCtrlData[2];	//具体指令
		s_QueryMotorID = s_RevMotorID;			//用于上位机查询
                
          uint32_t abs_pos = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_ABS_POS);
          uint32_t el_pos = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_EL_POS);
          uint32_t mark = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_MARK);
          uint32_t speed = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_SPEED);
          uint32_t acc = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_ACC);
          uint32_t dec = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_DEC);
          uint32_t max_speed = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_MAX_SPEED);
          uint32_t min_speed = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_MIN_SPEED);
          uint32_t adc_out = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_ADC_OUT);
          uint32_t ocd_th = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_OCD_TH);
          uint32_t fs_spd = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_FS_SPD);
          uint32_t step_mode = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_STEP_MODE);
          uint32_t alarm_en = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_ALARM_EN);
          uint32_t gatecfg1 = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_GATECFG1);
          uint32_t gatecfg2 = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_GATECFG2);
          uint32_t status = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_STATUS);
          uint32_t config = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_CONFIG);
          uint32_t tval_hold = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_TVAL_HOLD);
          uint32_t tval_run = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_TVAL_RUN);
          uint32_t tval_acc = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_TVAL_ACC);
          uint32_t tval_dec = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_TVAL_DEC);
          uint32_t t_fast = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_T_FAST);
          uint32_t ton_min = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_TON_MIN);
          uint32_t toff_min = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_TOFF_MIN);
          uint32_t int_speed = Powerstep01_1_CmdGetParam(s_RevMotorID, Powerstep01_1_INT_SPD);
          PRINTF("abs_pos = 0x%0x", abs_pos);
          PRINTF("el_pos = 0x%0x", el_pos);
          PRINTF("mark = 0x%0x", mark);
          PRINTF("speed = 0x%0x", speed);
          PRINTF("acc = 0x%0x", acc);
          PRINTF("dec = 0x%0x", dec);
          PRINTF("max_speed = 0x%0x", max_speed);
          PRINTF("min_speed = 0x%0x", min_speed);
          PRINTF("adc_out = 0x%0x", adc_out);
          PRINTF("ocd_th = 0x%0x", ocd_th);
          PRINTF("fs_spd = 0x%0x", fs_spd);
          PRINTF("step_mode = 0x%0x", step_mode);
          PRINTF("alarm_en = 0x%0x", alarm_en);
          PRINTF("gatecfg1 = 0x%0x", gatecfg1);
          PRINTF("gatecfg2 = 0x%0x", gatecfg2);   
          PRINTF("status = 0x%0x", status);
          PRINTF("config = 0x%0x", config);
          PRINTF("tval_hold = 0x%0x", tval_hold);
          PRINTF("tval_run = 0x%0x", tval_run);
          PRINTF("tval_acc = 0x%0x", tval_acc);
          PRINTF("tval_dec = 0x%0x", tval_dec);
          PRINTF("t_fast = 0x%0x", t_fast);
          PRINTF("ton_min = 0x%0x", ton_min);
          PRINTF("toff_min = 0x%0x", toff_min);
          PRINTF ("int_speed = 0x%0x", int_speed);
		switch (cRevMtrCmd)
		{
			case 0x01 :  //使能失能
				EnaDisable(s_RevMotorID);
				break;

			case 0x02 :  //启动（角度）

				break;

			case 0x03 :  //立即停止
				//中断内处理
				break;

			case 0x04 :  //归零
				/*
				if (s_RevMotorID == 8) //缝头风门电机
				{
					WindSetHome();
				}
				else
				{
					MotorGoHome(s_RevMotorID);  //缝头链条里面用的
				}
				*/
				break;

			case 0x05 :  //启动（速度）

				break;

			case 0x06 :  //正转点动

				break;

			case 0x07 :  //反转点动

				break;

			case 0x08 :  //电机运动到目标位置
				iTargetPos = bytes2IntegerA(&s_SewCtrlData[3]);
				if (s_RevMotorID == 8) //缝头风门电机
				{
					WindPosCtrl(iTargetPos);
                                        //2024.10.4  掉电失效
                    WorkInfo.cPowerWorkState=0x55;
                    WriteAllPowerSaveInfoPower();   //初始化掉电数据
				}
				else if (s_RevMotorID == 0)
				{
					MotorControl_CmdRun(SewingMotor, FORWARD, iTargetPos);	//缝头电机以某个速度转动
                    s_SewPinRunPro=1;//2023.12.30
                    iSewSingCheck=0; // 缝头机探头检测时间 2025.8.9
                    iSewSingSpeed=SewTeoFileContext.SewTeoParam.iSewTeoMtrSpd/2; // 缝头机速度
                                        //2024.10.4  掉电失效
                    WorkInfo.cPowerWorkState=0x55;
                    WriteAllPowerSaveInfoPower();   //初始化掉电数据
				}
				else
				{
					iMotorZoreState = Get_MotorZore();	//获取外部信号信息
					iTemp = (0x0001 << s_RevMotorID);
					//判断该电机是否在0位
					if ((iMotorZoreState & iTemp ) == iTemp)
					{
						if (iTargetPos < 0) //为负数  2022.8.23
						{
							//设置位置为0
							MotorControl_SetParam(s_RevMotorID, Powerstep01_1_ABS_POS, 0);
							MotorControl_WaitWhileActive(s_RevMotorID);
						}
						else
						{
							MotorControl_CmdReleaseSw(s_RevMotorID, ACTION_RESET, FORWARD); //先找0点位置
							//超过一秒，报错
							if (TestMotorControl_WaitTimeActive(s_RevMotorID, 400) != 0) //2024.5.27 1000
							{
								MotorControl_CmdHardStop(s_RevMotorID);
							}
							else
							{
								//MotorControl_WaitWhileActive(MotorId);
								EncoderRst(s_RevMotorID); // 找到零点后清0编码器
							}
						}
					}
                    if(s_RevMotorID==PlateLRMotor)
                    { 
                      //2023.5.6  摆臂左右碰到限位要停
                   						//获取当前位置
						iMotorPosf =  MotorControl_GetPosition(s_RevMotorID);
						MotorControl_WaitWhileActive(s_RevMotorID);   
                        if (JudgeStepDir(s_RevMotorID) == 1)
                        { //反的对出来为负
                            MotorControl_CmdGoTo(s_RevMotorID, iTargetPos);
                            MotorControl_WaitWhileActive(s_RevMotorID);                       
                        }
                        else
                        {
                          if(iTargetPos>iMotorPosf) //往前走
                          {
                          
                             Get_ExitSignal(Tempsignal.clongdata);  //判断信号
                             if(((Tempsignal.longdata & SIGNAL10) == SIGNAL10))//||(iBusyCount>20000))
                             {
                                    MotorControl_CmdHardHiZ(PlateLRMotor);
                               //      break;
                              }  
                              else
                              {  
                                      MotorControl_CmdGoTo(s_RevMotorID, iTargetPos);
                                      while (value == TRUE)
                                 
                                     {
                                        iBusyCount++;
                                        CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // CAN中断关使能
                                        value = MotorControl_IsDeviceBusy(s_RevMotorID);
                                        CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // CAN中断开使能    
                                        Get_ExitSignal(Tempsignal.clongdata);
                                         if(((Tempsignal.longdata & SIGNAL10) == SIGNAL10))//||(iBusyCount>20000))
                                         {
                                            MotorControl_CmdHardHiZ(PlateLRMotor);
                                             break;
                                          }  
                                     
                                      }                                
                              }
                          
                           }  
                          else
                          {                          
                             MotorControl_CmdGoTo(s_RevMotorID, iTargetPos);
                             MotorControl_WaitWhileActive(s_RevMotorID);                            
                           }  
                        
                         }  
                    
                    }
                    //2023.5.6
                    else
                    {  
                        MotorControl_CmdGoTo(s_RevMotorID, iTargetPos);
                        MotorControl_WaitWhileActive(s_RevMotorID);
                    }
					//2022.8.23
					iMotorZoreState = Get_MotorZore();	//获取外部信号信息
					iTemp = (0x0001 << s_RevMotorID);
					//判断该电机是否在0位
					if ((iMotorZoreState & iTemp ) == iTemp)
					{
						if (iTargetPos < 0) //为负数  2022.8.23
						{
							//设置位置为0
							MotorControl_SetParam(s_RevMotorID, Powerstep01_1_ABS_POS, 0);
							MotorControl_WaitWhileActive(s_RevMotorID);
						}
					}
                    //2024.10.4  掉电失效
                    WorkInfo.cPowerWorkState=0x55;
                    WriteAllPowerSaveInfoPower();   //初始化掉电数据
				}
				break;

			case 0x09 :  //位置加
				iTargetPos = bytes2IntegerA(&s_SewCtrlData[3]);
				if ((s_RevMotorID != 8) && (s_RevMotorID != 0))
				{

				}
				break;
			case 0x0a :  //位置减
				iTargetPos = bytes2IntegerA(&s_SewCtrlData[3]);
				if ((s_RevMotorID != 8) && (s_RevMotorID != 0))
				{

				}
				break;
		}
		//MotorControl_WaitWhileActive(cMtrIDBkp);
		MotorTestParRelease();	//测试结束 重回电机工作速度
	}
	else if (cType == 0x03)	//判断控制类型是否为 3  --报警信号测试
	{
	}
	else if (cType == 0x04)
	{
	}
	else if (cType == 0x05)   //电机复位
	{
		cMotorId = s_SewCtrlData[1];
		switch (cMotorId)
		{
			case SewingMotor :  // 0 缝头电机

				//MotorControl_CmdGoUntil(SewingMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[SewingMotor].iMotZeroSpeed);
				if (s_SewingMode == NoSewing)
				{
					s_SewingMode = YarnRun; //2022.9.22
				}
				MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置
				TestMotorControl_WaitTimeActive(SewingMotor, 400);    //2024.5.27  
                
              				TestMotorControl_WaitTimeActive(SewingMotor, 50);   //2024.5.21
                            
             MotorControl_SetParam(SewingMotor, Powerstep01_1_ABS_POS, 0);  //2022.9.20 
            if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
            {
               MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置
               TestMotorControl_WaitTimeActive(SewingMotor, 400);    //2024.5.27 
            }          
            
            //2022.11.25
             MotorControl_CmdGoTo(SewingMotor, 10); //在做动作
             TestMotorControl_WaitTimeActive(SewingMotor, 600);        //       
                
                
                /*
				MotorControl_SetParam(SewingMotor, Powerstep01_1_ABS_POS, 0);  //2022.9.20
				if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
				{
					MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置

				}
             */
				MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关
                s_SewPinRunPro=0;//2023.12.30
				if (s_SewingMode == YarnRun)
				{
					s_SewingMode = NoSewing;
				}
				break;

			case TubeLRMotor:	// 1.号电机	倾斜电机（袜筒左右摆动）
				TubeLRMotorReset();
				break;

			case TubeUDMotor:// 2号电机	袜筒升降
				//if()  //2022.9.4

				//获取当前位置
				value1 =  MotorControl_GetPosition(TubeUDMotor);
				MotorControl_WaitWhileActive(TubeUDMotor);  
				//                //编码器数据读取
				//                value2= Get_Encoder(TubeUDMotor);
				// value1 = Powerstep01_1_GetPosition(deviceId);

				if ((Encoder_CHeck(TubeUDMotor, value1) == 0) && (value1 > 500))   //位置对
				{
					MotorControl_CmdGoTo(TubeUDMotor, 500);
                    MotorControl_WaitWhileActive(TubeUDMotor);
					//TestMotorControl_WaitTimeActive(TubeUDMotor,1000);   //2024.5.21  MotorControl_WaitWhileActive
				}
				TubeUDMotorReset();
				break;

			case TongsMotor:// 3号电机  抓手上下
				TongsMotorReset();
				break;

			case PlateLRMotor:// 4号电机 摆臂左右
				//获取当前位置 2022.9.4
				value1 =  MotorControl_GetPosition(PlateLRMotor);
				MotorControl_WaitWhileActive(PlateLRMotor);

				//                Encoder_CHeck(PlateLRMotor,value1);
				//                //编码器数据读取
				//                value2= Get_Encoder(PlateLRMotor);

				if ((Encoder_CHeck(PlateLRMotor, value1) == 0) && (value1 > 500))
				{
					MotorControl_CmdGoTo(PlateLRMotor, 200);
					MotorControl_WaitWhileActive(PlateLRMotor);
				}

				PlateLRMotorReset();
				break;

			case PlateUDMotor:// 5号电机 摆臂升降
                //2023.5.7
 				value1 =  MotorControl_GetPosition(PlateUDMotor);
				MotorControl_WaitWhileActive(PlateUDMotor);
				//                //编码器数据读取
				//                value2= Get_Encoder(TubeUDMotor);
				// value1 = Powerstep01_1_GetPosition(deviceId);

				if ((Encoder_CHeck(PlateUDMotor, value1) == 0) && (value1 > 500))
				{
					MotorControl_CmdGoTo(PlateUDMotor, 500);
					MotorControl_WaitWhileActive(PlateUDMotor);
				}             
         
				PlateUDMotorReset();
				break;

			case PlateArmMotor:// 6号电机 翻盖电机
				PlateArmMotorReset();
				break;

			case SewPlateMotor:// 7号电机 缝齿电机
				SewPlateMotorReset();
				break;

			case WindMotor://8 风门电机
				TestWindSetHome();  //2023.8.4
				break;
                

		}
                            //2024.10.4  掉电失效
        WorkInfo.cPowerWorkState=0x55;
        WriteAllPowerSaveInfoPower();   //初始化掉电数据
	}
	else if (cType == 0x06)   //2022.8.15 袜机工艺用气阀
	{
		/*
		Translate[0] = TestSaveBuf[0];   //恢复前面24个
		Translate[1] = TestSaveBuf[1];
		Translate[2] = TestSaveBuf[2];

		Translate[3] = ~s_SewCtrlData[1]; //2022.6.23
		//TestSaveBuf[3] = ~s_SewCtrlData[1];    //光控制最后8个，前面24个保持


		//PRINTF("====== SEW APP  设备控制指令为电磁阀控制======");
		ChangeValveByData(Translate, 4); //2022.6.23
		 */

	}
	else if (cType == 0x07)   //缝头测试   ？？？
	{
		cMotorId = s_SewCtrlData[1];//7号电机 缝盘
		if (cMotorId == 7)
		{
			MotorControl_CmdGoHome(cMotorId);
			MotorControl_WaitWhileActive(cMotorId);
			EncoderRst(SewPlateMotor);
			s_Encoder[SewPlateMotor] = 0;
			SewPlateMovePos = SewTeoFileContext.SewTeoParam.iSewFirst0Pos;//缝前第一针
			s_SewNeedleCount = 0 ;
		}
	}
	else if (cType == 0x0f)	  //判断是否为重启
	{
		PRINTF("====== SEW APP  设备控制指令为重启======");
        //2024.9.19  掉电无效
        WorkInfo.cPowerWorkState=0x55;
        WriteAllPowerSaveInfo(); 
		s_CpuReset = 1;
		IWDG_Sys_Reset_Secend(1);
	}

}

//缝头校准动作控制
void SewCheckCtrlWork(void)
{
	u8 iType  = s_SewCheckCtrlData[0];
	u8 cCtrlData = s_SewCheckCtrlData[1];
    /*  2023.9.8  放中断里
	if (iType == 0)
	{
		// 1.缝头LED控制	0 LED灭 1 LED亮
		if (cCtrlData == 0)
			BackLedLevel(s_LedLevelArr[0]);   //灯灭
		else
			BackLedLevel(s_LedLevelArr[1]);    //灯亮
	}
	else 
    */
    if (iType == 1)
	{
		// 2.缝头穿线	0 缝头机 进 1 退
		if (cCtrlData == 0)
		{
			DoActionEV(142, 0);
			DoActionEV(143, 1);
			DelayMS(200);
		}
		else
		{
			DoActionEV(142, 1);
			DoActionEV(143, 0);
			DelayMS(200);
		}
	}
	else if (iType == 2)
	{
      //2025.10.28  急停不能动
       if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开 2023.6.4
      { 
		// 3.缝头电机(耗时操作，结束有标记)缝头圈数 1字节
      		s_QueryMotorID = SewingMotor;  //用于上位机查询当前电机ID时使用  2023.5.25
		if (JudgeStepDir(SewingMotor) == 1)
		{
			//return(-value);
			MotorControl_SetParam(SewingMotor, Powerstep01_1_ABS_POS, 0);
		}
		else
		{
			MotorControl_SetParam(SewingMotor, Powerstep01_1_ABS_POS, 0);
		}

		DelayMS(100);
        //慢速  2023.3.26  一半的缝头速度  200
		// MotorControl_SetParam(SewingMotor, Powerstep01_1_MAX_SPEED, 0);     
         //2023.3.26   
         MotorControl_SetParam(SewingMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(200));           
       		MotorControl_WaitWhileActive(SewingMotor);     
            //2023.6.23  
            s_SewingModeTemp=s_SewingMode; 
	//	if (s_SewingMode == NoSewing)
		{
			s_SewingMode = YarnRun; //2022.9.22
		}
		MotorControl_CmdGoTo(SewingMotor, cCtrlData * 400);
		MotorControl_WaitWhileActive(SewingMotor);
                
  //2023.4.28  复位      
        
            MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置
            MotorControl_WaitTimeActive(SewingMotor, 2000);   //2023.5.25   2000
            
            MotorControl_SetParam(SewingMotor, Powerstep01_1_ABS_POS, 0);  //2022.9.20 
            if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
            {
               MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置
               MotorControl_WaitTimeActive(SewingMotor, 2000);
            }          
            
            //2022.11.25
             MotorControl_CmdGoTo(SewingMotor, 10); //在做动作
             MotorControl_WaitTimeActive(SewingMotor, 1000);
         //    
        
		MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.9.10
        s_SewPinRunPro=0;//2023.12.30
//		if (s_SewingMode == YarnRun)
//		{
//			s_SewingMode = NoSewing;
//		}
         s_SewingMode=s_SewingModeTemp; //2023.6.23
        //2023.3.26
        MotorControl_SetParam(SewingMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(450));                 
        MotorControl_WaitWhileActive(SewingMotor);
      }
        
	}
	else if (iType == 3)
	{
		// 4.缝头剪刀（控制缝头剪刀剪线
		DoActionEV(144, 1);
		DelayMS(300);
		DoActionEV(144, 0);
	}
    //2024.2.28  缝头一直转
    else if(iType == 4)
    {     //2025.10.28
       if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开 2023.6.4
       {       
          s_QueryMotorID = SewingMotor;  //用于上位机查询当前电机ID时使用  2023.5.25
          if(cCtrlData!=0)
          {  
              MotorControl_SetParam(SewingMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(450));           
                MotorControl_WaitWhileActive(SewingMotor);     
                //2023.6.23 
                if(s_SewingMode!=YarnRun)   //2025.10.26   连续按恢复不了
                {  
                    s_SewingModeTemp=s_SewingMode; 
                }
        //	if (s_SewingMode == NoSewing)
            {
                s_SewingMode = YarnRun; //2022.9.22
            }
            MotorControl_CmdRun(SewingMotor, FORWARD, 200);//快速
        //	MotorControl_CmdGoTo(SewingMotor, cCtrlData * 400);
            //MotorControl_WaitWhileActive(SewingMotor);   
            
          }  
          else
          {
               MotorControl_CmdHardStop(SewingMotor); //缝头电机停止
               MotorControl_WaitTimeActive(SewingMotor, 1000);
      //2023.4.28  复位      
            
                MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置
                MotorControl_WaitTimeActive(SewingMotor, 500);   //2023.5.25   2000
                
                MotorControl_SetParam(SewingMotor, Powerstep01_1_ABS_POS, 0);  //2022.9.20 
                if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
                {
                   MotorControl_CmdReleaseSw(SewingMotor, ACTION_RESET, FORWARD); //先找0点位置
                   MotorControl_WaitTimeActive(SewingMotor, 500);
                }          
                
                //2022.11.25
                 MotorControl_CmdGoTo(SewingMotor, 10); //在做动作
                 MotorControl_WaitTimeActive(SewingMotor, 500);
             //    
            
            MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.9.10
            s_SewPinRunPro=0;//2023.12.30
    //		if (s_SewingMode == YarnRun)
    //		{
    //			s_SewingMode = NoSewing;
    //		}
             s_SewingMode=s_SewingModeTemp; //2023.6.23
            //2023.3.26
            MotorControl_SetParam(SewingMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(450));                 
            MotorControl_WaitWhileActive(SewingMotor);      
          }  
       }
    }  
}

//CAN 发送数据
//解析CAN口数据 扩展帧 11bit(标准ID状态位)+18bit(数据位)
//11bit(标准ID状态位) 高5bit为设备地址 11111 低6bit为协议Cmd 111111
int CAN_SendData(u8 *bSendBuf, u8 cLen)
{
	int i = 0;

	unsigned int iID = 0;
	unsigned int iCANIDBit = 0;
	unsigned int iCANDataBit = 0;
	CanTxMsg TxMessage;
	uint8_t TransmitMailbox = 0;

	//对29bit的id进行数据解析
	//b =(int)(( pBuf[0] & 0xff )|((pBuf[1] & 0xff)<<8));
	//	iCANIDBit = (((u32)(bSendBuf[0] & 0x1f) << 6) | ((u32)(bSendBuf[1] & 0x3f)));
	//主机发送ID-0x01(0x02),从机回复ID-0x11(0x12)
	iCANIDBit = (((u32)((bSendBuf[0] | 0x10) & 0x1f) << 6) | ((u32)(bSendBuf[1] & 0x3f))); // 2022.9.22 高位为1 返回
	iCANDataBit = (((u32)(bSendBuf[3] & 0xff) << 8) | ((u32)(bSendBuf[2] & 0xff)));
	iID = ((((u32)(iCANIDBit & 0x07ff)) << 18) + ((u32)(iCANDataBit & 0xffff)));

	//CAN数据帧
	//TxMessage.ExtId = 0x00A1;  //   18位(过滤)
	TxMessage.ExtId = iID;
	TxMessage.IDE = CAN_ID_EXT; //29位  有扩展位 用的是ExtId 29位   CAN_ID_STD 标准模式时候，用的是11位的 StdId
	TxMessage.RTR = CAN_RTR_DATA; //有数据位
	TxMessage.DLC = 8;
	memcpy(TxMessage.Data, bSendBuf + 4, 8);//后字节数据
	TransmitMailbox = CAN_Transmit(CAN1, &TxMessage);
	while ((CAN_TransmitStatus(CAN1, TransmitMailbox) != CANTXOK) && (i != 0xFFFF))
	{
		i++;
		if (i > 10000)
		{
			//Can总线发送超时
			return 1;
		}
	}
	//state1= CAN1->TSR;  //发送状态成功否
	//state1=CAN1->ESR;//错误码 80030
	Delayms(1);
	return 0;
}
int CAN_SendDataEV(u8 *bSendBuf, u8 cLen) //2023.2.26
{
	int i = 0;

	unsigned int iID = 0;
	unsigned int iCANIDBit = 0;
	unsigned int iCANDataBit = 0;
	CanTxMsg TxMessage;
	uint8_t TransmitMailbox = 0;

	//对29bit的id进行数据解析
	//b =(int)(( pBuf[0] & 0xff )|((pBuf[1] & 0xff)<<8));
	//	iCANIDBit = (((u32)(bSendBuf[0] & 0x1f) << 6) | ((u32)(bSendBuf[1] & 0x3f)));
	//主机发送ID-0x01(0x02),从机回复ID-0x11(0x12)
	iCANIDBit = (((u32)((bSendBuf[0]) & 0x1f) << 6) | ((u32)(bSendBuf[1] & 0x3f))); // 2022.9.22 高位为1 返回
	iCANDataBit = (((u32)(bSendBuf[3] & 0xff) << 8) | ((u32)(bSendBuf[2] & 0xff)));
	iID = ((((u32)(iCANIDBit & 0x07ff)) << 18) + ((u32)(iCANDataBit & 0xffff)));

	//CAN数据帧
	//TxMessage.ExtId = 0x00A1;  //   18位(过滤)
	TxMessage.ExtId = iID;
	TxMessage.IDE = CAN_ID_EXT; //29位  有扩展位 用的是ExtId 29位   CAN_ID_STD 标准模式时候，用的是11位的 StdId
	TxMessage.RTR = CAN_RTR_DATA; //有数据位
	TxMessage.DLC = 8;
	memcpy(TxMessage.Data, bSendBuf + 4, 8);//后字节数据
	TransmitMailbox = CAN_Transmit(CAN1, &TxMessage);
	while ((CAN_TransmitStatus(CAN1, TransmitMailbox) != CANTXOK) && (i != 0xFFFF))
	{
		i++;
		if (i > 10000)
		{
			//Can总线发送超时
			return 1;
		}
	}
	//state1= CAN1->TSR;  //发送状态成功否
	//state1=CAN1->ESR;//错误码 80030
	Delayms(1);
	return 0;
}
//自动发送应答
void AutoSendAck(void)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//设备指令
	bSendBuf[n++] = s_Cmd;
	//指令类型
	bSendBuf[n++] = s_Type;
	//返回状态(1B) 0-正常  1-255 其他
	bSendBuf[n++] = 0x00;

	// 预留(8B)
	n = n + 8;

	//发送
	CAN_SendData(bSendBuf, n);
}


/*
1-心跳
S->C 设备地址+设备指令
C->S 设备地址+设备指令          返回状态(1B)+版本号(3B)+设备状态(2B)+预留(4B)
*/
//设备接收到心跳请求发送
void DevHeartBeat_Send(void)
{
	u8 n = 0;
	long lngTemp = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//设备指令
	bSendBuf[n++] = CMD_DEVHEART;
	//指令类型(1B)
	bSendBuf[n++] = 1;
	//返回状态(1B) 0-正常  1-255 其他
	bSendBuf[n++] = 0x00;
	//版本号(3B) s_DevVer
	lngTemp = atoi(SOFTWAREVER);
	bSendBuf[n++] = lngTemp / 10000;
	bSendBuf[n++] =  (lngTemp / 100) % 100;
	bSendBuf[n++] =  lngTemp % 100;
	//针数 1字节
	bSendBuf[n++] = BasicInfo.iPinCaseAmount;
	//当前缝头动作状态
	bSendBuf[n++] = WorkInfo.cSewActionState;
	//当前缝头模式
	bSendBuf[n++] = WorkInfo.cSewCurrMode;
	//当前缝头系统文件状态
	bSendBuf[n++] = WorkInfo.cSewSysState;
    //逻辑版本号
    bSendBuf[n++] =*(vu8 *)(Bank1_SRAM1_ADDR + VERAddr); //2023.7.13 2023.9.11  2023.11.1  VERAddr; //2023.7.13
	// 预留(1B)
	n = n + 1;

	//发送
	CAN_SendData(bSendBuf, n);
}

// 2 - 设备注册
//S->C 设备地址 + 设备指令
//C->S 设备地址 + 设备指令          返回状态(1B) + 设备序列号(6B) + 设备状态(2B) + 预留(1B)
// 2-设备注册（回复主机）
void DevRegistert_Send(void)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//设备指令
	bSendBuf[n++] = CMD_DEVREG;
	//返回状态(1B) 0-正常  1-255 其他
	bSendBuf[n++] = 0x00;
	//设备序列号(6B)
	memcpy(bSendBuf + n, s_DevSID, 6);
	n = n + 6;
	//设备状态(2B)
	bSendBuf[n++] = 0x00;
	bSendBuf[n++] = 0x00;
	// 预留(1B)
	bSendBuf[n++] = 0x00;

	//发送
	CAN_SendData(bSendBuf, n);
}

// 3 - 设备控制指令
//S->C 设备地址 + 设备指令          指令类型(1B) + 指令具体动作(9B)
//C->S 设备地址 + 设备指令          返回状态(1B) + 指令类型(1B) + 预留(8B)
//设备控制指令（回复主机）
void DevControlCmd_Send(void)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//设备指令 -- 控制指令
	bSendBuf[n++] = CMD_DEVCTRL;
	//指令类型(1B)
	bSendBuf[n++] = s_Type;
	//返回状态(1B) 0-正常  1-255 其他
	bSendBuf[n++] = 0x00;
	// 预留(8B)
	memcpy(bSendBuf + n, s_ExitSignalData, 8);
	n = n + 8;
	//发送
	CAN_SendData(bSendBuf, n);
}


/*
11-发送文件开始
S->C 设备地址+设备指令          文件类型(1B)+文件大小(3B)+版本号(3B)+预留(3B)
C->S 设备地址+设备指令          返回状态(1B)+文件类型(1B)+版本号(3B)+预留(5B)

12-发送文件数据
S->C 设备地址+设备指令          当前包号(2B)+文件数据(8B)
C->S 设备地址+设备指令          返回状态(1B)+文件类型(1B)+当前包数(3B)+预留(5B)(发送1000包返回一次，包数不一致重新发送)

13-发送文件结束
S->C 设备地址+设备指令          文件类型(1B)+文件大小(3B)+版本号(3B)+CRC16(2B)+预留(1B)
C->S 设备地址+设备指令          返回状态(1B)+文件类型(1B)+版本号(3B)+预留(5B)
*/

//11 C->S 设备地址+设备指令         返回状态(1B)+文件类型(1B)+版本号(3B)+预留(5B)
void DevSendFileStart_Send(void)
{
	u8 n = 0;
	long lngTemp = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//设备指令
	bSendBuf[n++] = CMD_SENDFILE_START;
	//返回状态(1B) 0-正常  1-255 其他
	bSendBuf[n++] = 0x00;
	//文件类型(1B)
	bSendBuf[n++] = 0x00;
	//版本号(3B)
	lngTemp = atoi(SOFTWAREVER);
	bSendBuf[n++] = lngTemp / 10000;
	bSendBuf[n++] =  (lngTemp / 100) % 100;
	bSendBuf[n++] =  lngTemp % 100;

	//应用程序收到升级程序标记(1B)
	bSendBuf[n++] = 0xAA;
	//预留(4B)
	n = n + 4;

	//发送
	CAN_SendData(bSendBuf, n);
}

//12 C->S 设备地址+设备指令         返回状态(1B)+文件类型(1B)+当前包数(2B)+预留(6B)
void DevSendFileData_Send(u8 cState, int iDataPkgID)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//设备指令
	bSendBuf[n++] = CMD_SENDFILE_ON;
	//返回状态(1B) 0-正常  1-255 其他
	bSendBuf[n++] = cState;
	//文件类型(1B)
	bSendBuf[n++] = 0x00;
	//当前包号(2B)
	bSendBuf[n++] = iDataPkgID & 0x00ff;
	bSendBuf[n++] = (iDataPkgID & 0xff00) >> 8;
	// 预留(6B)
	n = n + 6;

	//发送
	CAN_SendData(bSendBuf, n);
}

//13 C->S 设备地址+设备指令     返回状态(1B)+文件类型(1B)+版本号(3B)+预留(5B)
void DevSendFileEnd_Send(u8 cResult)
{
	u8 n = 0;
	long lngTemp = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//设备指令
	bSendBuf[n++] = CMD_SENDFILE_END;
	//返回状态(1B) 0-正常  1-255 其他
	bSendBuf[n++] = cResult;
	//文件类型(1B)
	bSendBuf[n++] = 0x00;
	//版本号(3B)
	lngTemp = atoi(SOFTWAREVER);
	bSendBuf[n++] = lngTemp / 10000;
	bSendBuf[n++] =  (lngTemp / 100) % 100;
	bSendBuf[n++] =  lngTemp % 100;

	// 预留(5B)
	n = n + 5;

	//发送
	CAN_SendData(bSendBuf, n);
}


//缝头复位指令出错回复
void SewResetAck_Send(u8 cMode)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//设备指令
	bSendBuf[n++] = CMD_SEWRESET;
	//指令类型(1B)
	bSendBuf[n++] = s_Type;
	//返回状态(1B) 0.成功 1.错误
	bSendBuf[n++] = cMode;

	// 预留(8B)
	n = n + 8;

	//发送
	CAN_SendData(bSendBuf, n);
}


//当前模式状态等信息的回复
void SewModeAsk_Send(void)
{
	u8 n = 0;
	u8 Step = 0;
	u16 StepTotal = 0;
	u16 StepEnd = 0;
	u8 bSendBuf[16] = { 0 };

	if (s_SewBigStep <= 3)
	{
		Step = s_SewingStep; //在缝头工艺中自动切换为单步时，机器停止，将此时的步序给结束步序
		StepTotal = s_SewStepTotal;
		StepEnd = s_SewEndStep;
	}
	else
	{
		Step = s_SewResetStep;
		StepTotal = s_SewResetStepTotal;
		StepEnd = s_SewResetEndStep;
	}

	//设备地址
	bSendBuf[n++] = 1;
	//动作指令
	bSendBuf[n++] = CMD_SWITCHMODE;
	//动作指令类型
	bSendBuf[n++] = s_Type;
	//完成状态--0:未完成 1-完成   2-停车按钮按下 3-故障停车
	bSendBuf[n++] = s_SewWorkState;
	// 预留(9B)
	bSendBuf[n++] = Step; //当前的步号
	bSendBuf[n++] = StepTotal;    //执行动作的总步序
	//2022.8.4
	bSendBuf[n++] = StepEnd; //结束
	n = n + 5;

	//发送
	CAN_SendData(bSendBuf, n);
}

u8 s_SpecialAlarmTypeback;
//C->S 当前步序信息答复 1
void SewStepInfoAsk_Send(void)
{
	u8 n = 0;
	u8 Step = 0;
	u8 bSendBuf[16] = { 0 };

	Step = (s_SewBigStep <= 3) ? s_SewingStep : s_SewResetStep;
	if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01)
	{
		s_SewEmgState = 1;
	}
	else
	{
		s_SewEmgState = 0;

	}
	//设备地址
	bSendBuf[n++] = 1;
	//信息发送指令
	bSendBuf[n++] = CMD_SEWQUERY;
	// 1  缝头基本信息查询
	bSendBuf[n++] = 1;
	// 数据(9B)
	bSendBuf[n++] = s_SewBigStep; 			//当前的大步号
	bSendBuf[n++] = Step;  					//动作或复位当前的步号
         //2023.2.17  急停在弹出状态才可以用
    if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开
    {   
      bSendBuf[n++] = s_SewWorkState; 		//完成状态. 0-未完成. 1-完成. 2-停车按钮按下急停. 3-故障停车  
    }
    else
    {
            bSendBuf[n++] = 2; //2023.7.18   s_SewWorkState; 	 2023.7.18
            
            
//      	if (s_StepTecMode != NoTeching)
//        {   
//            bSendBuf[n++]=2; 
//            s_SewWorkState=2;
//        }
    
     }  
	bSendBuf[n++] =  s_SewRreFinshStep;  // 2022.9.25  1-40  前面完成的步段 ;//s_CycleCurStep;   		//步序循环当前步号
	bSendBuf[n++] = (s_StopFlag == 0) ? 1 : 2;	//当前模式单步还是自动
	bSendBuf[n++] = s_StepTecMode;			//缝头动作模式	0.非工艺阶段	1.缝头工艺动作 2.缝头基本复位动作	3.缝头复位(1-15)	4.缝头校准(24-35)
	
    //2023.6.16  bSendBuf[n++] = s_MotorFaultFlag; 		//电机故障标志位  ,高位可以做为其他用
    
    /*  s_SewingMode
        NoSewing      = 0x00,     //非缝头步骤
      BeforeSewing  = 0x01,     //缝前空转
      IsSewing      = 0x02,     //正在缝头
      AfterSewing   = 0x03,      // 缝后空转
      YarnRun       = 0x04 //缝头穿线 2022.9.22
    */
    
    bSendBuf[n++] = ((s_MotorFaultFlag) | ((s_SewingMode & 0x0f) << 4)); 		//电机故障标志位  ,高位  0-非缝头步骤  1-缝前空转  2-正在缝头  3-缝后空转  4-缝头穿线  2023.6.16   
    
	//	bSendBuf[n++] = s_SigFaultFlag;   		//信号故障标志位

	bSendBuf[n++] = ((s_SigFaultFlag & 0x0f) | ((s_SewEmgState & 0x0f) << 4)); //2022.9.25 急停+信号 s_SigFaultFlag;   		//信号故障标志位
	//2022.9.23  新加的  s_SewResetState=0时候，需要复位在执行   =0 上电复位， =1，到缝头初始状态，=2 是工作离开初始状态
	bSendBuf[n++] = ((s_SpecialAlarmType & 0x0f) | ((s_SewResetState & 0x0f) << 4));		//特殊故障报警0.正常.1.落袜.2.摆臂保护.3.缝头机位置不对  s_SewResetState  

	if (s_SpecialAlarmType != 0)
	{

		s_SpecialAlarmTypeback = s_SpecialAlarmType;
	}
	//2022.8.31
	//	if (s_SewWorkState == 3)
	//	{
	//		BackLedLevel(s_LedLevelArr[1]);    //灯亮
	//	}

	//发送
	if (s_SewWorkState == 3) //2022.9.26  防止出错，不能动
	{
		if ((s_MotorFaultFlag == 0) && (s_SigFaultFlag == 0) && (s_SpecialAlarmType == 0))
		{
			//全部没错误的时候，自己清错误标志
			//先不处理          s_SewWorkState=1; //变空闲
		}

	}
	CAN_SendData(bSendBuf, n);
}


//  C->S  发送电机位置数据 2
void  SewMotorPosAsk_Send(u8 MotorID)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };
	int16_t iMotorPos;
	int16_t iMotorEdPos;

	if (MotorID == 8)
	{
		iMotorPos = s_WindCurPos*2;  //2022.9.3  / 2; //2022.6.25  2023.12.11
	}
	else
	{
		//获取当前位置
		iMotorPos =  MotorControl_GetPosition(MotorID);
	}

	//编码器数据读取
	iMotorEdPos = Get_Encoder(MotorID) + EncMendValue[MotorID];

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//信息发送指令
	bSendBuf[n++] = CMD_SEWQUERY;
	// 2.发送电机位置数据
	bSendBuf[n++] = 2;
	//预留(9B)
	bSendBuf[n++] = MotorID;        //此时运行的电机ID
	bSendBuf[n++] = (iMotorPos & 0x00ff);    //位置数据低位
	bSendBuf[n++] = ((iMotorPos & 0xff00 ) >> 8);    //位置数据高位

	bSendBuf[n++] = iMotorEdPos & 0x00ff;      //编码器数据低位
	bSendBuf[n++] = ((iMotorEdPos & 0xff00 ) >> 8);     //编码器数据高位

	bSendBuf[n++] = s_MotorZeroFlag;  //电机归零超时标志位
	bSendBuf[n++] = s_MotorOutFlag;   //电机失步故障标志位  1是故障
	bSendBuf[n++] = s_EncoderErrFlag;  //电机编码器报警
	bSendBuf[n++] = 0;

	//发送
	CAN_SendData(bSendBuf, n);
}


// C->S   报警号答复 3
void SewSigAlarmAsk_Send(void)
{
	u8 n = 0, i = 0;
	u8 loop = 0;
	u8 SigStatus = 0;//信号状态--0:正常 1：错误
	u8 bSendBuf[16] = { 0 };
	u8 cTempSigID[64] = {0};

	SIGNALDATAREG TempQueSgn; //存放外部读取的状态
	unsigned long long TempErrID = 0x0000000000000001;
	///*
    
	if (WorkInfo.SingalErrID != 0)
	{
		TempErrID = WorkInfo.SingalErrID; //去异或，不同的位=1
		for (loop = 0; loop < 64; loop++)
		{
			//找出来哪一位是1  即找出哪一位错了
			if ((TempErrID >> loop ) == 0x0000000000000001  )
			{
				cTempSigID[i] = loop + 1;	//是否会数组溢出 cTempSigID[8]?
				SigStatus++; // 异常
				i++;
			}
		}
        //2024.9.19   清零后，没弹出故障界面，到测试界面，信号正常后，会导致不运行
		//2024.9.19 WorkInfo.SingalErrID = 0;
	}

	//  */
	else
	{
		//获取外部信号
		Get_ExitSignal(TempQueSgn.clongdata);

		//将从外部读取的信号处理
		TempQueSgn.longdata   = (TempQueSgn.longdata & ExtSignBit & CloSigErrorBit); //外部信号 取出需要检查的位数，再去除屏蔽的位号
		//TempQueSgn.longdata = 0x01;
		//外部信号  与  标准信号比较
		if (TempQueSgn.longdata  !=  ExternStandard)
		{
			s_SewWorkState = 3;
			BackLedLevel(s_LedLevelArr[1]);    //灯亮
			TempErrID = TempQueSgn.longdata ^ ExternStandard; //去异或，不同的位=1
			for (loop = 0; loop < 64; loop++)
			{
				//找出来哪一位是1  即找出哪一位错了
				if ((TempErrID >> loop ) == 0x0000000000000001  )
				{
					cTempSigID[i] = loop + 1;	//是否会数组溢出 cTempSigID[8]?
					SigStatus++; // 异常
					i++;
				}
			}
		}
		else
		{
          s_SigFaultFlag = 0;
          SigStatus = 0;
          WorkInfo.SingalErrID = 0;
          s_SigCorrectState = 1;
          memset(cTempSigID, 0, sizeof(cTempSigID) );
          /*
			WorkInfo.SingalErrID = 0;
			SigStatus = 0;
			s_SigCorrectState = 1;
			s_SewWorkState = 1;
			s_SigFaultFlag = 0;
			memset(cTempSigID, 0, sizeof(cTempSigID) );
            */
			//BackLedLevel(s_LedLevelArr[0]);   //灯灭 2022.8.31
		}
	}
    
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//信息发送指令
	bSendBuf[n++] = CMD_SEWQUERY;
	// 3.报警号答复
	bSendBuf[n++] = 3;
	// 预留(9B)
	bSendBuf[n++] = SigStatus;
	//8组报警返回
	memcpy(bSendBuf + n, cTempSigID, 8);
	n = n + 8;
	//发送
	CAN_SendData(bSendBuf, n);
}

//气阀报警号答复
void SewValAlarmAsk_Send (void)
{


}

//气阀信息回复 5
void SewAirValAsk_Send(void)
{
	u8 n = 0;
	u8 i = 0;
	u8 bSendBuf[16] = { 0 };
	u8 ValArrayReply[16] = {0};

	for (i = 0; i < 4; i++) //2022.6.23
	{
		ValArrayReply[i] = ~s_ValveData[i];
	}

	//设备地址
	bSendBuf[n++] = 1;
	//信息发送指令
	bSendBuf[n++] = CMD_SEWQUERY;
	// 5.气阀信息回复
	bSendBuf[n++] = 5;
	// 预留(9B)
	memcpy(bSendBuf + n, ValArrayReply, 9);
	n = n + 9;

	//发送
	CAN_SendData(bSendBuf, n);
}


//缝头风门位置回复 8 (主动发送 暂时使用)
void  SewWindPosAsk_Send(int iMotorPos)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = WorkInfo.cCanDevID;
	//信息发送指令
	bSendBuf[n++] = CMD_SEWQUERY;
	bSendBuf[n++] = 8;  //风门ID是8
	// 预留(9B)
	bSendBuf[n++] =  iMotorPos & 0x00ff;        //位置数据低位
	bSendBuf[n++] =  ((iMotorPos & 0xff00 ) >> 8);  //位置数据高位
	n = n + 7;

	//发送
	CAN_SendData(bSendBuf, n);
}

//主动控制袜机气阀 3 (主动发送 暂时使用)  
void  SewSewEV_Send(u8 *cGasArray,u8 cID)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] =2;
	//信息发送指令
	bSendBuf[n++] = CMD_DEVCTRL;
	bSendBuf[n++] = cID;  //袜机气阀ID是9
	//指令具体动作(9B)
    if(cID==4)  //发的32个本地控制气阀
    {  
      bSendBuf[n++]= ~cGasArray[0]; 
      bSendBuf[n++]= ~cGasArray[1]; 
      bSendBuf[n++]= ~cGasArray[2];     
      bSendBuf[n++]= ~cGasArray[3];  
      bSendBuf[n++]= ~cGasArray[4];     
      bSendBuf[n++]= ~cGasArray[5]; 
      bSendBuf[n++]= ~cGasArray[6];   
      bSendBuf[n++]= ~cGasArray[7];      
    }
    else  
    {  //单个气阀控制   5   
	  memcpy(bSendBuf + n, cGasArray, 8); //单个气阀   气阀号+状态 个 气阀
      
    
	  n = n + 9;
    }
	//发送
	CAN_SendDataEV(bSendBuf, n);
}

//主动控制袜机气阀 9 (主动发送 暂时使用)
void  SewSockAsk_Send(u8 cID, u8 cStatus)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] =WorkInfo.cCanDevID;
	//信息发送指令
	bSendBuf[n++] = CMD_SEWQUERY;
	bSendBuf[n++] = 9;  //袜机气阀ID是9
	// 预留(9B)
	bSendBuf[n++] = cID;        //气阀号
	bSendBuf[n++] = cStatus;  //0-出，1-进
	n = n + 7;

	//发送
	CAN_SendData(bSendBuf, n);
}


//设备工艺指令出错回复
void SewTechAsk_Send(u8 cMode)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = 1;
	//设备指令
	bSendBuf[n++] = CMD_SEWTEC;
	//指令类型(1B)
	bSendBuf[n++] = 0x07;  //综合工艺
	//返回状态(1B) 有错误
	bSendBuf[n++] = cMode;
	if (cMode == 1)
	{
		bSendBuf[n++] = s_SewTecData[1];	//开始步序
		bSendBuf[n++] = s_SewTecData[2];	//结束步序

		bSendBuf[n++] = s_SewStartStep;	//当前  2022.8.4
		bSendBuf[n++] = s_SewEndStep;	//结束
		n = n + 4;
	}
	else
	{
		// 预留(8B)
		n = n + 8;
	}

	//发送
	CAN_SendData(bSendBuf, n);
}


//  C->S  设备信号错误报警
void SignAlarmCmd_Send(u8 AlaNum, u8 *Array)
{
	u8 n = 0;
	u8 bSendBuf[16] = { 0 };

	//设备地址
	bSendBuf[n++] = 1;
	//设备指令
	bSendBuf[n++] = CMD_SEWALARM;  //主动报警
	//指令类型(1B)
	bSendBuf[n++] = 0x01;  //信号报警
	// 预留(9B)
	bSendBuf[n++] = AlaNum;   //需要报警的数量
	memcpy(bSendBuf + n, Array, 8);
	n = n + 8;
	//发送
	CAN_SendData(bSendBuf, n);
}





