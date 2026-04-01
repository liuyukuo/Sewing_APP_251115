#include "MotorTest.h"
#include "Public.h"
#include "CanWork.h"
#include "powerstep.h"
#include "motorcontrol.h"
#include "ToeTechnology.h"
#include "DeviceCtrl.h"
#include "SPI3.h"
#include "fsmc.h"
#include "powerstep.h"
#include "bsp.h"
#include "Flash.h"

extern u8 s_CheckStatePro;     // 2023.6.17

extern u8 s_SewPinRunPro;     // 2023.12.20  缝齿电机可以转

//正转 （正向定位运动测试函数）
void MotorFwdMov(u8 MotorId, u16 RecPos)//RecPos是外部传入的位置值
{
	//int32_t iCurPos;   2022.03.19
	int32_t AbsPos;
	//u8 Brk = 0;        2022.03.19

	AbsPos = ComplementEX(RecPos);   //  编码数据 AbsPos是BSP_MotorControl1_GoTo函数的参数值 ，是补码值

	if (MotorLimJug(MotorId, AbsPos) == 0)    //判断是否超出量程
	{
		return;
	}
	MotorControl_CmdGoTo(MotorId, AbsPos);
	MotorControl_WaitWhileActive(MotorId);

	//Test_WaitMotorStop(MotorId, AbsPos);  //等待电机停转
}

//反转
void MotorBkwdMov(u8 MotorId, u16 RecPos)
{
	//int32_t iCurPos; 2022.03.19
	int32_t AbsPos;
	//u8 Brk = 0 ;  2022.03.19

	AbsPos = ComplementEX(RecPos);  //编码数据

	if (MotorLimJug(MotorId, AbsPos) == 0) //判断是否超出量程
	{
		return;
	}
	MotorIDCharge(MotorId);    //处理ID，分配SPI控制路线
	MotorControl_CmdGoTo(s_MtrIDBkp, AbsPos);
	MotorControl_WaitWhileActive(MotorId);
	//Test_WaitMotorStop(MotorId, AbsPos);  //等待电机停转
}


//正向点动
void ForwPiont(u8 MotorId)
{


}

//反向点动
void BackPiont(u8 MotorId)
{


}

//往复
void MotorRcpMov(u8 MotorId)
{
	u8 Brk = 0;
	int32_t iCurPos;
	int32_t lngRcpTop = 20000, lngRcpBot = 200, lngRcpPos = 0;     //定义往复运动的上下限

	MotorIDCharge(MotorId);    //处理ID，分配SPI控制路线

	if (MotorId == 0)
	{
		lngRcpTop = 3199 ;
		lngRcpBot = -3199;
	}
	lngRcpPos = lngRcpTop;
	while (1)
	{
		MotorControl_CmdGoTo(s_MtrIDBkp, lngRcpPos);
		while (1)
		{
			MotorParBkp[MotorId].iPosition = MotorControl_GetParam(s_MtrIDBkp, Powerstep01_1_ABS_POS);
			MotorParBkp[MotorId].lngSpeed = TestSpd ;
			MotorParBkp[MotorId].cDirection = FORWARD;
			iCurPos = OriCodeEX(MotorParBkp[MotorId].iPosition);

			//Brk = CheckCmdChange();  //检查是否指令改变
			if (iCurPos == lngRcpPos)   //检查电机是否超出运行量程
			{
				break;
			}
			if (Brk == 1)
			{
				break;
			}

			/*
			if()    //检查到达限位
			{
			break;
			}*/

		}
		if (lngRcpPos == lngRcpTop)
		{
			lngRcpPos = lngRcpBot;
		}
		else
		{
			lngRcpPos = lngRcpTop;
		}
		if (Brk == 1)
		{
			break;
		}
	}
	MotorControl_CmdSoftStop(s_MtrIDBkp);
}

//启动-入口参数:电机ID,角度
void MotorStart(u8 MotorId, int16_t Position)
{
	int32_t AbsPos = 0;
	//int32_t iCurPos = 0; 2022.03.19
	//u8 Brk = 0 ;    2022.03.19

	//AbsPos = ComplementEX(Position);   //  编码数据

	if (MotorLimJug(MotorId, AbsPos) == 0)    //判断是否超出量程
	{
		return;
	}
	MotorControl_CmdGoTo(MotorId, AbsPos);
	MotorControl_WaitWhileActive(MotorId);  //等待电机停转
}

//停止
void MotorStop(u8 MotorId)
{
	MotorControl_CmdSoftStop(MotorId);
	MotorControl_WaitWhileActive(MotorId);  //等待电机停转
}

//零位
void MotorHomeSet(u8 MotorId)
{

	MotorIDCharge(MotorId);    //处理ID，分配SPI控制路线
	MotorControl_SetHome(s_MtrIDBkp);
}

//判断电机是否超出量程 1错误（超出量程），0正确
u8 MotorLimJug(u8 MtrID, int32_t AbsPos)
{
	int32_t iTempPos;
	u8 iBack;

	iTempPos = AbsPos / 8;

	if ((MtrID != 0) && (MtrID != 6)) //不是缝头马达和吸风马达
	{

		if ((iTempPos >= 0x7530) || ( iTempPos < 0) ) //超出上限 29999，回复错误
		{
			iBack = 0;       //错误
		}
		else
		{
			iBack = 1;
		}
	}
	else if (MtrID == 0)
	{
		if ((iTempPos > 400) || (iTempPos < -400))//超出上限 +-400，回复错误
		{
			iBack = 0;
		}
		else
		{
			iBack = 1;
		}
	}
	else
	{
		iBack = 1;
	}
	return iBack;

}

//检查指令类型是否改变
u8 CheckCmdChange(void)
{
	/*
	u8 i;
	u8 cBack = 0;

	if (cCmdBkp == 0x03)                 //判断是否为控制指令
	{
		if (cTypeBkp == 0x02)            //检查指令类型是否改变
		{
			for (i = 0; i < 10; i++)           //检查指令是否改变
			{
				if (cCanDataBkp[i] != s_cJudgeDataBuf[i])
				{
					cBack = 1;
					break;
				}
			}
		}
		else
		{
			cBack = 0;
		}
	}
	else
	{
		cBack = 0;
	}
	return cBack;
	*/
	return 0;
}

