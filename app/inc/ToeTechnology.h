#ifndef __TEOTECH_H
#define __TEOTECH_H
#include "Public.h"


//定义信号错误类型标志
#define SIGNAL_ERRORFLAG   0x1000
//定义气阀错误类型标志
#define VALVE_ERRORFLAG    0x2000
//定义电机编码器错误类型标志
#define MOTOR_ERRORFLAG    0x4000
//定义其他错误类型标志
#define OTHER_ERRORFLAG    0x8000


//气阀芯片数
#define DevNmb  3



//========缝头文件头和参数表占用1page 2048字节=====
//缝头文件头的地址
#define SewToeFileHeadAddr   10*2048+0
//缝头文件参数表地址
#define SewToeFileParamAddr  10*2048+0x20

//========缝头文件统计表和缝头文件动作表 =====
//缝头文件统计表地址
#define SewToeFileStaAddr    11*2048          //原本是DATA_FLASH_ADDR + 10*2048+ 1*1024（错误） 2022.01.05
//缝头文件动作表地址
#define SewToeFileActAddr    11*2048 + (0x700-0x1a0)   //原本是DATA_FLASH_ADDR + 10*2048+ 1*1024 + (0x400-0xa0) （错误） 2022.01.05

//定义机器针数
//2022.9.4 #define MachineNeedleNum   144

//缝头前后空缝速度
#define BeforeAfterSpd  200  //2022.9.14   2025.8.19  130 改 200
/* 
//缝头前空缝针数
#define BeforeSewingNeedle  2
//缝头后空缝针数
#define AfterSewingNeedle   2
//对齐第一针位置
#define FIRSTNEEDLEPOS   5

//撸袜次数 2次
#define RESTRIPTIME    2
//压袜次数 2次
#define REPRESSTIME    2
*/
//定义齿轮比
#define RATIOS    10
//2023.3.16  定义缝齿电机脉冲数 
#define SewCLK    800
#define SewCLKMul    3   //缝齿步进速度放大倍数   2023.4.18 
#define SewZeroSp    2   //缝齿归零步进速度放大倍数   2023.4.18 
//运算过程扩大100倍  目前只有定义，没有用到
#define Enlarge 100


//初始的信号状态
extern u8 InitSignalState[8];

//缝头电机转动的总圈数
extern u8 SewingCirNum;
//缝盘电机转动的针数
extern u8 SewingNeedleNum;

//缝齿电机针数计数器
extern u8  s_SewNeedleCount;

//2022.11.24
//缝头电机针数计数器  缝机次
extern u8  s_SewRunCount;
//2023.12.13

//extern u8  s_SewRun;


// 盲缝第一针位置 2022.11.25
extern u16 iSewFirst0Pos; //2024.9.12


//缝盘机每次转动的位置
extern s32 SewPlateMovePos;
//缝盘机每次转动的步数
extern u16 SewPlateMoveSteps;
//电机需要的总脉冲数
extern u32  PulseNum;
//缝头脉冲数
extern u32  PulseNumAfter;

//总步序
extern u16 s_SewStepTotal;

//复位总步序
extern u16 s_SewResetStepTotal;

//外部信号的对比样本
extern unsigned long long ExternStandard;
//需要检查的信号位数
extern unsigned long long ExtSignBit;

//电机动作结构体定义
typedef struct
{
	u8 cMotorID;    /*电机动作0-14：  0-1针筒密度，2织袜风门，3机头升降，4沉降电机，5生克电机，6缝头风门，7袜筒摆动
                     8袜筒升降，9抓手上下、10摆臂左右，11摆臂上下，12缝头电机，13缝齿电机、14翻盖电机  15左菱角 16右菱角 17推杆电机 18袜筒上下 */

	u8 cMotorMode; // 电机模式 0-7:  0位置，1频率，2量程，3归零，4延时，5极限，6参数，7花型

	short iMotorValue; //电机值 (对cMotorID这台电机用cMotorMode这种模式动作，动作的参数值是iMotorValue)   原本是int型，打印读取时有符号数据有错误，所以改为short

} MOTORACTINFO;

