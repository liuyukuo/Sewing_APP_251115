/*******************************************************************************
* Copyright 2021, 杭州飞邦数控科技有限公司
* All right reserved
*
* 文件名称：main.c
*
* 文件标识：main.c
* 摘    要：缝头机应用程序入口
*
*
* 当前版本：
* 作    者：wcp
* 完成日期：2021/2/27
* 编译环境：C:\Program Files (x86)\IAR Systems\Embedded Workbench 7.0\arm
*
* 历史信息：
*******************************************************************************/

#include "stm32f10x.h"
#include "stm32f10x_it.h"
#include "stm32f10x_can.h"
#include "includes.h"
#include "bsp.h"
#include "Flash.h"
#include "main.h"
#include "Public.h"
#include "CanWork.h"
#include "DataFlash.h"
#include "fsmc.h"
#include "iic.h"
#include "exti.h"
#include "SPI3.h"
#include "SPI1.h"
#include "ToeTechnology.h"
#include "DeviceCtrl.h"
#include "powerstep.h"
#include "Tim_AccDec.h"
#include "powerstep.h"
#include "MotorTest.h"
#include "motorcontrol.h"
#include "usart232.h"
#include "timer.h"
#include "MotorTest.h"
#include "led.h"
#include "FM24CL04.h"



//基本信息
BASICINFO BasicInfo;

//缝头灵敏度参数
SEWSENSINFO SewSensInfo[50];

UCHAR  SewSensLevel[50];  //2024.4.18 信号电平  0-正常  1-方向

//电机工作参数信息
MotorParam MotorParBkp[16];

//气阀配置参数
GASCONFIGINFO GasConfigInfo;

//工作信息
WORKINFO WorkInfo;

//CAN接收数据
CANRECVINFO CanRecvInfo;

//CAN数据信息
CANDATAINFO CanDataInfo;

//掉电数据信息
POWERDOWNINFO PowerDownInfo;

//步进电机运行信息
STEPMOTORUNINFO StepMotoRunInfo[9];

//缝头标志位-- 此位为1时缝盘电机才动
SEWINGMODE  s_SewingMode = NoSewing;
//缝头单步或连续模式
STEPTECMODE s_StepTecMode = NoTeching; // 0.连续 1.单步

STEPTECMODE s_StepTecModeBack = NoTeching; //备份的 0.连续 1.单步

STEPTECMODE  Exti_TecModeBkp; //备份当前的工艺模式，在按下黑色按钮时便于恢复
//外部中断状态
EXTISTOPSTATE ExtiStopState;

u8 s_SewMotorWaitFlag = 0;   //缝头电机是否需要等待停止标志位。只有启动，才能置位，0:不需要等待 1：需要等待

u8 s_SewResetStep = 0;        //缝头复位步序
u8 s_SewStartStep = 0;  //缝头开始步序
u8 s_SewEndStep = 0;    //缝头结束步序
u8 s_SewResetStartStep = 0;  //缝头复位01-15开始步序
u8 s_SewResetEndStep = 0;    //缝头复位01-15结束步序

//u8 s_SewMode = 2; //缝头模式 1-单步模式   2-自动模式


s16 EncMendValue[16] = {0};   //因掉电，需要编码器补偿值
u8 s_InitStepState = 0;    //是否重新赋值步序标志位0 ：将SewingStartStep赋值给SewingStep 1：SewingStep++

//风门
u8 s_WindWaitFlag = 0 ;//风门电机转动到位标志位  0：未到位，1：到位
s16 s_WindTarPos = 0 ;//风门电机的目标位置
s16 s_WindCurPos  = 0; //风门电机的当前位置
u8 s_WindDirState = 0;

//机器运行状态位
u8 s_SewWorkState = 1 ; //  0. 电机处于工作状态1. 空闲状态  2.急停状态  3. 故障停车(运行中)
//外部按钮急停标志位
u8 s_ExtiStopState = 0;    // 0.运行  1.停止
//外部按钮步序终止标志位 -- 因为按下了停止按钮，终止当前步序的标志位
u8 s_StepStopState = 0;    // 0.运行   1.停止