//电机使能or失能
void EnaDisable(u8 MotorId)
{
	u8 cTempStatus, i;

	if (MotorId == 00) //关使能
	{
		for (i = 0; i < 8; i++)
		{
			MotorControl_CmdHardHiZ(i);
		}
		fsmc_sram_test_write(0X03 , WindDisAddr);

	}
	else	//0xff 使能恢复
	{
		for (i = 0; i < 8; i++)
		{
			MotorControl_CmdSoftStop(i); //使能
		}
		fsmc_sram_test_write(0X00 , WindDisAddr);


	}
	/*
	cTempStatus = MotorControl_GetStatus(MSoftotorId);
	//判断现在是否失能
	if ((cTempStatus & Powerstep01_1_STATUS_HIZ) == Powerstep01_1_STATUS_HIZ) //现在是失能
	{
		MotorControl_CmdHardStop(MotorId); //使能
	}
	else //现在是使能状态
	{
		MotorControl_CmdHardHiZ(MotorId);  //失能
	}
	*/
}

//电机启动
//void MotorStart(u8 MotorId, int16_t Position)
//{
//}

//补码原码转换
int32_t ComplementEX(int16_t PosParam)
{
	int32_t lngTemp; //返回数据和临时变量
	u16 iCharFlag = 0;  //符号位
	//u16 iTemp = 0 ;

	iCharFlag = (PosParam & 0x8000);  //取出符号位

	if (iCharFlag != 0x8000)      //为正数
	{
		lngTemp = (int32_t)(ParRatio * ((u32)PosParam));   //补码为其本身 ，乘以  参数比  为写入寄存器的数据
	}
	else                          //为负数
	{
		lngTemp = (int32_t)(ParRatio * PosParam);
	}
	return lngTemp ;
}

//将从寄存器得到的值转成与输入值相同的格式
int32_t OriCodeEX(u32 PosParam)
{
	int32_t  lngTemp;
	u32 lngFlag = 0;

	lngFlag = (PosParam & 0x200000);   //取出符号位
	if (lngFlag != 0x200000)   //正数
	{
		lngTemp = (int32_t)(PosParam);
	}
	else   //负数
	{
		lngTemp =  (PosParam | 0xFFC00000);
	}
	return lngTemp ;
}

//测试之前备份电机参数（因为测试可能会改变参数）
void MotorWorkParSave(void)
{
	u8 loop = 0;

	for (loop = 0; loop < MotorNmb ; loop++)
	{
		MotorIDCharge(loop);
		MotorParBkp[loop].lngSpeed = MotorControl_GetParam(s_MtrIDBkp, Powerstep01_1_MAX_SPEED);
		MotorParBkp[loop].lngAcc = MotorControl_GetParam(s_MtrIDBkp, Powerstep01_1_ACC);
		MotorParBkp[loop].lngDec = MotorControl_GetParam(s_MtrIDBkp, Powerstep01_1_DEC);
	}
}

//设置电机的测试参数  ，测试时调用
void MotorTestParSet(void)
{
	u8 loop = 0 ;
	for (loop = 0; loop < MotorNmb ; loop++)
	{
		MotorControl_SetParam(s_MtrIDBkp, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(TestSpd));
		MotorControl_SetParam(s_MtrIDBkp, Powerstep01_1_ACC, AccDec_rmin2_to_Par(TestAdd));
		MotorControl_SetParam(s_MtrIDBkp, Powerstep01_1_DEC, AccDec_rmin2_to_Par(TestDec));
	}
}

//电机测试参数释放 ******测试结束时，重新载入工作参数，退出测试时调用
void MotorTestParRelease(void)
{
	u8 loop = 0 ;

	for (loop = 0; loop < MotorNmb ; loop++)
	{
		MotorIDCharge(loop);
		MotorControl_SetParam(s_MtrIDBkp, Powerstep01_1_MAX_SPEED, MotorParBkp[loop].lngSpeed);
		MotorControl_SetParam(s_MtrIDBkp, Powerstep01_1_ACC, MotorParBkp[loop].lngAcc);
		MotorControl_SetParam(s_MtrIDBkp, Powerstep01_1_DEC, MotorParBkp[loop].lngDec);
	}
}

//ID处理，分配SPI路线 ------ID<5 SPI2函数库，ID>=5 SPI1函数库
void MotorIDCharge(u8 MotorId)
{
	if (MotorId < 4)             //检查是否通过SPI1总线控制
	{
		s_MtrIDBkp = MotorId;
		MotorCmd = &MotorCtrl1;   //函数指针第2路
	}
	else
	{
		s_MtrIDBkp = MotorId - 4;
		MotorCmd = &MotorCtrl2;   //函数指针第1路
	}
}

//等待电机停转
void Test_WaitMotorStop(u8 MotorId, uint32_t AbsPos)
{
	uint32_t iCurPos = 0 ;
	while (1)
	{
		MotorParBkp[MotorId].iPosition = MotorControl_GetParam(s_MtrIDBkp, Powerstep01_1_ABS_POS);
		MotorParBkp[MotorId].lngSpeed = TestSpd ;
		MotorParBkp[MotorId].cDirection = BACKWARD;   //将速度，位置方向信息存入备份
		iCurPos = OriCodeEX(MotorParBkp[MotorId].iPosition) ;//将当前位置信
		//Brk = CheckCmdChange();                    //判断指令是否改变

		if ( iCurPos == AbsPos )            //检查电机是否到达目标地址
		{
			break;
		}

	}
	MotorControl_CmdSoftStop(s_MtrIDBkp);         //立即停止
}

