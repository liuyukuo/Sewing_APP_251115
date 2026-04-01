


#ifndef _MAIN_H
#define _MAIN_H

#include "stdint.h"
#include "stm32f10x_it.h"


typedef unsigned char BYTE;
typedef unsigned char UCHAR;
typedef unsigned int  UINT;
typedef unsigned long ULONG;

//国产CPU
#define  GDCPU

//时钟tick
extern volatile u32 OS_TimeMS;

//应用程序的位置
#define APPLICATION_POS 0x800C000

//软件版本号(中间用.分开)
#define SOFTWAREVER "251028"

//CAN设备ID 缝头电机
#define CANDEVID 1

//是否打印调试信息
#define DEBUG_STATE 1

//是否打开看门狗 0关闭 1打开
#define WATCHDOG_STATE 1

//Flash存储 (参数按page存储) 总共24page
#define PAGESIZE 2048


//电机侧试速度
#define TestSpd 500
//电机侧试加速度
#define TestAdd 916563
//电机侧试减速度
#define TestDec 916563

/*
//===================定义时候可以模拟运行不报错====================
#define   TESTMODE     //定义时候 测试模式 单板测试，故障取消
#define   NOSINGAL     //定义时候信号不报错
#define   NOSTEPMOTOTIMEOUT  //电机超时报警
#define   SEWACTOUT  //缝头动作取消 可以仿真连续做
//=================================================================
*/
//#define  OLDEVBOARD

//外部信号测试FSMC地址
//#define ExtiSgnAddr  0x01
//外部信号测试FSMC地址
#define windstep  0x02  //风门归零信号选择

//定义电机位置的传入参数与实际参数之比
#define ParRatio 1

//-------------参数数据 正本区域-------------
//#define	DATA_FLASH_ADDR		(0x08070000)//存储数据地址(64k)


//基础参数
#define BasicData_Row 0

//本机参数(缝头灵敏度参数50字节)
#define SewSenslData_Row	 1*2048

//本机气阀配置参数
#define CFGConfigData_Row	 2*2048

//预留参数 3-4-5

//缝头参数文件头 1page 2048字节，
#define SewingHeadData_Row 		10*2048

//缝头参数文件数据          32k，
#define SewingData_Row 		11*2048


//步序内容数据 1page 2048字节，1步序128字节，1page=16个步序 (16*13=208)
#define StepData_Row 		30*2048

//-------------参数数据 备份区域-------------
#define BackUpZone_Row 		64*2048       	    //备份区域(256K)


//缝头模式枚举
typedef enum
{
    NoSewing      = 0x00,     //非缝头步骤
    BeforeSewing  = 0x01,     //缝前空转
    IsSewing      = 0x02,     //正在缝头
    AfterSewing   = 0x03,      // 缝后空转
    YarnRun       = 0x04 //缝头穿线 2022.9.22
} SEWINGMODE;
extern SEWINGMODE s_SewingMode;

//工艺中断状态枚举
typedef enum
{
    ExtiRun        = 0x00,    //红色按钮未按
    ExtiSewingStop = 0x01,    //缝头停止
    ExtiOtherStop  = 0x02     // 其他停止（非缝头停止）
} EXTISTOPSTATE;
extern EXTISTOPSTATE ExtiStopState;


//缝头设备动作模式
typedef enum
{
    NoTeching =   0x00,       //非工艺阶段
    MachTecAction = 0x01,          //机器工艺动作（综合）
    BasResetMode = 0x02,           //缝头基本复位动作
    SewResetMode = 0x03,          //缝头复位(1-15)动作
    SewCheckMode = 0x04          //缝头校准(24-35)动作

} STEPTECMODE;
extern STEPTECMODE s_StepTecMode;

extern STEPTECMODE s_StepTecModeBack;

extern  STEPTECMODE  Exti_TecModeBkp; // 备份当前的工艺模式，在按下黑色按钮时便于恢复

extern u8 s_SewRreFinshStep;  //前面完成的步段
//基础参数
typedef struct
{
	u8 cDataFlashVer;		//存储Flash版本号
	int iPinCaseAmount; 		//针筒针数

} BASICINFO;
extern BASICINFO BasicInfo;

//缝头灵敏度
typedef struct
{
	UCHAR cEnable;//使能
	UCHAR cSens;//灵敏度 1-127  单位 0.5ms

} SEWSENSINFO;
extern SEWSENSINFO SewSensInfo[50];

extern UCHAR  SewSensLevel[50];  //2024.4.18 信号电平  0-正常  1-方向

extern unsigned int iSewSingCheck; // 缝头机探头检测时间 2025.8.9
extern unsigned int iSewSingSpeed; // 缝头机速度

//电机工作参数信息
typedef struct
{
	long lngSpeed;   // 速度
	long lngAcc;    //加速度
	long lngDec;    //减速度

	long iPosition;   //位置
	u8 cDirection;  //运行方向

} MotorParam;
extern MotorParam MotorParBkp[16];