//气阀或信号动作结构体定义
typedef struct
{
	u8 cValSgnType;       //控制目标的类型 0/1:     0气阀，1信号
	u8 cValSgnID;         //气阀或信号的标号：   气阀0-160  ，信号0-92
	u8 cValSgnState;      //目标的状态： 气阀：0退1进，信号：0有效1无效

} VALVESIGNALINFO;

//缝头动作步序定义(缝头动作表) 每个步序占128个字节
typedef struct
{
	u8  cProjectID;      //项目号  (24个项目，缝头准备、缝头移袜......缝头复位19)
	u8  cStepNO;         //步序号    1-200
	//u8  cStepName[32];   //步序名称   32字节

	u8  cResetCmd;       //复位指令    0-20： 0禁止复位、1基本复位、2缝头复位01、3缝头复位02......20缝头复位19
	u8  cActCmd;		 /*动作指令	0-18：0空,1缝头,2附加,3落袜检测开始,4落袜检测结束,5定位检测,6织袜等待,
							   7翻袜开始,8翻袜结束，9接袜开始，10接袜结束，11移袜开始，12移袜结束，13压袜开始，
							   14压袜结束,15下筒压板开始，16下筒压板结束，17摆臂保护暂停，18摆臂保护恢复
                               19停车启动，20针筒移袜开始，21针筒移袜结束，22费袜清理暂停，23执行缝头准备，24等待缝头准备
                               25盲缝开始，26盲缝结束，27剪刀开始，28剪刀结束，29纵移开始，30纵移结束
                                */
	u8 cIsRepeat;       //是否重复执行（循环） 0否  1循环

	u8 cStockAssor;     //袜机配合
	u8 cStockNum;       //袜机配合号

	u16 iAlarmDelay;     // 报警延时   0-9999
	u16 iActDelay;       //动作延时    0-9999

	u8 iMotorActCount;	//电机动作个数	每个动作4个字节，最大6个，动态存储
	u8 iAirSigCount;		//气阀 信号个数	每个气阀 / 信号3个字节，最大12个，动态存储

	MOTORACTINFO MotorActInfo[6];         //6组电机动作信息结构体，包含动作，模式，值。
	VALVESIGNALINFO ValveSignalInfo[12];  //12组气阀/信号信息结构体，包含类型、ID、状态。

} SEWTEOACT;


//缝头复位动作表（基本复位--缝头复位01-15）
typedef struct
{
	u8  cResetID;         //复位项目号
	u8  cResetStepNO;     //步序号
	//u8  cStepName[32];    //步序名称

	u8  cResetCmd;       //复位指令
	u8  cActCmd;	     //动作指令

	u8 cIsRepeat;       //是否重复执行（循环） 0否  1循环

	u8 cStockAssor;     //袜机配合
	u8 cStockNum;       //袜机配合号

	u16 iAlarmDelay;     // 报警延时   0-9999
	u16 iActDelay;       //动作延时    0-9999

	u8 iMotorActCount;	//电机动作个数	每个动作4个字节，最大6个，动态存储
	u8 iAirSigCount;		//气阀 信号个数	每个气阀 / 信号3个字节，最大12个，动态存储

	MOTORACTINFO MotorActInfo[6];         //6组电机动作信息结构体，包含动作，模式，值。
	VALVESIGNALINFO ValveSignalInfo[12]; //12组气阀/信号信息结构体，包含类型、ID、状态。

} SEWRESET;

//缝头项目结构体
typedef struct
{
	u8 cItemID;       //项目编号 1-24
	u8 cItemStepNum;  //项目(单页)步次数 1-100
	//u8 cItemName[30]; //项目名称

} SEWTEOITEM;

//缝头项目数统计(缝头统计表)
typedef struct
{
	u8 cStepTotal;  //总步数

	SEWTEOITEM SewTeoItem[40]; //24个缝头项目 2022.7.6

} SEWTEOSTATS;

//电机的运行速度和归零速度
typedef struct
{
	unsigned short iMotRunSpeed;//运行速度
	unsigned short iMotZeroSpeed;//归零速度
} SEWMOTSPEED;
//extern SEWMOTSPEED SewMotSpeed;

typedef struct
{
	unsigned short iLockCur;  //锁定电流
} SEWMOTLOCKCUR;