//倾斜电机复位
void TubeLRMotorReset(void)
{
	SIGNALDATAREG Tempsignal;
	Get_ExitSignal(Tempsignal.clongdata);
    
/*
	if ( (Tempsignal.longdata & SIGNAL1) != SIGNAL1) //判断是否翻袜管销子处于锁紧，如果不是
	{
		ChangeValveByBit(23, ValveIn);   //新的气阀是23,原本是18
	}
	Delayms(1000);

	Get_ExitSignal(Tempsignal.clongdata); //再次确认
	if ((Tempsignal.longdata & SIGNAL1 ) != SIGNAL1)
	{
		ChangeValveByBit(23, ValveIn);   //新的气阀是23,原本是18
	}
    
  */  

	if ( (Tempsignal.longdata & SIGNAL19) == SIGNAL19 ) //如果当前处于零位
	{
		MotorControl_CmdMove(TubeLRMotor, FORWARD, 200);  //离开0位
		//  MotorControl_WaitWhileActive(TubeLRMotor);
		//超过二秒，报错
		TestMotorControl_WaitTimeActive(TubeLRMotor, 3000);  //15秒

//2022.8.5		ChangeValveByBit(23, ValveOut);   //新的气阀是23,原本是18
        
                DelayMS(50);
		Get_ExitSignal(Tempsignal.clongdata);              //确认已经离开零位
		if ((Tempsignal.longdata & SIGNAL19) != SIGNAL19)
		{
			MotorControl_CmdGoUntil(TubeLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeLRMotor].iMotZeroSpeed);
			//  MotorControl_WaitWhileActive(TubeLRMotor);
			//超过二秒，报错
			TestMotorControl_WaitTimeActive(TubeLRMotor, 600); //3秒
		}
		else
		{
			//报错探头错误
		}
	}
	//没有在零位
	else
	{

		MotorControl_CmdGoUntil(TubeLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeLRMotor].iMotZeroSpeed);
		//    MotorControl_WaitWhileActive(TubeLRMotor);
		//超过二秒，报错
		TestMotorControl_WaitTimeActive(TubeLRMotor, 1000);  //5秒  2024.5.27

        /*2023.6.24
		MotorControl_CmdMove(TubeLRMotor, FORWARD, 200);   //离开0位
		//   MotorControl_WaitWhileActive(TubeLRMotor);

//2022.8.5		ChangeValveByBit(23, ValveOut);   //新的气阀是23,原本是18
		//超过二秒，报错
		MotorControl_WaitTimeActive(TubeLRMotor, 2000);
        */
                DelayMS(50);
		Get_ExitSignal(Tempsignal.clongdata);               //确认已经离开零位
		if ((Tempsignal.longdata & SIGNAL19) != SIGNAL19)
		{
			MotorControl_CmdGoUntil(TubeLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeLRMotor].iMotZeroSpeed);
			//  MotorControl_WaitWhileActive(TubeLRMotor);
			//超过二秒，报错
			TestMotorControl_WaitTimeActive(TubeLRMotor, 600); //3

		}
		else
		{
			//报错探头错误
		}
		//报错请手动归零
	}


	//MotorControl_CmdGoHome(TubeLRMotor);
	//MotorControl_WaitWhileActive(TubeLRMotor);
}

//抓手电机复位
void TongsMotorReset(void)
{
	SIGNALDATAREG Tempsignal;

	Get_ExitSignal(Tempsignal.clongdata);

	//	if ( (Tempsignal.longdata & SIGNAL40) != SIGNAL40)  //判断是否翻袜管销子处于锁紧，如果不是
	//	{
	//		ChangeValveByBit(5, ValveOut);  //新的气阀是5,原本是4
	//	}
	//Delayms(500);

	//	Get_ExitSignal(Tempsignal.clongdata);   //再次确认
	//	if ((Tempsignal.longdata & SIGNAL40 ) != SIGNAL40)
	//	{
	//		ChangeValveByBit(5, ValveOut);   //新的气阀是5,原本是4ValveIn
	//	}

	if ( (Tempsignal.longdata & SIGNAL39) == SIGNAL39 )    //如果当前处于零位  抓手上限位
	{
		MotorControl_CmdMove(TongsMotor,  FORWARD, 200);  //离开0位



		MotorControl_WaitWhileActive(TongsMotor);

		Get_ExitSignal(Tempsignal.clongdata);          //确认已经离开零位
		if ((Tempsignal.longdata & SIGNAL39) != SIGNAL39)
		{
			MotorControl_CmdGoUntil(TongsMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TongsMotor].iMotZeroSpeed);
			if (s_MotorZeroFlag == 1)
			{
//2024.6.12				s_MotorZeroFlag = 0;
			}
			//超过2秒，报错
			if (TestMotorControl_WaitTimeActive(TongsMotor, 600) != 0)  // 2秒
			{
				return;
			}
			//MotorControl_WaitWhileActive(TongsMotor);
		}
		else
		{
			//报错探头错误
		}
	}
	//没有在零位
	else
	{
		MotorControl_CmdGoUntil(TongsMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TongsMotor].iMotZeroSpeed);

		if (s_MotorZeroFlag == 1)
		{
//2024.6.12				s_MotorZeroFlag = 0;
		}

		//超过2秒，报错
		if (TestMotorControl_WaitTimeActive(TongsMotor, 2000) != 0)   //10
		{

			return;

		}
		//     MotorControl_WaitWhileActive(TongsMotor);

		MotorControl_CmdMove(TongsMotor, FORWARD, 200);   //离开0位
		MotorControl_WaitWhileActive(TongsMotor);

		Get_ExitSignal(Tempsignal.clongdata);      //确认已经离开零位
		if ((Tempsignal.longdata & SIGNAL39) != SIGNAL39)
		{
			MotorControl_CmdGoUntil(TongsMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TongsMotor].iMotZeroSpeed);

			if (s_MotorZeroFlag == 1)
			{
//2024.6.12					s_MotorZeroFlag = 0;
			}
			//超过2秒，报错
			if (TestMotorControl_WaitTimeActive(TongsMotor, 600) != 0)  //2
			{
				return;
			}
			//    MotorControl_WaitWhileActive(TongsMotor);
		}
		else
		{
			//报错探头错误
		}

		//报错请手动归零
	}
}