//信号正确与否标志位
u8 s_SigCorrectState = 0; // 0.表示信号错误1.表示信号正确
//1.缝盘电机编码器错误标志位  2.缝头断线
u8 s_SewPlateErrState = 0;  // 0    1
//编码器错误标志位
u8 s_EncoderErrFlag = 0;   // 1.编码器有错误  0.编码器无错误


//查询从机回复主机的电机号
u8 s_QueryMotorID = 0;
//缝头基本复位完，用于工艺判断的标志位.  0-未进行过缝头基本复位.  1-进行过缝头复位   2-运行中离开初始状态   3-掉电恢复（2024.9.12)
u8 s_SewResetState = 0;

u8 s_SewRreFinshStep = 0; //前面完成的步段

u8 s_SewEmgState = 0; //急停按钮状态，按下=1 ，松开 =0;
// 0-电机无故障.      1-电机故障
u8 s_MotorFaultFlag = 0;
// 0-信号无故障   . 1-信号故障
u8 s_SigFaultFlag = 0;
// 0-电机归零未超时   . 1-电机归零超时
u8 s_MotorZeroFlag = 0;
// 0-电机未失步   . 1-电机失步故障
u8 s_MotorOutFlag = 0;
//特殊故障报警0.正常.1.落袜.2.摆臂保护.3.缝头机位置不对  4,缝头断线 2023.6.9
u8 s_SpecialAlarmType = 0;

//电机故障，执行继续标志位，不记忆电机位置 2022.10.13
u8 s_SewMotorContinuFlag = 0;

//时钟tick
volatile u32 OS_TimeMS;
//文件的缓存1K
u8 g_FileBuf[2048];

//单元测试
void UnitTest(void);

//外部报警信息
u8 s_ExitSignalData[10];
//定义电机ID备份信息
u8 s_MtrIDBkp;
//定义编码器存储数组
u16 s_Encoder[12] = {0};

//调节缝头照明灯的亮度等级
u8 s_LedLevelArr[5] = {4, 0, 0,0,0};

//2022.7.16
int s_RepeatCnt[10] = { 0 };  //2022.11.24
int s_RepeatRan[10][5] = { {0, 0, 0,0,0}, };//步序循环数组  起始，结束，次数，重复标记 2022.11.24  2025.8.19
u8 s_PlateLRM = 0; //=1  摆臂左右保护
u8 s_FallStock = 0; // ==1 落袜检测开始
u16 s_FallStockCount = 0;

u16 s_PlateLRCount = 0;  //摆臂保护检测次数
u8 s_SewContiNun = 0; //缝头能连续走的步段，后面的可以不用执行
u8 s_CpuReset = 0;  //=1 复位

u8 s_EVAction;   //气阀正在送状态,Can 中断不打断，设标志
u8 s_EVCanAction;  //can通信气阀有数据更新

//2203.7.18 
u8 s_PowerResetState=0; //=0 上电复位， =1 执行过基本复位后，电机归零时间变短

extern u8 s_SewPinRunPro;     // 2023.12.20  缝齿电机可以转
u8 s_PlateLRMStop;   //摆臂保护暂停

//u16 iEncodervalue=0;
//
//
u16 iEncodervalue1[4];
unsigned int iSewSingCheck=0; // 缝头机探头检测时间
unsigned int iSewSingSpeed=0; // 缝头机速度
void Test_Run4Motors(void);
//主函数入口
void Demo_TubeParallelRun(void);
int main(void)
{
	int i;
	//设置中断向量表
	//NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0);
//   
   
	SystemInit();
	//系统时钟配置函数  通过不同的定义 来选择不同的主频 这里设置是72m
	if (SysTick_Config(SystemCoreClock / 1000))
	{
		while (1);
	}
	//配置中断向量偏移表(注意没有配置中断向量偏移表不能使用While)

	//应用程序配置中断向量表要在初始化底层驱动完成后，否则进不了中断
	NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x0C000);

     //__set_PRIMASK(1);//关总中断 2024.9.22