typedef struct
{
	unsigned short iOpeCur;   //运行电流
} SEWMOTOPECUR;

//缝头参数表  
typedef struct
{
	u16 iSewType;         //缝头类型 0:1针~1针 1:1针~1/2指针 2:盲缝 3，自定义
	u16 iSewAddNdl;       //缝头附加针数 0~15
	u16 iSewTeoMtrSpd;    //缝头电机速度  100~450
	u16 iSuctionType;     //吸风类型 0:默认 1:等待
	u16 iParamFive;       //参数5___0、1
	u16 iParamSix;        //参数6___0、1、2、3
	u16 iPrsPlateNum;     //下筒压板顶袜次数 0~8
	u16 iParamEight;      //参数8___0、1、2
	u16 iSewTeoPrsNum;    //缝头压袜次数 0~8

	signed short iSewDprStep[8];   //缝头风门step  : -400~400

	u16 iSlvWaitTime;     //接袜筒等待时间 0~60
	u16 iSlvTiltPos;      //接袜筒倾斜位置 0~29999
	u16 iSlvIOPos;        //接袜筒进出位置 0~29999
	u16 iSlvTiltMode;     //接袜筒倾斜模式 0:普通，1:高级
	u16 iSlvSwingMode;    //接袜筒摆动模式 0:普通，1:高级
	u16 iSlvSwingNum;     //接袜筒摆动次数 0~8
	u16 iSewFrontNdl;     //缝头前 空缝针数 0~99
	u16 iSewAfterNdl;     //缝头后 空缝针数 0~99
	u16 iSewTurnNum;      //缝头翻袜次数 1~8
	u16 iSwingMovePos;    //摆臂移袜位置 0~29999

	u16 iTongsTurnPos[8]; //8组抓手翻袜位置 0~29999
	u16 iSlvSwingPos[8];  //8组接袜筒摆动位置 0~29999
	u16 iSlvStickPos[8];  //8组接袜筒伸出位置 0~29999
	u16 iSewCutNum;       //缝头剪线次数         0~99
	u16 iSewRollNum;      //缝头撸袜次数         0~99
	u16 iSewingAdjMode;   //01.缝齿盘校准模式    0：关   1：开
	short iSewDecSpeed;   //02.缝头停车减速提前  -400~+400
	u16 iSewMotGearsNum;  //03.缝头电机齿轮数    0~99
	u16 iSlvGearsNum;     //04.缝头针筒齿轮数    0~999
	u16 iSewNdlWid;       //05.缝头完毕每针宽度--0~99   除10获得实际值
	u16 iSewFirst0Pos;    //06.缝头第1针0位置    0~999
	u16 iSwingGetPos[9];
	//07.摆臂上下接袜1位置      0~29999
	//08.摆臂上下接袜2位置    	0~29999
	//09.摆臂上下接袜3位置    	0~29999
	//10.摆臂上下接袜4位置    	0~29999
	//11.摆臂上下移出5位置    	0~29999  --2023.12.15  摆臂上下
	//12.摆臂左右等待6位置    	0~29999
	//13.抓手上下等待7位置    	0~29999
	//14.抓手上下翻袜8位置    	0~29999
	//15.抓手上下复位9位置    	0~29999

	short iSewStopAdj;                 //16.缝头停车补偿设置--  -50~+50  除10获得实际值
	u16 iSewStopErr;        //17.缝头停车误差容限--   0~99    除10获得实际值
	u16 iSwingLRPos10;      //18.摆臂左右套袜10位置   0~29999
	u16 iNdlAdj;            //19.针筒销子误差容限--   0~99    除10获得实际值
	u16 iSewActFast;      //20.缝头动作快速模式       0：关   1：开
	short iSewFirstNdl;   //缝头第一针          -9998~9998
	short iSewLastNdl;    //缝头最后一针        -9998~9998
	short iSwingUDDis;    //摆臂上下量程        -9998~9998
	short iSlvUDDis;      //袜筒升降量程        -9998~9998  2025.8.19 改缝后压环次数
	short iCapMotDis180;  //翻盖电机量程-水平    -9998~9998
	short iCapMotDis0;    //翻盖电机量程-闭合    -9998~9998
	short iMotorRange[9];   //电机的量程   9个电机
	SEWMOTSPEED SewMotSpeed[9];  //电机运行速度和归零速度
	u16 iSewNRange;			//缝头缝n针范围  2022.04.20
	u16 iSewNNum;			//缝头缝n针次数    2022.04.20

	//22.8.20
	unsigned short iPosiHeelStopPos;//正袜跟固定销停机位置	除以10	0-360
	unsigned short iNegHeelStopPos;//反袜跟固定销停机位置		除以10	0-360
	unsigned short iSewDropSckBlowTime;//缝头落袜吹气时间				0-9
	unsigned short iSewCatchSckDoorPos;//缝头落袜吹气时间				0-9

	unsigned short iGrabArmsMotorSpd1;//撸袜抓臂马达速度1				20000
	unsigned short iGrabArmsMotorSpd2;//撸袜抓臂马达速度2				20000
	unsigned short iGrabArmsMotorSpd3;//撸袜抓臂马达速度3				20000
	unsigned short iGrabArmsMotorSpd4;//撸袜抓臂马达速度4				20000

	unsigned short iDropSockTime;//移袜检测时间						0-9

	//22.10.26
	unsigned short iSewFirstMode;   //第一次缝头模式
	unsigned short iStichFirstNum;  //第一次每针次数
	unsigned short iSewSecondMode;  //第二次缝头模式
	unsigned short iStichSecondNum; //第二次每针次数

	//以下为对应电机锁定电流,运行电流
	SEWMOTLOCKCUR SewMotLockCur[9];
	SEWMOTOPECUR SewMotOpeCur[9];


} SEWTOEPARAM;
//extern SEWTOEPARAM SewTeoParam;