//电机参数位置数据读取
short MotorParameter(short value)
{
	int i = 0;
	short MotorParaVal = 0;
	for (i = 1; i < 10; i++)
	{
		if (i == value)
		{
			MotorParaVal = SewTeoFileContext.SewTeoParam.iSwingGetPos[i - 1];
		}
	}
	return MotorParaVal;
}

//袜筒升降电机复位
void TubeUDMotorReset(void)
{

	SIGNALDATAREG Tempsignal;

	Get_ExitSignal(Tempsignal.clongdata);

	if ( (Tempsignal.longdata & SIGNAL27) == SIGNAL27 )  //如果当前处于零位
	{
		MotorControl_CmdMove(TubeUDMotor,  FORWARD, 200);  //离开0位
		MotorControl_WaitWhileActive(TubeUDMotor);

		Get_ExitSignal(Tempsignal.clongdata);        //确认已经离开零位
		if ((Tempsignal.longdata & SIGNAL27) != SIGNAL27)
		{
			MotorControl_CmdGoUntil(TubeUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeUDMotor].iMotZeroSpeed);
			//fhn
			if(TestMotorControl_WaitTimeActive(TubeUDMotor, 600)==0) //2022.9.25  3秒
            {
            
                  Get_ExitSignal(Tempsignal.clongdata);              //确认已经离开零位
                  if ((Tempsignal.longdata & SIGNAL27) != SIGNAL27)
                  {
                                       //没收到信号
                      MotorControl_CmdGoTo(TubeUDMotor, -3);  //往下走3个
                  
                   }               
            
             }  
		}
		else
		{
			//报错探头错误
		}
	}
	//没有在零位
	else
	{
		MotorControl_CmdGoUntil(TubeUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeUDMotor].iMotZeroSpeed);
		TestMotorControl_WaitTimeActive(TubeUDMotor, 3000);  //15
		//MotorControl_WaitWhileActive(TubeUDMotor);

    /*  2023.6.24
		MotorControl_CmdMove(TubeUDMotor, FORWARD, 200);   //离开0位
		MotorControl_WaitWhileActive(TubeUDMotor);
   */
        DelayMS(50);
		Get_ExitSignal(Tempsignal.clongdata);              //确认已经离开零位
		if ((Tempsignal.longdata & SIGNAL27) != SIGNAL27)
		{
			MotorControl_CmdGoUntil(TubeUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[TubeUDMotor].iMotZeroSpeed);
			if(TestMotorControl_WaitTimeActive(TubeUDMotor, 600)==0) //2022.9.25  3秒
            {
                  Get_ExitSignal(Tempsignal.clongdata);              //确认已经离开零位
                  if ((Tempsignal.longdata & SIGNAL27) != SIGNAL27)
                  {
                                       //没收到信号
                      MotorControl_CmdGoTo(TubeUDMotor, -3);  //往下走3个
                  
                   }   
            
             }  

		}
		else
		{
			//报错探头错误
		}

		//报错请手动归零
	}
	//	MotorControl_CmdGoHome(TubeUDMotor);   //离开0位
	//	MotorControl_WaitWhileActive(TubeUDMotor);
	EncoderRst(TubeUDMotor);
}

//摆臂上下电机复位
void PlateUDMotorReset(void)
{
	SIGNALDATAREG Tempsignal;

	Get_ExitSignal(Tempsignal.clongdata);
	if ( (Tempsignal.longdata & SIGNAL17) == SIGNAL17 )
	{
		MotorControl_CmdMove(PlateUDMotor, FORWARD, 200);  //离开0位
		MotorControl_WaitWhileActive(PlateUDMotor);

		Get_ExitSignal(Tempsignal.clongdata);              //确认已经离开零位
		if ((Tempsignal.longdata & SIGNAL17) != SIGNAL17)
		{
			MotorControl_CmdGoUntil(PlateUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateUDMotor].iMotZeroSpeed);
			TestMotorControl_WaitTimeActive(PlateUDMotor, 600);
		}
		else
		{
			//报错探头错误
		}
	}
	//没有在零位
	else
	{
		MotorControl_CmdGoUntil(PlateUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateUDMotor].iMotZeroSpeed);
		TestMotorControl_WaitTimeActive(PlateUDMotor, 3000);   //15
		//MotorControl_WaitWhileActive(PlateUDMotor);

//2023.6.24		MotorControl_CmdMove(PlateUDMotor, FORWARD, 200);   //离开0位
//2023.6.24		MotorControl_WaitWhileActive(PlateUDMotor);

		Get_ExitSignal(Tempsignal.clongdata);                //确认已经离开零位
		if ((Tempsignal.longdata & SIGNAL17) != SIGNAL17)
		{
			MotorControl_CmdGoUntil(PlateUDMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateUDMotor].iMotZeroSpeed);
			TestMotorControl_WaitTimeActive(PlateUDMotor, 600);

		}
		else
		{
			//报错探头错误
		}

		//报错请手动归零
	}
	//	MotorControl_CmdGoHome(PlateUDMotor);   //归零
	//	MotorControl_WaitWhileActive(PlateUDMotor);
	EncoderRst(PlateUDMotor);
}