//系统配置马达类参数内容
typedef struct
{
	//马达类
	char cRubberDir;				//橡筋方向(0-正转，1-反转)
	int  iRubberVal;                //橡筋值(0-65535)
	char cPinDensityDir;			//针筒密度方向（0-正转，1-反转)
	int  iPinDensityVal;            //针筒密度值
	char cSockAirDoorDir;           //织袜风门方向
	int  iSockAirDoorVal;           //织袜风门值
	char cNoseLiftDir;              //机头升降方向
	int  iNoseLiftVal;              //机头升降值
	char cScissorsDir;              //剪刀盘数方向
	int  iScissorsVal;              //剪刀盘数值
	char cSinkerMotorDir;              //沉降电机方向
	int  iSinkerMotorVal;              //沉降电机值
	char cSKMotorDir;              //生克电机方向
	int  iSKMotorVal;              //生克电机值
	char cSewWindMotorDir;              //缝头风门方向
	int  iSewWindMotorVal;              //缝头风门值
	char cStockSwingDir;              //袜筒摆动方向
	int  iStockSwingVal;              //袜筒摆动值
	char cStockLiftDir;              //袜筒升降方向
	int  iStockLiftVal;              //袜筒升降值
	char cGrabUpDownDir;              //抓手上下方向
	int  iGrabUpDownVal;              //抓手上下值
	char cArmLRDir;              //摆臂左右方向
	int  iArmLRVal;              //摆臂左右值
	char cArmUpDownDir;              //摆臂上下方向
	int  iArmUpDownVal;              //摆臂上下值
	char cSewMotorDir;              //缝头电机方向
	int  iSewMotorVal;              //缝头电机值
	char cSlotMotorDir;              //缝齿电机方向
	int  iSlotMotorVal;              //缝齿电机值
	char cFlapMotorDir;              //翻盖电机方向
	int  iFlapMotorVal;              //翻盖电机值
	char cLeftCornerDir;              //左棱角方向
	int  iLeftCornerVal;              //左棱角值
	char cRightCornerDir;              //右棱角方向
	int  iRightCornerVal;              //右棱角值

} CFGMOTORPARA;

//气阀配置参数(下发使用)
typedef struct
{
	UCHAR cGasCheckPort;				//气阀端口号
	UCHAR cGasCheckType;            //气阀类型(0=8路气阀板 1=集成板)
	char cGasCheckOrder;            //序号
	char cGasCheckPosition;         //位置
	char cGasCheckIOState; 			//气阀进出状态(0-O,1-I)
	char cGasCheckAngle;			//气阀基本角度
	char cSignalDetectSwitch1;      //信号检测开关1(0-OFF 1-ON)
	char cSignalDetectSwitch2;      //信号检测开关1(0-OFF 1-ON)
	char cDelayTime;                //延时时间

} GASCHECKINFO;

//气阀配置下发参数
typedef struct
{
	GASCHECKINFO GasCheckInfo[160]; 	//气阀配置信息(下发使用)
	CFGMOTORPARA CFGMotorPara;			//系统配置马达类参数内容
    
//    UCHAR cShengkeMask;   //生克罩吹气  纱盘吹气  2023.9.12 上面没下发气阀表
//    UCHAR cCooperBlow;   //铜管向上吹气
//    UCHAR cFallStockEV;  //落袜吹气       

} GASCONFIGINFO ;
extern GASCONFIGINFO GasConfigInfo;

//CAN数据
typedef struct
{
	u32 iID;
	u32 iMask;
	u8  cLen;
	u8  cRecData[8];
} CANRECVINFO;
extern CANRECVINFO CanRecvInfo;

//CAN信息
typedef struct
{
	u8 cBuf[32];   //串口数据缓冲区
	u8 cRecvBufLen;     //接收到的整个报文长度
	u8 cRecvDataLen; 	//接收数据的长度
	u8 cSendDataLen; 	//发送内容的长度

	u8 cCmdData;			//接收的数据命令
	u32 lngSendComStatus; 		//发送状态位
	u8 cRecvState; 		//接收状态位

} CANDATAINFO;
extern CANDATAINFO CanDataInfo;


//工作信息结构体
typedef struct
{
	u8 cPowerWorkState;			//掉电存储标志位  0：未掉电 1：掉电
	u32 lngTimeCnt;

	u8 cCanCmd;
	u8 cCanDevID;

	u8 cEmageStop;				//急停不响应效验
	u8 cSewNNum;
	u8 cSewNNumSpeed;
	u8 cMotoSpeedChange[9];		//=0 没变=1改变电机速度改变，下次要变回正常速度
//	u8 cEmgeStop;
	unsigned long long SingalErrID; //信号错误信息备份

	u8 cSewActionState;	//当前缝头动作状态
	u8 cSewCurrMode;	//当前缝头模式  =0 正常 1测试
	u8 cSewSysState;	//当前缝头系统状态  =0-参数不完整  1-完整参数状态
    u8 cSewback;
    STEPTECMODE  PD_TecModeBkp;
    EXTISTOPSTATE PDStopState;
    u8 cPowerSucces;   //掉电恢复成功
    unsigned char  bFerroData[256];			//铁电数据 2024.9.5
} WORKINFO;
extern WORKINFO WorkInfo;