//缝头文件内容
typedef struct
{
	u8 cVersion;                  //版本号
	u8 cFileName[16];            //文件名称
	u16 iActAddr;                //动作地址
	u16 iActLength;				//动作长度 12H13H
	u32 lngActNameAddr;			//动作名称地址	放最后（动作步次名称表） - 压缩版本有效 14H15H16H17H
	SEWTOEPARAM SewTeoParam;     //缝头参数表
	SEWTEOSTATS SewTeoStats;     //缝头统计表
	SEWTEOACT SewTeoAct[200];    //缝头动作表
	SEWRESET SewBasReset[16];  //缝头基本复位动作表
	SEWRESET SewReset[48];        //缝头复位动作表
	u16  iStepItemLenArr[40];	//缝头项目数据大小

} SEWTEOFILECONTEXT;
extern SEWTEOFILECONTEXT SewTeoFileContext;

//需要检测的缝头部分的信号
typedef struct
{
	u8 SignalID;
	u8 Signalstate;
} SEWTEOSIGNAL;
//extern SEWTEOSIGNAL SewTeoSignal[12];


//FLASH读取状态列举
typedef enum
{
    READ_OK       = 0x00,
    READ_ERROR    = 0x01,
    ADDR_ERROR    = 0x02
} FLASHREADSTATUS;

typedef enum
{
    REPEAT_OK = 0x00,
    REPEAT_NO = 0x01
} REPEATSTATE;