//摆臂左右电机复位
void PlateLRMotorReset(void)
{
	SIGNALDATAREG Tempsignal;

	Get_ExitSignal(Tempsignal.clongdata);
    /*  2022.8.5  不用气阀压盘
	//判断是否转移盘压盘处于落下状态，如果不是，就要落下转移盘压盘
	if ( (Tempsignal.longdata & SIGNAL3) != SIGNAL3)
	{
		ChangeValveByBit(11, ValveIn);  //原本是14，新的是11
	}
    
    
	Delayms(500);
   
	//再次确认
	Get_ExitSignal(Tempsignal.clongdata);
	if ((Tempsignal.longdata & SIGNAL3 ) != SIGNAL3)
	{
		ChangeValveByBit(11, ValveIn);  //原本是14，新的是11
	}
    
    */

	//判断是否摆臂上下处于原点状态，如果不是，就要回原点
	/* 2022.5.19  上下不管
	Get_ExitSignal(Tempsignal.clongdata);
	if ((Tempsignal.longdata & SIGNAL17) != SIGNAL17)
	{
	PlateUDMotorReset();
	}

	Delayms(500);
	Get_ExitSignal(Tempsignal.clongdata);
	if ((Tempsignal.longdata & SIGNAL17 ) != SIGNAL17)
	{
		PlateUDMotorReset();
	}
	*/
	Get_ExitSignal(Tempsignal.clongdata);
	//如果当前处于零位
	if ( (Tempsignal.longdata & SIGNAL18) == SIGNAL18 ) 
	{    //2022.8.21  去掉2*
        MotorControl_SetParam(PlateLRMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(3*SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotZeroSpeed)); //设置电机默认速度
		MotorControl_WaitWhileActive(PlateLRMotor);
        //2022.8.12  设定零位
        MotorControl_CmdReleaseSw(PlateLRMotor, ACTION_RESET, FORWARD); //先找0点位置
        //超过一秒，报错
        if (TestMotorControl_WaitTimeActive(PlateLRMotor, 600) != 0)  //
        {
            MotorControl_CmdHardStop(PlateLRMotor);
        }
        else
        {
            // MotorControl_WaitWhileActive(MotorId);
            EncoderRst(PlateLRMotor); // 找到零点后清0编码器
        }
                            
         DelayMS(50);
       MotorControl_CmdGoTo(PlateLRMotor,200);  //离开0位

       
		MotorControl_WaitWhileActive(PlateLRMotor);
         DelayMS(50);
		//确认已经离开零位
		Get_ExitSignal(Tempsignal.clongdata);
		if ((Tempsignal.longdata & SIGNAL18) != SIGNAL18)
		{
			MotorControl_CmdGoUntil(PlateLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotZeroSpeed);
			TestMotorControl_WaitTimeActive(PlateLRMotor, 600);
			//MotorControl_CmdGoHome(PlateLRMotor);
			//MotorControl_WaitWhileActive(PlateLRMotor);
		}
		else
		{
			//报错探头错误
		}
	}
	//没有在零位
	else
	{
//      MotorControl_CmdGoTo(PlateLRMotor,200);  //离开0位       2022.8.21
//		MotorControl_WaitWhileActive(PlateLRMotor);     
//      DelayMS(100);      
 
        
		MotorControl_CmdGoUntil(PlateLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotZeroSpeed);
		TestMotorControl_WaitTimeActive(PlateLRMotor, 3000); //2022.5.19
         DelayMS(100);
		//MotorControl_WaitWhileActive(PlateLRMotor);
         Get_ExitSignal(Tempsignal.clongdata);
        if ((Tempsignal.longdata & SIGNAL18) == SIGNAL18 )        
        {
           /* 2023.6.24 
            MotorControl_SetParam(PlateLRMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(3*SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotZeroSpeed)); //设置电机默认速度 
            
            //2022.8.12  设定零位
            MotorControl_CmdReleaseSw(PlateLRMotor, ACTION_RESET, FORWARD); //先找0点位置
            //超过一秒，报错
            if (MotorControl_WaitTimeActive(PlateLRMotor, 2000) != 0)
            {
                MotorControl_CmdHardStop(PlateLRMotor);
            }
            else
            {
                // MotorControl_WaitWhileActive(MotorId);
                EncoderRst(PlateLRMotor); // 找到零点后清0编码器
            }
                                
            DelayMS(50);
            MotorControl_CmdGoTo(PlateLRMotor,200);  //离开0位
           
            MotorControl_WaitWhileActive(PlateLRMotor);   
            
            */
             EncoderRst(PlateLRMotor); // 找到零点后清0编码器  2023.6.24
             DelayMS(50);
            //确认已经离开零位
            Get_ExitSignal(Tempsignal.clongdata);
            if ((Tempsignal.longdata & SIGNAL18) != SIGNAL18)
            {
                MotorControl_CmdGoUntil(PlateLRMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotZeroSpeed);
                TestMotorControl_WaitTimeActive(PlateLRMotor, 600);
                //MotorControl_CmdGoHome(PlateLRMotor);
                //MotorControl_WaitWhileActive(PlateLRMotor);
            }      
         }  
        
        
	}
    
    //2022.8.9 
    DelayMS(50);
    Get_ExitSignal(Tempsignal.clongdata);
   	if ((Tempsignal.longdata & SIGNAL18) != SIGNAL18 ) 
    {
    
        MotorControl_CmdGoTo(PlateLRMotor, -5);  //离开0位 (PlateLRMotor, BACKWARD, -2);  //离开0位
       MotorControl_WaitWhileActive(PlateLRMotor);
    
    }  
  
    
     MotorControl_SetParam(PlateLRMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateLRMotor].iMotRunSpeed)); //设置电机默认速度
  
    
	/*
	            MotorControl_CmdMove(PlateLRMotor, FORWARD, 200);   //离开0位
	        MotorControl_WaitWhileActive(PlateLRMotor);
	        //确认已经离开零位
	        Get_ExitSignal(SignalDataReg.clongdata);
	        if ((SignalDataReg.longdata & SIGNAL18) != SIGNAL18)
	        {
	          MotorControl_CmdGoUntil(PlateLRMotor, ACTION_RESET, BACKWARD, 100);
	          MotorControl_WaitWhileActive(PlateLRMotor);
	          MotorControl_CmdGoHome(PlateLRMotor);
	          MotorControl_WaitWhileActive(PlateLRMotor);
	                }
	        else
	        {
	        //报错探头错误
	        }

	        //报错请手动归零

	           MotorControl_CmdGoHome(PlateLRMotor);   //归零
	           MotorControl_WaitWhileActive(PlateLRMotor);
	           EncoderRst(PlateLRMotor);

	*/
}