//2024.9.22	  __set_FAULTMASK(1);是关闭所有中断的意思
    __set_PRIMASK(0);  //开中断, 否则无法正常进入中断     

	//BSP层外设初始化
	BSP_SystemOpen();
	//掉电恢复
  /*  old save powerdown data
    PowerDownSave();
	PowerDownRecover();
	PowerDownRecover();    
   */ 
    
	//调节缝头灯
	BackLedLevel(s_LedLevelArr[1]);

	//GPIO_SetBits(GPIOA, GPIO_Pin_7);
	//Delayms(10);
	//GPIO_ResetBits(GPIOA, GPIO_Pin_7);
	//FSMC_MotorEna(MOTORDIS);
	//fsmc_sram_test_write(1 , WindEnaAddr);

	//WindPosCtrl(500); //2022.03.04  风门电机控制
	//Delayms(1500);
	//WindPosCtrl(-1000);

	//工作参数的初始化
	InitWorkPara();
	//读系统参数
	PRINTF("-----------------------------");
	PRINTF("SewingMach_APP-【V %s】--- 开始运行", SOFTWAREVER);
	//缝头电机板的can的ID为1
	WorkInfo.cCanDevID = CANDEVID;
	ReadBasicInfo(&BasicInfo); //读取基础参数文件

	ReadSewSensInfo(SewSensInfo);	//读缝头灵敏度50组数据

	ReadGasConfigInfo(&GasConfigInfo);	//读气阀配置参数

	ReadToeFileContext(); //读取缝头链条文件

	CheckSewSysState();//判断系统文件是否完整
    
    
   //延时等待气阀信号板启动完成
    DelayMS(200);
    WorkInfo.cPowerSucces=0;
    ReadAllPowerSaveInfo();  
    
	MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关
    s_SewPinRunPro=0;//2023.12.30
	MotorControl_WaitWhileActive(SewingMotor);

	for (i = 0; i < 8; i++) //送最大速度，最小速度
	{
      if((i==SewPlateMotor)&&(SewCLK==800))
      {
		if (SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed != 0)
		{
			MotorControl_SetParam(i, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[i].iMotRunSpeed)); //设置电机默认速度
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
	//开中断  2022.7.12
    //四路电机测试
    Delayms(500);

    // =========================
    // 4路电机单元测试（0~3号）
    // =========================
    Test_Run4Motors();
    Demo_TubeParallelRun();
    // 测试完先停在这里，避免被后面的CAN/工艺流程打断
    while (1)
    {
        Delayms(100);
    }
    
    	//
    Exti_Init();
  
	CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
	s_CpuReset = 0;
    s_PlateLRMStop=0; //2024.5.21
    
    //2025.10.26       
    s_StepTecMode=NoTeching;
   // WorkInfo.cPowerSucces=0;
   // ReadAllPowerSaveInfo();  
    
//    WriteAllPowerSaveInfo();
//    ReadAllPowerSaveInfo();      
	while (1)
	{

		ScanCanWork();
		Delayms(1);
   //     WriteAllPowerSaveInfo();
        
        
/*
    //    iEncodervalue++;
   //      
      //  iEncodervalue1=Get_Encoder(7);   //2   4  5  7
        
        iEncodervalue1[0]=Get_Encoder(2); 
        iEncodervalue1[1]=Get_Encoder(4);      
        iEncodervalue1[2]=Get_Encoder(5);            
        iEncodervalue1[3]=Get_Encoder(7);    
        
        iEncodervalue1[0]=100;
         iEncodervalue1[1]=200;
          iEncodervalue1[2]=300;
           iEncodervalue1[3]=400;
           
      Set_Encoder(2,iEncodervalue1[0]);
      Set_Encoder(4,iEncodervalue1[1]);      
      Set_Encoder(5,iEncodervalue1[2]);
      Set_Encoder(7,iEncodervalue1[3]);         
      
//      if(iEncodervalue==50)
//      {
//        Set_Encoder(7,iEncodervalue);
//       }
  */
	}
}

//单元测试
void UnitTest(void)
{
	PRINTF("DataFlashUnitTest 要：片内FALSH数据存储测试");
	//DataFlashUnitTest();
}
//读取编码器的值
//GET_Encoder
//设置编码器的的值
//四路电机测试
void Test_Run4Motors(void)
{
    uint8_t id;
    //uint16_t EncoderValue;

    PRINTF("==== 开始4路电机测试 ====\r\n");

    // 保险起见，先把 0~3 号电机当前位置清零
    for (id = 0; id < 4; id++)
    {
        MotorControl_CmdHardStop(id);//硬件停止
        Delayms(20);

        BSP_MotorControl1_CmdResetPos(id);//PowerStep01复位Pos命令
        Delayms(20);
    }

    // 再次设置一个比较稳的测试速度
    for (id = 0; id < 4; id++)
    {
       Powerstep01_1_SetRegisterToPredefinedValues(id);
      // MotorControl_SetParam(id, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(120));
      
        Delayms(10);

        //MotorControl_SetParam(id, Powerstep01_1_MIN_SPEED, MinSpd_rmin_to_Par(20));
       // Delayms(10);
    }

    Delayms(100);

    // 逐个测试 4 路电机：正转固定步数
    for (id = 0; id < 4; id++)
    {
        PRINTF("电机 %d 开始转动...\r\n", id);

        // 让该路电机正转 3200 步
        MotorControl_CmdMove(id, FORWARD, 2000);

        // 等它转完
        MotorControl_WaitWhileActive(id);

        Delayms(500);
        if(id==2)
        {
//EncoderValue=Get_Encoder(id);
 PRINTF("编码器的值：\r\n", StepMotoRunInfo[id].iMotorBMQ);
        }

        PRINTF("电机 %d 正转完成\r\n", id);
    }

    Delayms(1000);

    // 再逐个反转回来
    for (id = 0; id < 4; id++)
    {
        PRINTF("电机 %d 开始反转...\r\n", id);

        MotorControl_CmdMove(id, BACKWARD, 1200);

        MotorControl_WaitWhileActive(id);

        
        
        
        Delayms(500);
         if(id==2)
        {
//EncoderValue=Get_Encoder(id);
 //PRINTF("编码器的值：\r\n", EncoderValue);
        }


        PRINTF("电机 %d 反转完成\r\n", id);
    }

    PRINTF("==== 4路电机测试结束 ====\r\n");
}
#ifdef  USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
	/* User can add his own implementation to report the file name and line number,
	   ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

	/* Infinite loop */
	while (1)
	{
		PRINTF("Wrong parameters value: file %s on line %d\r\n", file, line);
	}
}