typedef union  						// Flash Status Register 2017.11.2
{
	struct d
	{
		unsigned int q0: 1;
		unsigned int q1: 1;
		unsigned int q2: 1;
		unsigned int q3: 1;
		unsigned int q4: 1;
		unsigned int q5: 1;
		unsigned int q6: 1;
		unsigned int q7: 1;
		unsigned int q8: 1;
		unsigned int q9: 1;
		unsigned int q10: 1;
		unsigned int q11: 1;
		unsigned int q12: 1;
		unsigned int q13: 1;
		unsigned int q14: 1;
		unsigned int q15: 1;
		unsigned int q16: 1;
		unsigned int q17: 1;
		unsigned int q18: 1;
		unsigned int q19: 1;
		unsigned int q20: 1;
		unsigned int q21: 1;
		unsigned int q22: 1;
		unsigned int q23: 1;
		unsigned int q24: 1;
		unsigned int q25: 1;
		unsigned int q26: 1;
		unsigned int q27: 1;
		unsigned int q28: 1;
		unsigned int q29: 1;
		unsigned int q30: 1;
		unsigned int q31: 1;
		unsigned int q32: 1;
		unsigned int q33: 1;
		unsigned int q34: 1;
		unsigned int q35: 1;
		unsigned int q36: 1;
		unsigned int q37: 1;
		unsigned int q38: 1;
		unsigned int q39: 1;
		unsigned int q40: 1;
		unsigned int q41: 1;
		unsigned int q42: 1;
		unsigned int q43: 1;
		unsigned int q44: 1;
		unsigned int q45: 1;
		unsigned int q46: 1;
		unsigned int q47: 1;
		unsigned int q48: 1;
		unsigned int q49: 1;
		unsigned int q50: 1;
		unsigned int q51: 1;
		unsigned int q52: 1;
		unsigned int q53: 1;
		unsigned int q54: 1;
		unsigned int q55: 1;
		unsigned int q56: 1;
		unsigned int q57: 1;
		unsigned int q58: 1;
		unsigned int q59: 1;
		unsigned int q60: 1;
		unsigned int q61: 1;
		unsigned int q62: 1;
		unsigned int q63: 1;
	} d;
	unsigned long long longdata;
	unsigned char clongdata[8];
} SIGNALDATAREG;
extern SIGNALDATAREG SignalDataReg;
extern SIGNALDATAREG SignalStandard;    //信号应该的状态

//信号屏蔽位
extern long long CloSigErrorBit ;  //外部可通过此数据屏蔽信号，被屏蔽=0，未屏蔽 = 1；

//固定时间判断忙 超时
extern signed char MotorControl_WaitTimeActive(u8 MotorId, u16 time);

//检查所有的外部的信号
//  2024.4.18  extern void AllSigCheck(void);

//缝头工艺中的电机动作
extern void TecMotorAction(MOTORACTINFO MtrAct);

//缝头工艺中的气阀动作
extern void TecValveAction(VALVESIGNALINFO ValveSignalInfo[]);

//缝头工艺中的信号动作
extern void TecSignalAction(VALVESIGNALINFO ValveSignalInfo[],u16 iAlarmDelay);

//===========================================//

//缝头机工艺动作（综合）
extern void SewTechAction(u8 StartId, u8 EndId);

//单步所有动作类型
extern void SewStepAction(u8 StepNum);

//单步所有动作处理
extern void SewingAction(SEWTEOACT pSewTeoAct);

//开始缝头
extern void SewingBegin(void);


//===========================================//
//缝头基本复位动作
extern void SewBasResetAction(u8 StartId, u8 EndId) ;  //2023.12.9


//===========================================//

//缝头复位01-15
extern void SewResetAction(u8 StartId, u8 EndId);


//缝头复位01-15执行第几步
extern void SewResetStepAction(u8 StepNum, u8 cMode);

//缝头复位01-15动作执行
extern void SewingReset(SEWRESET pSewReset);


//===========================================//

//缝头校准动作 ( 24-35)
//extern void SewCheckAction(u8 cSewBigStep);
extern void SewCheckAction(u8 StartId, u8 EndId); 

//===========================================//


//中断电机动作（可能用不到）
extern void ExitMotorAction(SEWTEOACT *pSewAction);

//解析缝头文件
extern void ReadToeFileContext(void);

//解析缝头文件头
extern void ReadToeFileHead(void);

extern void PrintToeFileHead(void);

//解析缝头参数表
extern void ReadToeParam(void);

//extern void PrintToeParam(void);

//缝头获取每个项目的大小
extern int GetSewTeoItemLen(SEWTEOSTATS SewTeoStats, u16 iItemLenArr[]);

//解析缝头统计表
extern void ReadToeSta(void);

extern void PrintToeSta(void);

//解析缝头动作表
extern void ReadToeAction(void);

//解析缝头基本复位动作表
extern void ReadToeBasReset(void);


//解析缝头复位动作表
extern void ReadToeReset(u8 cStep);


//编码器错误处理
extern void EncoderErrorHandle(u16 Error);

//信号错误处理
extern void SignalErrorHandle(unsigned long long  Error);

//判断电机是否归零函数
extern u8 MotorZeroReply(void);

#endif