//缝盘转臂马达复位
void PlateArmMotorReset(void)
{
	SIGNALDATAREG Tempsignal;

	Get_ExitSignal(Tempsignal.clongdata);
	//	//判断套齿翻转销子处于退出状态，如果不是，就要退出  气阀套盘齿盘转臂销 进  销子是退出状态 2022.04.12
	//	if ( (Tempsignal.longdata & SIGNAL42) != SIGNAL42)
	//	{
	//		ChangeValveByBit(1, ValveIn);   //原本是8，新的是1
	//	}
	//	Delayms(500);
	//	//再次确认
	//	Get_ExitSignal(Tempsignal.clongdata);
	//	if ((Tempsignal.longdata &  SIGNAL42 ) != SIGNAL42)
	//	{
	//		ChangeValveByBit(1, ValveIn);   //原本是8，新的是1
	//	}

	//     ChangeValveByBit(7, ValveIn);

	//如果当前处于零位
	if ( (Tempsignal.longdata & SIGNAL14) == SIGNAL14 )
	{
		MotorControl_CmdGoTo(PlateArmMotor, 100); //离开0位
		MotorControl_WaitWhileActive(PlateArmMotor);
		//确认已经离开零位
		Get_ExitSignal(Tempsignal.clongdata);
		if ((Tempsignal.longdata & SIGNAL14) != SIGNAL14)
		{
			MotorControl_CmdGoUntil(PlateArmMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateArmMotor].iMotZeroSpeed);
			TestMotorControl_WaitTimeActive(PlateArmMotor, 3000);
		}
		else
		{
			//报错探头错误
		}
	}
	//没有在零位
	else
	{
		MotorControl_CmdGoUntil(PlateArmMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateArmMotor].iMotZeroSpeed);
		TestMotorControl_WaitTimeActive(PlateArmMotor, 3000);

	//2024.5.27 	
        MotorControl_CmdGoTo(PlateArmMotor, 100); //离开0位
	//2024.5.27
        MotorControl_WaitWhileActive(PlateArmMotor);
		//确认已经离开零位

		if ((Tempsignal.longdata & SIGNAL14) != SIGNAL14)
		{
			MotorControl_CmdGoUntil(PlateArmMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[PlateArmMotor].iMotZeroSpeed);
			TestMotorControl_WaitTimeActive(PlateArmMotor, 600);
		}
		else
		{
			//报错探头错误
		}

		//报错请手动归零
	}
	//回几个数据
	DelayMS(1000);
	//不走绝对位置，就几个脉冲
	// MotorControl_CmdMove(PlateArmMotor,FORWARD,SewTeoFileContext.SewTeoParam.iCapMotDis180);  //2022.4.15
	//  MotorControl_WaitWhileActive(PlateArmMotor);
	//	MotorControl_CmdGoHome(PlateArmMotor);
	//	MotorControl_WaitWhileActive(PlateArmMotor);

}

//缝齿马达复位
void SewPlateMotorReset(void)
{
	/*
	if ( (SignalDataReg.longdata & SIGNAL21) == SIGNAL21)
	{
	    MotorControl_CmdMove(SewPlateMotor, BACKWARD, 70);  //离开0位
	    MotorControl_WaitWhileActive(SewPlateMotor);
	            //确认已经离开零位
	            Get_ExitSignal(SignalDataReg.clongdata);
	            if ((SignalDataReg.longdata & SIGNAL21) != SIGNAL21)
	            {
	                MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, FORWARD, 100);
	                MotorControl_WaitTimeActive(SewingMotor, 2000);

	                MotorControl_SetHome(SewPlateMotor);
	            }
	            else
	            {
	                //报错探头错误
	            }
	}
	//没有在零位
	else
	{
	*/
	SIGNALDATAREG Tempsignal;

	Get_ExitSignal(Tempsignal.clongdata);
	if ((Tempsignal.longdata & SIGNAL21) == SIGNAL21)  //在零位
	{

		MotorControl_CmdReleaseSw(SewPlateMotor, ACTION_RESET, FORWARD); //先找0点位置


		//超过一秒，报错
		if (TestMotorControl_WaitTimeActive(SewPlateMotor, 600) != 0)
		{
			MotorControl_CmdHardStop(SewPlateMotor);
		}
		else
		{
			// MotorControl_WaitWhileActive(MotorId);
			EncoderRst(SewPlateMotor); // 找到零点后清0编码器
		}
		Delayms(10);

		//确认已经离开零位
		Get_ExitSignal(Tempsignal.clongdata);
		if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
		{
			MotorControl_CmdMove(SewPlateMotor, FORWARD, 100);   //离开0位
			MotorControl_WaitWhileActive(SewPlateMotor);

			MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[SewPlateMotor].iMotZeroSpeed*SewZeroSp);
			TestMotorControl_WaitTimeActive(SewPlateMotor, 600);

			Delayms(10);
			//                      if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
			//                      {
			//                              MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, BACKWARD, 10);
			//                                      MotorControl_WaitTimeActive(SewingMotor, 2000);

			//                      }

		}
        
	}
	else
	{
		MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[SewPlateMotor].iMotZeroSpeed*SewZeroSp);
		TestMotorControl_WaitTimeActive(SewPlateMotor, 2000);

		//MotorControl_CmdMove(SewPlateMotor, FORWARD, 20);   //离开0位
		//MotorControl_WaitWhileActive(SewPlateMotor);
		//确认已经离开零位
		Delayms(50);
		MotorControl_CmdMove(SewPlateMotor, FORWARD, 100);   //离开0位
		MotorControl_WaitWhileActive(SewPlateMotor);
		Delayms(50);
        
	    Get_ExitSignal(Tempsignal.clongdata);
		if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
		{

			MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, BACKWARD, SewTeoFileContext.SewTeoParam.SewMotSpeed[SewPlateMotor].iMotZeroSpeed*SewZeroSp);
			TestMotorControl_WaitTimeActive(SewPlateMotor, 600);

			//     MotorControl_CmdMove(SewPlateMotor, FORWARD, 50);  //离开0位
			//     MotorControl_WaitWhileActive(SewPlateMotor);
		}
		Delayms(50);
		/*
		 if ((Tempsignal.longdata & SIGNAL21) == SIGNAL21)
		{
		            MotorControl_CmdReleaseSw(SewPlateMotor, ACTION_RESET, FORWARD); //先找0点位置
		         	//超过一秒，报错
		        	if (MotorControl_WaitTimeActive(SewPlateMotor, 1000) != 0)
		        	{


		        		MotorControl_CmdHardStop(SewPlateMotor);

		        	}
		        	else
		        	{
		        		// MotorControl_WaitWhileActive(MotorId);
		        		EncoderRst(SewPlateMotor); // 找到零点后清0编码器
		        	}


		            Delayms(10);


		            //确认已经离开零位
		            Get_ExitSignal(Tempsignal.clongdata);
		            if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
		            {
		                   MotorControl_CmdMove(SewPlateMotor, FORWARD, 50);   //离开0位
		                   MotorControl_WaitWhileActive(SewPlateMotor);

		                    MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, BACKWARD, 20);
		                    MotorControl_WaitTimeActive(SewingMotor, 2000);

		                    Delayms(10);
		//                      if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
		//                      {
		//                              MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, BACKWARD, 10);
		//								MotorControl_WaitTimeActive(SewingMotor, 2000);

		//                      }

		            }

			//报错探头错误
		}        */

		// EncoderRst(SewPlateMotor);
	}
    
    Delayms(50);
    	Get_ExitSignal(Tempsignal.clongdata);
    
      if ((Tempsignal.longdata & SIGNAL21) != SIGNAL21)
      {  

            //没在零位，反向走2个 2022.8.7

            MotorControl_CmdGoTo(SewPlateMotor, -2); //在做动作

        }

    
	//MotorControl_CmdMove(SewPlateMotor, BACKWARD, -10);
	/*
	                    MotorControl_CmdMove(SewPlateMotor, BACKWARD, 70);   //离开0位
	                    MotorControl_WaitWhileActive(SewPlateMotor);
	                    //确认已经离开零位
	                    Get_ExitSignal(SignalDataReg.clongdata);
	                    if ((SignalDataReg.longdata & SIGNAL21) != SIGNAL21)
	                    {
	                        MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, FORWARD, 100);
							MotorControl_WaitTimeActive(SewingMotor, 2000);

	                        MotorControl_SetHome(SewPlateMotor);
	                    }
	                    else
	                    {
	                        //报错探头错误
	                    }
	            //报错请手动归零
	        }
	*/
	//	MotorControl_CmdGoHome(SewPlateMotor);
	//	MotorControl_WaitWhileActive(SewPlateMotor);

}