#endif

 void Demo_TubeParallelRun(void)
{
	SEWTEOACT demoStep;
	SEWTEOACT demoBackStep;

	memset(&demoStep, 0, sizeof(demoStep));
	memset(&demoBackStep, 0, sizeof(demoBackStep));

	s_StepTecMode = MachTecAction;
	s_StepStopState = 0;
	s_SigFaultFlag = 0;

	demoStep.cActCmd = 2;
	demoStep.iMotorActCount = 2;
	demoStep.MotorActInfo[0].cMotorID = 7;
	demoStep.MotorActInfo[0].cMotorMode = 6;
	demoStep.MotorActInfo[0].iMotorValue = 1;
	demoStep.MotorActInfo[1].cMotorID = 8;
	demoStep.MotorActInfo[1].cMotorMode = 6;
	demoStep.MotorActInfo[1].iMotorValue = 1;

	demoBackStep.cActCmd = 2;
	demoBackStep.iMotorActCount = 2;
	demoBackStep.MotorActInfo[0].cMotorID = 7;
	demoBackStep.MotorActInfo[0].cMotorMode = 0;
	demoBackStep.MotorActInfo[0].iMotorValue = 0;
	demoBackStep.MotorActInfo[1].cMotorID = 8;
	demoBackStep.MotorActInfo[1].cMotorMode = 0;
	demoBackStep.MotorActInfo[1].iMotorValue = 0;

	while (1)
	{
		SewingAction(demoStep);
		//Delayms(800);
		SewingAction(demoBackStep);
		Delayms(800);
	}
}