//掉电数据信息
typedef struct
{
	u8 cRecoveryFlag;	//是否需要读取上次的状态 0不需要.1 需要
	u8 cSewingStep;		//步序
	u8 cSewingMode;   	//缝头模式
	u8 cNeedleCount;  	//缝头步数
	u8 OutValArray[3];	//气阀数据
	u8 OutSigArray[6];	//信号数据
	u8 OutEncArry[16]; 	//编码器位置
	u8 OutMotorArray[32];//电机位置

	u8 cCrc[2];	//crc校验

} POWERDOWNINFO;
extern POWERDOWNINFO PowerDownInfo;

//2022.7.8
typedef struct
{
	int MotorValueStart; //电机起始位置
	s16 MotorValueEnd; //电机结束位置
	u8 MotorStatus; //电机运行状态   0-停止  1-运行  2-归零  3-零位离开
    u16 iMotorBMQ; //编码器
    int iMotorRunPos; //运行中的位置 
} STEPMOTORUNINFO;
extern STEPMOTORUNINFO StepMotoRunInfo[9];

extern u8 s_SewMotorWaitFlag;   //缝头电机是否需要等待标志位，0:不需要等待 1：需要等待

extern u8 s_SewStartStep;  //缝头开始步序
extern u8 s_SewEndStep;    //缝头结束步序
extern u8 s_SewResetStartStep;  //缝头复位01-15开始步序
extern u8 s_SewResetEndStep;    //缝头复位01-15结束步序

extern s16 EncMendValue[16];   //因掉电，需要编码器补偿值
extern u8 s_InitStepState;    //是否重新赋值步序标志位0 ：将SewingStartStep赋值给SewingStep 1：SewingStep++
//extern u8 s_SewMode;     	//缝头模式 1-单步模式   2-自动模式
extern u8 s_SewResetStep;            //缝头复位步序

//风门
extern u8 s_WindWaitFlag;       //风门电机转动到位标志位  0：未到位，1：到位
extern s16 s_WindTarPos;   //风门电机的目标位置
extern s16 s_WindCurPos; //风门电机的当前位置
extern u8 s_WindDirState;     //风门电机方向 0正转 ，1反转


/************************************************缝头工艺的标志位***********************************************/
//机器运行状态位
extern u8 s_SewWorkState ;
//外部急停标志位  -- 用于立即停止当前点击动作
extern u8 s_ExtiStopState;
//外部按钮步序终止标志位 -- 因为按下了停止按钮，终止当前步序的标志位
extern u8 s_StepStopState;    // 0.运行  1.停止 后面的不执行，直接return

//缝盘电机编码器错误标志位
extern u8 s_SewPlateErrState;
//信号错误标志位
extern u8 s_SigCorrectState;

extern u8 s_QueryMotorID;  //查询从机回复主机的电机号
extern u8 s_SewResetState;   //缝头基本复位完，用于工艺判断的标志位

extern u8 s_MotorFaultFlag; // 0-电机无故障    1-电机故障
extern u8 s_SigFaultFlag;  // 0-信号无故障    1-信号故障
extern u8 s_MotorZeroFlag;   // 0-电机归零未超时 1-电机归零超时
extern u8 s_MotorOutFlag;   // 0-电机未失步   1-电机失步故障
extern u8 s_SpecialAlarmType;	 //特殊故障报警0.正常.1.落袜.2.摆臂保护.3.缝头机位置不对
extern u8 s_SewEmgState;  //急停按钮状态，按下=1 ，松开 =0;
//编码器错误标志位
extern u8 s_EncoderErrFlag;

extern u8 s_ExitSignalData[10];

extern u8 s_MtrIDBkp;

extern u16 s_Encoder[12];

//调节缝头照明灯的亮度等级
extern u8 s_LedLevelArr[5];

extern u8 g_FileBuf[2048];//文件的缓存1K


extern int s_RepeatCnt[10] ;
extern int s_RepeatRan[10][5] ; //2022.11.24

extern u8 s_PlateLRM;//=1  摆臂左右保护
extern u8 s_FallStock;  // ==1 落袜检测开始
extern u16 s_FallStockCount;  // ==1 落袜检测信号次数
extern u8 s_SewContiNun;  //缝头能连续走的步段，后面的可以不用执行

extern u8 s_CpuReset;  //=1 复位

extern u8 s_EVAction;   //气阀正在送状态,Can 中断不打断，设标志
extern u8 s_EVCanAction;  //can通信气阀有数据更新

//电机故障，执行继续标志位，不记忆电机位置 2022.10.13
extern u8 s_SewMotorContinuFlag;

extern u8 s_PowerResetState; //2023.7.18

extern u8 s_PlateLRMStop;   //摆臂保护暂停 2024.5.21

extern u8 s_CheckStatePro;     // 2024.9.12

#endif