//简单的工艺测试
//void TecMotorTest(u8 DIR)
//{
//
//	SIGNALDATAREG Tempsignal;
//
//	Get_ExitSignal(Tempsignal.clongdata);
//	//判断缝头机是否退出
//	if ((Tempsignal.longdata & SIGNAL35) != SIGNAL35)
//	{
//		ChangeValveByBit(11, ValveIn); //缝头机退
//	}
//	DelayMS(500);
//	//再次确认
//	Get_ExitSignal(Tempsignal.clongdata);
//	if ((Tempsignal.longdata &  SIGNAL35 ) != SIGNAL35)
//	{
//		ChangeValveByBit(11, ValveIn);
//	}
//	Get_ExitSignal(Tempsignal.clongdata);
//	//确认缝盘转臂电机的位置
//	if ((Tempsignal.longdata & SIGNAL14 ) == SIGNAL14)   //在0位
//	{
//		if ((Tempsignal.longdata & SIGNAL42) == SIGNAL42) //如果转臂销子  未机械卡牢
//		{
//			ChangeValveByBit(8, ValveOut);  //销子卡牢
//		}
//
//		DelayMS(500);
//		ChangeValveByBit(7, ValveIn);  //销子卡牢
//
//		//缝盘转臂转到限位
//		MotorControl_CmdGoTo(PlateArmMotor, -2900);
//		MotorControl_WaitWhileActive(PlateArmMotor);
//		Get_ExitSignal(Tempsignal.clongdata);
//		if ((Tempsignal.longdata & SIGNAL13) != SIGNAL13)
//		{
//			/*报错，缝盘转臂未到达限位*/
//		}
//		DelayMS(500);
//		//缝头机进
//		ChangeValveByBit(10, ValveIn);
//		DelayMS(500);
//		//检测到缝头机已经到位
//		if ((Tempsignal.longdata & SIGNAL36) != SIGNAL36)
//		{
//			DelayMS(100);
//		}
//
//		//销子退
//		ChangeValveByBit(8, ValveIn);
//		DelayMS(500);
//	}
//
//	Get_ExitSignal(Tempsignal.clongdata);
//	/*
//
//	        //如果当前处于零位
//	        if ( (SignalDataReg.longdata & SIGNAL21) == SIGNAL21 )
//	        {
//	            MotorControl_CmdMove(SewPlateMotor, BACKWARD, 70);  //离开0位
//	            MotorControl_WaitWhileActive(SewPlateMotor);
//	            //确认已经离开零位
//	            Get_ExitSignal(SignalDataReg.clongdata);
//	            if ((SignalDataReg.longdata & SIGNAL21) != SIGNAL21)
//	            {
//	                MotorControl_CmdGoHome(SewPlateMotor);
//	                MotorControl_WaitWhileActive(SewPlateMotor);
//	            }
//	            else
//	            {
//	                //报错探头错误
//	            }
//	        }
//	        //没有在零位
//	        else
//	        {
//	            MotorControl_CmdGoUntil(SewPlateMotor, ACTION_RESET, FORWARD  , 100);
//				MotorControl_WaitTimeActive(SewingMotor, 2000);
//
//	            MotorControl_CmdMove(SewPlateMotor, BACKWARD, 70);   //离开0位
//	            MotorControl_WaitWhileActive(SewPlateMotor);
//	            //确认已经离开零位
//
//	            if ((SignalDataReg.longdata & SIGNAL21) != SIGNAL21)
//	            {
//	                MotorControl_CmdGoHome(SewPlateMotor);
//	                MotorControl_WaitWhileActive(SewPlateMotor);
//	            }
//	            else
//	            {
//	                //报错探头错误
//	            }
//	            //报错请手动归零
//	        }
//	*/
//}

//缝头回转
//void ArmMotor(u8 DIR)
//{
//	SIGNALDATAREG Tempsignal;
//
//	//缝头结束
//	Get_ExitSignal(Tempsignal.clongdata);
//	if ((Tempsignal.longdata & SIGNAL42) == SIGNAL42) //如果转臂销子  未机械卡牢
//	{
//		ChangeValveByBit(8, ValveOut);  //销子卡牢
//		DelayMS(500);
//	}
//
//	Get_ExitSignal(Tempsignal.clongdata);
//	//判断缝头机是否退出
//	if ((Tempsignal.longdata & SIGNAL35) != SIGNAL35)
//	{
//		ChangeValveByBit(11, ValveIn); //缝头机退
//		DelayMS(500);
//	}
//
//	ChangeValveByBit(7, ValveIn);  //销子卡牢
//	DelayMS(500);
//
//	MotorControl_CmdGoTo(PlateArmMotor, 80);
//	MotorControl_WaitWhileActive(PlateArmMotor);
//
//	ChangeValveByBit(7, ValveOut);  //销子卡牢
//	DelayMS(500);
//	ChangeValveByBit(8, ValveIn);  //销子卡牢
//	DelayMS(500);
//
//	MotorControl_CmdGoHome(PlateArmMotor);
//	MotorControl_WaitWhileActive(PlateArmMotor);
//}


//编码器读取测试
void   SewDelayTest(u8 ID)
{
	static int32_t Pos = 0;

	//static int16_t L1[3];  2022.03.19

	Pos += 400;
	MotorControl_CmdGoTo(ID, Pos);
	MotorControl_WaitWhileActive(ID);

	//L1[1]  = Encoder_Handler(ID, (u16)Pos);
	//L1[2] = Get_Encoder(ID);
}
//风门电机位置控制   2022.03.31
void  WindPosCtrl(int16_t Position)
{
	//u16 WindCnt = 0;  //风门电机计数器 2022.03.19
	//目标位置赋值
//	s_WindTarPos = 2 * Position; //2022.6.25
	s_WindTarPos =  Position/2; //2022.6.25     2022.9.3  风门不对？？  2023.12.11
	if (s_WindTarPos == s_WindCurPos)  
	{
		return; //如果目标位置 == 当前位置 -->退出
	}
	//目标位置大于当前位置
	if (s_WindTarPos > s_WindCurPos)
	{
		s_WindDirState = 1 ;    //正转   0是正转？ 2022.04.04原本是s_WindDirState = 0   2023.12.11  0
		//需要过原点
		//当前位置<0  目标位置>0   需要正转
		if ( (s_WindTarPos >= 0) && (s_WindCurPos < 0) )
		{
			//s_WindTarPos
			//WindSetHome();
		}
	}
	else
	{
		s_WindDirState = 0;    //反转                                   //2023.12.11
		//需要过原点
		//当前位置>0  目标位置<0   需要反转
		if (s_WindTarPos <= 0  && s_WindCurPos > 0 )
		{
			//WindSetHome();
		}
	}
	FSMC_MotorDir(s_WindDirState);    //设置方向
	FSMC_MotorEna(MOTORENA);   //使能芯片

	TIM_Cmd(TIM5, ENABLE);  //开启定时器
	TIM_ITConfig(TIM5, TIM_IT_Update, ENABLE); //开启中断，计算脉冲个数

	while (s_WindTarPos != s_WindCurPos) //如果标志位未置位
	{
       StepMotoRunInfo[8].iMotorRunPos=s_WindCurPos;
	}
    StepMotoRunInfo[8].MotorStatus=0; //停机
}
//2023.8.4  2个风门归零 测试时候不职位故障标志
void TestWindSetHome(void)
{
	//static u16 DelayCnt = 0; //延时计数器
	u8 WindDir = 0;

	//如果当前位置小于0 正转归零
	if (s_WindCurPos < 0)
	{
		WindDir = 0 ; //方向正
	}
	//否则，反转归零
	else
	{
		WindDir = 1 ;
	}
	FSMC_MotorDir(WindDir);    //设置方向
	FSMC_MotorEna(MOTORENA);   //使能芯片


	TIM_Cmd(TIM5, ENABLE);

	//等待电机到达原点
	//#ifndef  TESTMODE  2022.03.31
    TestWindMotorTimeOut(2500);   //2023.8.4
	//#endif
	TIM_Cmd(TIM5, DISABLE);  //关闭脉冲
	s_WindCurPos = 0;       //当前位置设置成零位
}

//风门电机归零时，应该给一个0的位置
void WindSetHome(void)
{
	//static u16 DelayCnt = 0; //延时计数器
	u8 WindDir = 0;

	//如果当前位置小于0 正转归零
	if (s_WindCurPos < 0)
	{
		WindDir = 0 ; //方向正
	}
	//否则，反转归零
	else
	{
		WindDir = 1 ;
	}
	FSMC_MotorDir(WindDir);    //设置方向
	FSMC_MotorEna(MOTORENA);   //使能芯片


	TIM_Cmd(TIM5, ENABLE);

	//等待电机到达原点
	//#ifndef  TESTMODE  2022.03.31
    WindMotorTimeOut(2500);   //2023.8.4
	//#endif
	TIM_Cmd(TIM5, DISABLE);  //关闭脉冲
	s_WindCurPos = 0;       //当前位置设置成零位
}

