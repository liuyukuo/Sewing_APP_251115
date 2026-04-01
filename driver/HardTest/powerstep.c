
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

#include "Public.h"
#include "powerstep.h"
#include "stm32f10x_gpio.h"
#include "SPI1.h"
#include "motorcontrol.h"
#include "timer.h"
#include "main.h"
#include "exti.h"
#include "fsmc.h"
#include "CanWork.h"
#include "bsp.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup POWERSTEP01
  * @{
  */

/* Private constants ---------------------------------------------------------*/

/** @addtogroup Powerstep01_1_Private_Constants
  * @{
  */
/// 定义错误SPI初始化失败
#define Powerstep01_1_ERROR_0   (0x8000)
#define Powerstep01_2_ERROR_0   (0x8000)
/// 定义错误：传输失败
#define Powerstep01_1_ERROR_1   (0x8001)
#define Powerstep01_2_ERROR_1   (0x8001)

extern u8 s_SewPinRunPro;     // 2023.12.20  缝齿电机可以转


/**
  * @}
  */

/* Private variables ---------------------------------------------------------*/

/** @addtogroup Powerstep01_1_Private_Variables
  * @{
  */
static volatile uint16_t gLastError1;
static volatile uint16_t gLastError2;


/// 定义指向 忙中断回调函数的指针
void (*busyInterruptCallback1)(void);
/// 定义指向标志位中断的函数指针
void (*flagInterruptCallback1)(void);
/// F定义指向错误处理的函数指针
void (*errorHandlerCallback1)(uint16_t);

void (*busyInterruptCallback2)(void);
/// 定义指向标志位中断的函数指针
void (*flagInterruptCallback2)(void);
/// F定义指向错误处理的函数指针
void (*errorHandlerCallback2)(uint16_t);


//static volatile 
uint8_t numberOfDevices1;  /*设备数量*/
//static volatile 
uint8_t numberOfDevices2;  /*设备数量*/


/*发送缓冲区的矩阵*/
static uint8_t spi1TxBursts[Powerstep01_1_CMD_ARG_MAX_NB_BYTES][MAX_NUMBER1_OF_DEVICES];
static uint8_t spi1RxBursts[Powerstep01_1_CMD_ARG_MAX_NB_BYTES][MAX_NUMBER1_OF_DEVICES];
/*发送缓冲区的矩阵*/
static uint8_t spi2TxBursts[Powerstep01_2_CMD_ARG_MAX_NB_BYTES][MAX_NUMBER2_OF_DEVICES];
static uint8_t spi2RxBursts[Powerstep01_2_CMD_ARG_MAX_NB_BYTES][MAX_NUMBER2_OF_DEVICES];


static volatile bool spi1PreemtionByIsr = FALSE;
static volatile bool isrFlag1 = FALSE;
static uint16_t powerstep01DriverInstance1 = 0;
static uint8_t BusyPinStatus1 = 0;
static uint8_t FlagPinStatus1 = 0;

static volatile bool spi2PreemtionByIsr = FALSE;
static volatile bool isrFlag2 = FALSE;
static uint16_t powerstep01DriverInstance2 = 0;
static uint8_t BusyPinStatus2 = 0;
static uint8_t FlagPinStatus2 = 0;
/**
  * @}
  */

/* Private function prototypes -----------------------------------------------*/

/** @addtogroup Powerstep01_1_Private_functions
  * @{
  */

void Powerstep01_1_BusyInterruptHandler(void);
int32_t Powerstep01_1_ConvertPosition(uint32_t abs_position_reg);
void Powerstep01_1_ErrorHandler(uint16_t error);
void Powerstep01_1_FlagInterruptHandler(void);
void Powerstep01_1_SendCommand(uint8_t deviceId, uint8_t param, uint32_t value);
extern void Powerstep01_1_SetRegisterToPredefinedValues(uint8_t deviceId);
void Powerstep01_1_WriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte);

void Powerstep01_2_BusyInterruptHandler(void);
int32_t Powerstep01_2_ConvertPosition(uint32_t abs_position_reg);
void Powerstep01_2_ErrorHandler(uint16_t error);
void Powerstep01_2_FlagInterruptHandler(void);
void Powerstep01_2_SendCommand(uint8_t deviceId, uint8_t param, uint32_t value);
void Powerstep01_2_SetRegisterToPredefinedValues(uint8_t deviceId);
void Powerstep01_2_WriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte);
/**
  * @}
  */

/** @defgroup Powerstep01_1_Exported_Variables
  * @{
  */
/// powerSTEP01 电机驱动的函数指针结构体
//分别用于motorDrv_t1结构体的成员按顺序绑定，motorDrv_t1这个结构体定义在motor.h中
extern motorDrv_t1   powerstep01Drv1 =
{
	Powerstep01_1_1_Init,
	Powerstep01_1_ReadId,
	Powerstep01_1_AttachErrorHandler,
	Powerstep01_1_AttachFlagInterrupt,
	Powerstep01_1_AttachBusyInterrupt,
	Powerstep01_1_FlagInterruptHandler,
	0,
	0,
	0,
	0,
	////10------------------------------------
	Powerstep01_1_GetFwVersion,
	Powerstep01_1_GetMark,
	0,
	0,
	Powerstep01_1_GetPosition,
	Powerstep01_1_CmdGoHome,
	Powerstep01_1_CmdGoMark,
	Powerstep01_1_CmdGoTo,
	Powerstep01_1_CmdHardStop,
	Powerstep01_1_CmdMove,
	//20------------------------------------
	0,
	0,
	0,
	0,
	Powerstep01_1_SetHome,
	Powerstep01_1_SetMark,
	0,
	0,
	0,
	0,
	//30------------------------------------
	Powerstep01_1_WaitWhileActive,
	0,
	0,
	Powerstep01_1_CmdGetParam,
	Powerstep01_1_CmdGetStatus,
	Powerstep01_1_CmdNop,
	Powerstep01_1_CmdSetParam,
	0,
	Powerstep01_1_ReleaseReset,
	Powerstep01_1_Reset,
	//40------------------------------------
	Powerstep01_1_SelectStepMode,
	0,
	Powerstep01_1_CmdGoToDir,
	Powerstep01_1_CheckBusyHw,
	Powerstep01_1_CheckStatusHw,
	Powerstep01_1_CmdGoUntil,
	Powerstep01_1_CmdHardHiZ,
	Powerstep01_1_CmdReleaseSw,
	Powerstep01_1_CmdResetDevice,
	Powerstep01_1_CmdResetPos,
	//50------------------------------------
	Powerstep01_1_CmdRun,
	Powerstep01_1_CmdSoftHiZ,
	Powerstep01_1_CmdStepClock,
	Powerstep01_1_FetchAndClearAllStatus,
	Powerstep01_1_GetFetchedStatus,
	Powerstep01_1_GetNbDevices,
	Powerstep01_1_IsDeviceBusy,
	Powerstep01_1_SendQueuedCommands,
	Powerstep01_1_QueueCommands,
	Powerstep01_1_WaitForAllDevicesNotBusy,
	//60------------------------------------
	Powerstep01_1_ErrorHandler,
	Powerstep01_1_BusyInterruptHandler,
	Powerstep01_1_CmdSoftStop,
	Powerstep01_1_StartStepClock,
	Powerstep01_1_StopStepClock
};

extern motorDrv_t1   powerstep01Drv2 =
{
	Powerstep01_2_2_Init,
	Powerstep01_2_ReadId,
	Powerstep01_2_AttachErrorHandler,
	Powerstep01_2_AttachFlagInterrupt,
	Powerstep01_2_AttachBusyInterrupt,
	Powerstep01_2_FlagInterruptHandler,
	0,
	0,
	0,
	0,
	Powerstep01_2_GetFwVersion,
	Powerstep01_2_GetMark,
	0,
	0,
	Powerstep01_2_GetPosition,
	Powerstep01_2_CmdGoHome,
	Powerstep01_2_CmdGoMark,
	Powerstep01_2_CmdGoTo,
	Powerstep01_2_CmdHardStop,
	Powerstep01_2_CmdMove,
	0,
	0,
	0,
	0,
	Powerstep01_2_SetHome,
	Powerstep01_2_SetMark,
	0,
	0,
	0,
	0,
	Powerstep01_2_WaitWhileActive,
	0,
	0,
	Powerstep01_2_CmdGetParam,
	Powerstep01_2_CmdGetStatus,
	Powerstep01_2_CmdNop,
	Powerstep01_2_CmdSetParam,
	0,
	Powerstep01_2_ReleaseReset,
	Powerstep01_2_Reset,
	Powerstep01_2_SelectStepMode,
	0,
	Powerstep01_2_CmdGoToDir,
	Powerstep01_2_CheckBusyHw,
	Powerstep01_2_CheckStatusHw,
	Powerstep01_2_CmdGoUntil,
	Powerstep01_2_CmdHardHiZ,
	Powerstep01_2_CmdReleaseSw,
	Powerstep01_2_CmdResetDevice,
	Powerstep01_2_CmdResetPos,
	Powerstep01_2_CmdRun,
	Powerstep01_2_CmdSoftHiZ,
	Powerstep01_2_CmdStepClock,
	Powerstep01_2_FetchAndClearAllStatus,
	Powerstep01_2_GetFetchedStatus,
	Powerstep01_2_GetNbDevices,
	Powerstep01_2_IsDeviceBusy,
	Powerstep01_2_SendQueuedCommands,
	Powerstep01_2_QueueCommands,
	Powerstep01_2_WaitForAllDevicesNotBusy,
	Powerstep01_2_ErrorHandler,
	Powerstep01_2_BusyInterruptHandler,
	Powerstep01_2_CmdSoftStop,
	Powerstep01_2_StartStepClock,
	Powerstep01_2_StopStepClock
};


/**
  * @}
  */

/** @defgroup Powerstep01_1_library_functions
  * @{
  */

void Poverstep01_1_Init(void)
{
	u8 loop , motor;
	BSP_MotorControl1_Init(BSP_MOTOR_CONTROL_BOARD_ID_POWERSTEP01, 4);

	BSP_MotorControl1_AttachFlagInterrupt(MyFlagInterruptHandler1);//绑定标志中断回调

	/* Attach the function MyBusyInterruptHandler1 (defined below) to the busy interrupt */
	BSP_MotorControl1_AttachBusyInterrupt(MyBusyInterruptHandler1);//绑定繁忙中断回调

	/* Attach the function Error_Handler (defined below) to the error Handler*/
	BSP_MotorControl1_AttachErrorHandler(MyErrorHandler1);//绑定错误中断回调

	for (loop = 0 ; loop < 4 ; loop++)
	{
		BSP_MotorControl1_HardStop(loop);  //停机
		BSP_MotorControl1_CmdResetPos(loop); //标记当前为0位
		motor = loop + 5;
		EncoderRst(motor); //编码器初始化
	}
}

void Powerstep01_1_1_Init(uint8_t nbDevices)
{
	uint8_t  loop;
	numberOfDevices1  =   nbDevices;
	///SPI配置
	Controler_Spi1_GPIO_Init(); ///spi相关IO配置
	Controler_Spi1_Init();
	//       TIM4_Init();
//  /*  OLD 老板更新逻辑也可以 2022.8.24
#ifdef  OLDEVBOARD
	GPIO_ResetBits(GPIOC, Powerstep01_1_Reset_PIN);
	Delayms(500);
	GPIO_SetBits(GPIOC, Powerstep01_1_Reset_PIN);
	Delayms(500);
 //  */
#else    //对powerSTEP01新品啊啊硬件复位
  	GPIO_ResetBits(GPIOD, Powerstep01_2_Reset_PIN);
	Delayms(500);
	GPIO_SetBits(GPIOD, Powerstep01_2_Reset_PIN);
	Delayms(500);  
#endif    
	///未配置时钟初始化
	///无需软件复位
	for (loop = 0; loop < numberOfDevices1; loop++)
	{
		// 将所有的寄存器设置为默认值，电机模式设置为电流驱动
		Powerstep01_1_SetRegisterToPredefinedValues(loop);

		//  Powerstep01_1_CmdSetParam( 0,Powerstep01_1_ALARM_EN,0); ///spi相关IO配置);
		// 将电机设置为高阻态
		Powerstep01_1_CmdHardHiZ(loop);
	}
	Powerstep01_1_CmdSetParam(3, Powerstep01_1_ALARM_EN, 0xA7);
	Powerstep01_1_CmdSetParam(2, Powerstep01_1_ALARM_EN, 0xA7);
	Powerstep01_1_CmdSetParam(1, Powerstep01_1_ALARM_EN, 0xA7);
	Powerstep01_1_CmdSetParam(0, Powerstep01_1_ALARM_EN, 0xA7);
	///清除所有状态寄存器的错误标志
	Powerstep01_1_FetchAndClearAllStatus();


}

/*********************************函数定义*************************************
*函数名称：void Powerstep01_1_1_Init(uint8_t nbDevices)
*输入参数：nbDevices
*输出参数：void
*功能：powerstep电机初始化
*作者：By Liu
*日期：2020-10-17
******************************************************************************/


/******************************************************//**
 * @brief  Attaches a user callback to the error Handler.
 * The call back will be then called each time the library
 * detects an error
 * @param[in] callback Name of the callback to attach
 * to the error Hanlder
 * @retval None
 **********************************************************/
void Powerstep01_1_AttachErrorHandler(void (*callback)(uint16_t))
{
	errorHandlerCallback1 = (void ( *)(uint16_t))callback;
}

/******************************************************//**
 * @brief  Attaches a user callback to the flag Interrupt
 * The call back will be then called each time the status
 * flag pin will be pulled down due to the occurrence of
 * a programmed alarms ( OCD, thermal pre-warning or
 * shutdown, UVLO, wrong command, non-performable command)
 * @param[in] callback Name of the callback to attach
 * to the Flag Interrupt
 * @retval None
 **********************************************************/
void Powerstep01_1_AttachFlagInterrupt(void (*callback)(void))
{
	flagInterruptCallback1 = (void ( *)())callback;
}

/******************************************************//**
 * @brief  Attaches a user callback to the busy Interrupt
 * The call back will be then called each time the busy
 * pin is set or reset
 * @param[in] callback Name of the callback to attach
 * to the Busy Interrupt
 * @retval None
 **********************************************************/
void Powerstep01_1_AttachBusyInterrupt(void (*callback)(void))
{
	busyInterruptCallback1 = (void ( *)())callback;
}

/******************************************************//**
 * @brief Read id
 * @param None
 * @retval Id of the powerSTEP01 Driver Instance
 **********************************************************/
uint16_t Powerstep01_1_ReadId(void)
{
	return(powerstep01DriverInstance1);
}



/******************************************************//**
 * @brief Checks if at least one Powerstep01 is busy by checking
 * busy pin position.
 * The busy pin is shared between all devices.
 * @param None
 * @retval One if at least one Powerstep01 is busy, otherwise zero
 **********************************************************/
uint8_t Powerstep01_1_CheckBusyHw(void)
{
	if (!(BSP_MotorControlBoard1_BUSY_PIN_GetState()))
	{
		return 0x01;
	}
	else
	{
		return 0x00;
	}
}

uint32_t BSP_MotorControlBoard1_BUSY_PIN_GetState()
{
	BusyPinStatus1  =  GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13);

	return BusyPinStatus1;

}

/******************************************************//**
 * @brief Checks if at least one Powerstep01 has an alarm flag set
 * by reading flag pin position.
 * The flag pin is shared between all devices.
 * @param None
 * @retval One if at least one Powerstep01 has an alarm flag set ,
 * otherwise zero
 **********************************************************/
uint8_t Powerstep01_1_CheckStatusHw(void)
{
	if (!(BSP_MotorControlBoard1_FLAG_PIN_GetState()))
	{
		return 0x01;
	}
	else
	{
		return 0x00;
	}
}

uint32_t BSP_MotorControlBoard1_FLAG_PIN_GetState()
{

	FlagPinStatus1   =   GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_12);

	return FlagPinStatus1;
}


/******************************************************//**
 * @brief Issues PowerStep01 Get Param command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] param PowerStep01 register address
 * @retval Register value - 1 to 3 bytes (depends on register)
 *********************************************************/

uint32_t Powerstep01_1_CmdGetParam(uint8_t deviceId, uint32_t param)
{
	uint32_t spiRxData = 0;

	if (numberOfDevices1 > deviceId)
	{
		uint32_t loop;
		uint8_t maxArgumentNbBytes = 0;
		uint8_t spiIndex = numberOfDevices1 - deviceId - 1;

		for (loop = 0; loop < numberOfDevices1; loop++)
		{
			spi1TxBursts[0][loop] = Powerstep01_1_NOP;
			spi1TxBursts[1][loop] = Powerstep01_1_NOP;
			spi1TxBursts[2][loop] = Powerstep01_1_NOP;
			spi1TxBursts[3][loop] = Powerstep01_1_NOP;
			spi1RxBursts[0][loop] = 0;
			spi1RxBursts[1][loop] = 0;
			spi1RxBursts[2][loop] = 0;
			spi1RxBursts[3][loop] = 0;
		}
		switch (param)
		{
			case Powerstep01_1_ABS_POS:
			case Powerstep01_1_MARK:
			case Powerstep01_1_SPEED:
				spi1TxBursts[0][spiIndex] = ((uint8_t)Powerstep01_1_GET_PARAM ) | (param);
				maxArgumentNbBytes = 3;
				break;
			case Powerstep01_1_EL_POS:
			case Powerstep01_1_ACC:
			case Powerstep01_1_DEC:
			case Powerstep01_1_MAX_SPEED:
			case Powerstep01_1_MIN_SPEED:
			case Powerstep01_1_FS_SPD:
			case Powerstep01_1_INT_SPD:
			case Powerstep01_1_CONFIG:
			case Powerstep01_1_GATECFG1:
			case Powerstep01_1_STATUS:
				spi1TxBursts[1][spiIndex] = ((uint8_t)Powerstep01_1_GET_PARAM ) | (param);
				maxArgumentNbBytes = 2;
				break;
			default:
				spi1TxBursts[2][spiIndex] = ((uint8_t)Powerstep01_1_GET_PARAM ) | (param);
				maxArgumentNbBytes = 1;
		}
        __set_PRIMASK(1);//关总中断  2022.10.14
        for (loop = Powerstep01_1_CMD_ARG_MAX_NB_BYTES - 1 - maxArgumentNbBytes;
		        loop < Powerstep01_1_CMD_ARG_MAX_NB_BYTES;
		        loop++)
		{
			Powerstep01_1_WriteBytes(&spi1TxBursts[loop][0],
			                         &spi1RxBursts[loop][0]);

		}

		spiRxData = ((uint32_t)spi1RxBursts[1][spiIndex] << 16) |
		            (spi1RxBursts[2][spiIndex] << 8) |
		            (spi1RxBursts[3][spiIndex]);
        __set_PRIMASK(0);//开总中断   2022.10.14
	}
	return (spiRxData);
}

/******************************************************//**
 * @brief Issues PowerStep01 Get Status command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval Status Register content
 *********************************************************/
uint16_t Powerstep01_1_CmdGetStatus(uint8_t deviceId)
{
	uint16_t status = 0;
	if (numberOfDevices1 > deviceId)
	{
		uint32_t loop;
		uint8_t spiIndex = numberOfDevices1 - deviceId - 1;

		for (loop = 0; loop < numberOfDevices1; loop++)
		{
			spi1TxBursts[0][loop] = Powerstep01_1_NOP;
			spi1TxBursts[1][loop] = Powerstep01_1_NOP;
			spi1TxBursts[2][loop] = Powerstep01_1_NOP;
			spi1TxBursts[3][loop] = Powerstep01_1_NOP;
			spi1RxBursts[0][loop] = 0;
			spi1RxBursts[1][loop] = 0;
			spi1RxBursts[2][loop] = 0;
			spi1RxBursts[3][loop] = 0;
		}
		spi1TxBursts[0][spiIndex] = Powerstep01_1_GET_STATUS;
         __set_PRIMASK(1);//关总中断  2022.10.14
		for (loop = 0; loop < Powerstep01_1_CMD_ARG_NB_BYTES_GET_STATUS + Powerstep01_1_RSP_NB_BYTES_GET_STATUS; loop++)
		{
			Powerstep01_1_WriteBytes(&spi1TxBursts[loop][0], &spi1RxBursts[loop][0]);
		}

		status = (spi1RxBursts[1][spiIndex] << 8) | (spi1RxBursts[2][spiIndex]);
         __set_PRIMASK(0);//开总中断   2022.10.14
	}
	return (status);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go Home command (Shortest path to zero position)
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdGoHome(uint8_t deviceId)//让电机回 Home，也就是回零点。
{
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_GO_HOME, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go Mark command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdGoMark(uint8_t deviceId)//回到之前保存的 Mark(标记) 位置
{
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_GO_MARK, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go To command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] abs_pos absolute position where requested to move
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdGoTo(uint8_t deviceId, int32_t abs_pos)//让电机去绝对位置 abs_pos
{
	Powerstep01_1_SendCommand(deviceId, (uint8_t)Powerstep01_1_GO_TO, abs_pos);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go To Dir command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] direction movement direction
 * @param[in] abs_pos absolute position where requested to move
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdGoToDir(uint8_t deviceId,
                              motorDir_t direction,
                              int32_t abs_pos)//按指定方向去绝对位置
{
	Powerstep01_1_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_1_GO_TO_DIR |
	                          (uint8_t)direction, abs_pos);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go Until command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] action ACTION_RESET or ACTION_COPY
 * @param[in] direction movement direction
 * @param[in] speed
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdGoUntil(uint8_t deviceId,
                              motorAction_t action,
                              motorDir_t direction,
                              uint32_t speed)
{
	uint32_t spd;
	spd = Speed_rmin_to_Par(speed);

	Powerstep01_1_SendCommand(deviceId, (uint8_t)Powerstep01_1_GO_UNTIL | (uint8_t)action | (uint8_t)direction, spd);
}

/******************************************************//**
 * @brief Issues PowerStep01 Hard HiZ command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdHardHiZ(uint8_t deviceId)
{
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_HARD_HIZ, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Hard Stop command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdHardStop(uint8_t deviceId)
{
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_HARD_STOP, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Move command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] direction Movement direction
 * @param[in] n_step number of steps
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdMove(uint8_t deviceId,
                           motorDir_t direction,
                           uint32_t n_step)
{
	Powerstep01_1_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_1_MOVE |
	                          (uint8_t)direction, n_step);
}

/******************************************************//**
 * @brief Issues PowerStep01 NOP command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdNop(uint8_t deviceId)
{
	/* Send NOP operation code to PowerStep01 */
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_NOP, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Release SW command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] action
 * @param[in] direction movement direction
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdReleaseSw(uint8_t deviceId,
                                motorAction_t action,
                                motorDir_t direction)
{
	Powerstep01_1_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_1_RELEASE_SW |
	                          (uint8_t)action |
	                          (uint8_t)direction,
	                          0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Reset Device command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdResetDevice(uint8_t deviceId)
{
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_RESET_DEVICE, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Reset Pos command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdResetPos(uint8_t deviceId)
{
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_RESET_POS, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Run command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] direction Movement direction (FORWARD, BACKWARD)
 * @param[in] speed in steps/s
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdRun(uint8_t deviceId,
                          motorDir_t direction,
                          uint32_t speed)
{
	uint32_t spd;
	spd = Speed_rmin_to_Par(speed);//powerstep 电机写速度函数          /****************************************************************重要************************************************************************/
	Powerstep01_1_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_1_RUN |
	                          (uint8_t)direction, spd);
}

/******************************************************//**
 * @brief Issues the SetParam command to the PowerStep01 of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] param Register adress (Powerstep01_1_ABS_POS, Powerstep01_1_MARK,...)
 * @param[in] value Value to set in the register
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdSetParam(uint8_t deviceId, uint32_t param, uint32_t value)
{

	if (numberOfDevices1 > deviceId)
	{
		uint32_t loop;
		uint8_t maxArgumentNbBytes = 0;//寄存器占用几个字节
		uint8_t spiIndex = numberOfDevices1 - deviceId - 1;

		for (loop = 0; loop < numberOfDevices1; loop++)
		{
			spi1TxBursts[0][loop] = Powerstep01_1_NOP;//先将整个缓存全填充为NOP 1拍命令3拍指令
			spi1TxBursts[1][loop] = Powerstep01_1_NOP;
			spi1TxBursts[2][loop] = Powerstep01_1_NOP;
			spi1TxBursts[3][loop] = Powerstep01_1_NOP;
		}

		switch (param)
		{
			case Powerstep01_1_ABS_POS:
				;
			case Powerstep01_1_MARK:
				spi1TxBursts[0][spiIndex] = ((uint8_t)Powerstep01_1_SET_PARAM ) | (param);//第1拍为命令拍
				spi1TxBursts[1][spiIndex] = (uint8_t)(value >> 16);
				spi1TxBursts[2][spiIndex] = (uint8_t)(value >> 8);
				maxArgumentNbBytes = 3;//3字节寄存器
                                
				break;
			case Powerstep01_1_EL_POS:
			case Powerstep01_1_ACC:
			case Powerstep01_1_DEC:
			case Powerstep01_1_MAX_SPEED:
			case Powerstep01_1_MIN_SPEED:
			case Powerstep01_1_FS_SPD:
			case Powerstep01_1_INT_SPD:
			case Powerstep01_1_CONFIG:
			case Powerstep01_1_GATECFG1:
				spi1TxBursts[1][spiIndex] = ((uint8_t)Powerstep01_1_SET_PARAM ) | (param);//第1拍为命令拍
				spi1TxBursts[2][spiIndex] = (uint8_t)(value >> 8);
				maxArgumentNbBytes = 2;//2字节寄存器
				break;
			default:
				spi1TxBursts[2][spiIndex] = ((uint8_t)Powerstep01_1_SET_PARAM ) | (param);//第1拍为命令拍
				maxArgumentNbBytes = 1;//1字节寄存器
		}
		spi1TxBursts[3][spiIndex] = (uint8_t)(value);//第3拍统一放低8位

		/* SPI transfer */
       __set_PRIMASK(1);//关总中断  2022.10.14
		for (loop = Powerstep01_1_CMD_ARG_MAX_NB_BYTES - 1 - maxArgumentNbBytes;
		        loop < Powerstep01_1_CMD_ARG_MAX_NB_BYTES;
		        loop++)
		{
			Powerstep01_1_WriteBytes(&spi1TxBursts[loop][0], &spi1RxBursts[loop][0]);//SPI事务一次只发一字节的数据

		}
      __set_PRIMASK(0);//开总中断   2022.10.14
	}
}

/******************************************************//**
 * @brief Issues PowerStep01 Soft HiZ command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdSoftHiZ(uint8_t deviceId)
{
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_SOFT_HIZ, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Soft Stop command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdSoftStop(uint8_t deviceId)
{
	Powerstep01_1_SendCommand(deviceId, Powerstep01_1_SOFT_STOP, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Step Clock command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] direction Movement direction (FORWARD, BACKWARD)
 * @retval None
 *********************************************************/
void Powerstep01_1_CmdStepClock(uint8_t deviceId,
                                motorDir_t direction)
{
	Powerstep01_1_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_1_STEP_CLOCK | (uint8_t)direction,
	                          0);
}

/******************************************************//**
 * @brief Fetch and clear status flags of all devices
 * by issuing a GET_STATUS command simultaneously
 * to all devices.
 * Then, the fetched status of each device can be retrieved
 * by using the Powerstep01_1_GetFetchedStatus function
 * provided there is no other calls to functions which
 * use the SPI in between.
 * @param None
 * @retval None
 *********************************************************/
void Powerstep01_1_FetchAndClearAllStatus(void)
{
	uint8_t loop;

	for (loop = 0; loop < numberOfDevices1; loop++)
	{
		spi1TxBursts[0][loop] = Powerstep01_1_GET_STATUS;
		spi1TxBursts[1][loop] = Powerstep01_1_NOP;
		spi1TxBursts[2][loop] = Powerstep01_1_NOP;
		spi1TxBursts[3][loop] = Powerstep01_1_NOP;
		spi1RxBursts[0][loop] = 0;
		spi1RxBursts[1][loop] = 0;
		spi1RxBursts[2][loop] = 0;
		spi1RxBursts[3][loop] = 0;
	}
    __set_PRIMASK(1);//关总中断  2022.10.14
	for (loop = 0;
	        loop < Powerstep01_1_CMD_ARG_NB_BYTES_GET_STATUS +
	        Powerstep01_1_RSP_NB_BYTES_GET_STATUS;
	        loop++)
	{
		Powerstep01_1_WriteBytes(&spi1TxBursts[loop][0], &spi1RxBursts[loop][0]);
	}
     __set_PRIMASK(0);//开总中断   2022.10.14
}

/******************************************************//**
 * @brief Get the value of the STATUS register which was
 * fetched by using Powerstep01_1_FetchAndClearAllStatus.
 * The fetched values are available  as long as there
 * no other calls to functions which use the SPI.
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval Last fetched value of the STATUS register
 *********************************************************/
uint16_t Powerstep01_1_GetFetchedStatus(uint8_t deviceId)
{
	uint16_t status = 0;
	if (numberOfDevices1 > deviceId)
	{
		uint8_t spiIndex = numberOfDevices1 - deviceId - 1;
		status = (spi1RxBursts[1][spiIndex] << 8) | (spi1RxBursts[2][spiIndex]);
	}
	return (status);
}

/******************************************************//**
 * @brief Return motor handle (pointer to the powerSTEP01 motor driver structure)
 * @param None
 * @retval Pointer to the motorDrv_t1 structure
 **********************************************************/
motorDrv_t1 *Powerstep01_1_GetMotorHandle(void)
{
	return (&powerstep01Drv1);//返回电机句柄（指针指向powerSTEP01电机驱动结构）
}

/******************************************************//**
 * @brief Returns the FW version of the library
 * @param None
 * @retval Powerstep01_1_FW_VERSION
 **********************************************************/
uint8_t Powerstep01_1_GetFwVersion(void)
{
	return (Powerstep01_1_FW_VERSION);
}

/******************************************************//**
 * @brief  Returns the mark position  of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval Mark register value converted in a 32b signed integer
 **********************************************************/
int32_t Powerstep01_1_GetMark(uint8_t deviceId)
{
	return Powerstep01_1_ConvertPosition(Powerstep01_1_CmdGetParam(deviceId, Powerstep01_1_MARK));
}

/******************************************************//**
 * @brief Return the number of devices in the daisy chain
 * @param None
 * @retval number of devices from 1 to MAX_NUMBER1_OF_DEVICES
 *********************************************************/
uint8_t Powerstep01_1_GetNbDevices(void)
{
	return (numberOfDevices1);
}

/******************************************************//**
 * @brief  Returns the ABS_POSITION of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval ABS_POSITION register value converted in a 32b signed integer
 **********************************************************/
int32_t Powerstep01_1_GetPosition(uint8_t deviceId)
{
	return Powerstep01_1_ConvertPosition(Powerstep01_1_CmdGetParam(deviceId, Powerstep01_1_ABS_POS));
}

/******************************************************//**
 * @brief Checks if the specified device is busy
 * by reading the Busy flag bit ot its status Register
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval true if device is busy, false zero
 *********************************************************/
bool Powerstep01_1_IsDeviceBusy(uint8_t deviceId)
{
	if (!(Powerstep01_1_CmdGetStatus(deviceId) & Powerstep01_1_STATUS_BUSY))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

/******************************************************//**
 * @brief Put commands in queue before synchronous sending
 * done by calling Powerstep01_1_SendQueuedCommands.
 * Any call to functions that use the SPI between the calls of
 * Powerstep01_1_QueueCommands and Powerstep01_1_SendQueuedCommands
 * will corrupt the queue.
 * A command for each device of the daisy chain must be
 * specified before calling Powerstep01_1_SendQueuedCommands.
 * @param[in] deviceId deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] param Command to queue (all Powerstep01 commmands
 * except Powerstep01_1_SET_PARAM, Powerstep01_1_GET_PARAM,
 * Powerstep01_1_GET_STATUS)
 * @param[in] value argument of the command to queue
 * @retval None
 *********************************************************/
void Powerstep01_1_QueueCommands(uint8_t deviceId, uint8_t param, int32_t value)
{
	if (numberOfDevices1 > deviceId)
	{
		uint8_t spiIndex = numberOfDevices1 - deviceId - 1;

		switch (param & DAISY_CHAIN_COMMAND_MASK)
		{
			case Powerstep01_1_RUN:
				;
			case Powerstep01_1_MOVE:
				;
			case Powerstep01_1_GO_TO:
				;
			case Powerstep01_1_GO_TO_DIR:
				;
			case Powerstep01_1_GO_UNTIL:
				;
			case Powerstep01_1_GO_UNTIL_ACT_CPY:
				spi1TxBursts[0][spiIndex] = param;
				spi1TxBursts[1][spiIndex] = (uint8_t)(value >> 16);
				spi1TxBursts[2][spiIndex] = (uint8_t)(value >> 8);
				spi1TxBursts[3][spiIndex] = (uint8_t)(value);
				break;
			default:
				spi1TxBursts[0][spiIndex] = Powerstep01_1_NOP;
				spi1TxBursts[1][spiIndex] = Powerstep01_1_NOP;
				spi1TxBursts[2][spiIndex] = Powerstep01_1_NOP;
				spi1TxBursts[3][spiIndex] = param;
		}
	}
}

/******************************************************//**
 * @brief  Set the stepping mode
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] stepMode from full step to 1/128 microstep as specified in enum motorStepMode_t
 * @retval None
 **********************************************************/
void Powerstep01_1_SelectStepMode(uint8_t deviceId, motorStepMode_t stepMode)
{
	uint8_t stepModeRegister;
	Powerstep01_1_StepSel_t powerstep01StepMode;

	switch (stepMode)
	{
		case STEP_MODE_FULL:
			powerstep01StepMode = Powerstep01_1_STEP_SEL_1;
			break;
		case STEP_MODE_HALF:
			powerstep01StepMode = Powerstep01_1_STEP_SEL_1_2;
			break;
		case STEP_MODE_1_4:
			powerstep01StepMode = Powerstep01_1_STEP_SEL_1_4;
			break;
		case STEP_MODE_1_8:
			powerstep01StepMode = Powerstep01_1_STEP_SEL_1_8;
			break;
		case STEP_MODE_1_16:
			powerstep01StepMode = Powerstep01_1_STEP_SEL_1_16;
			break;
		case STEP_MODE_1_32:
			powerstep01StepMode = Powerstep01_1_STEP_SEL_1_32;
			break;
		case STEP_MODE_1_64:
			powerstep01StepMode = Powerstep01_1_STEP_SEL_1_64;
			break;
		case STEP_MODE_1_128:
		default:
			powerstep01StepMode = Powerstep01_1_STEP_SEL_1_128;
			break;
	}

	/* Set the powerstep01 in HiZ state */
	Powerstep01_1_CmdHardHiZ(deviceId);

	/* Read Step mode register and clear STEP_SEL field */
	stepModeRegister = (uint8_t)(0xF8 & Powerstep01_1_CmdGetParam(deviceId, Powerstep01_1_STEP_MODE)) ;

	/* Apply new step mode */
	Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STEP_MODE, stepModeRegister | (uint8_t)powerstep01StepMode);

	/* Reset abs pos register */
	Powerstep01_1_CmdResetPos(deviceId);
}

/******************************************************//**
 * @brief Sends commands stored previously in the queue by
 * Powerstep01_1_QueueCommands
 * @param None
 * @retval None
 *********************************************************/
void Powerstep01_1_SendQueuedCommands(void)
{
	uint8_t loop;
     __set_PRIMASK(1);//关总中断  2022.10.14
	for (loop = 0;
	        loop < Powerstep01_1_CMD_ARG_MAX_NB_BYTES;
	        loop++)
	{
		Powerstep01_1_WriteBytes(&spi1TxBursts[loop][0], &spi1RxBursts[loop][0]);
	}
     __set_PRIMASK(0);//开总中断   2022.10.14
}

/******************************************************//**
 * @brief  Sets current position to be the Home position (ABS pos set to 0)
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void Powerstep01_1_SetHome(uint8_t deviceId)
{
	Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ABS_POS, 0);
}

/******************************************************//**
 * @brief  Sets current position to be the Mark position
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void Powerstep01_1_SetMark(uint8_t deviceId)
{
	uint32_t mark = Powerstep01_1_CmdGetParam(deviceId, Powerstep01_1_ABS_POS);
	Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MARK, mark);
}

/******************************************************//**
 * @brief  Locks until the device becomes not busy
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
	//int32_t value1 = 0 ;
	//int32_t value2 = 0 ;
void Powerstep01_1_WaitWhileActive(uint8_t deviceId)//等待电机运行完成
{
	/* Wait while motor is running */
	/*1.电机运行到位
	  2.外部按钮紧急停止

	  @PS 电气测试时，要求实时查询位置并答复上位机
	*/
	int32_t value1 = 0 ;
	int32_t value2 = 0 ;
    int32_t value1T = 0 ;
	int32_t value2T = 0 ;   
    unsigned int iCoutStep=0;
    unsigned int iCoutSExit=0;
	while (1)
	{
		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE); // 2022.01.18临时添加

		if (Powerstep01_1_IsDeviceBusy(deviceId) == 0) //电机运行到位停止
		{
			
            value1 = Powerstep01_1_GetPosition(deviceId);
            CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
            
            StepMotoRunInfo[deviceId].iMotorRunPos=value1; //2024.9.13//把位置写到全局运行状态里，供别的地方用
        
            if(deviceId==2)
            {
                StepMotoRunInfo[deviceId].iMotorBMQ=Get_Encoder(2);//读取编码器的值
            
             }             
            
            WriteAllPowerSaveInfo(); //2024.9.21 上电掉电参数初始化
            iCoutSExit++;
            if(iCoutSExit>8)
            {  
            
              break;
            }
		}
		else
		{
			value1 = Powerstep01_1_GetPosition(deviceId);
             if(iCoutStep%8==1)
            {
              value1T=value1;
             } 

		}
        		//开中断
		CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
        
        
        StepMotoRunInfo[deviceId].iMotorRunPos=value1; //2024.9.13
        if(deviceId==2)
        {
            StepMotoRunInfo[2].iMotorBMQ=Get_Encoder(2);
        
         }  
        WriteAllPowerSaveInfo(); //2024.9.14     
        

        
        IWDG_ReloadCounter();	//喂狗   2023.4.18

		if (s_ExtiStopState == 1) //只要有外部急停，退出死循环
		{
			s_ExtiStopState = 0;  //清除急停标志位
			s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
			//Powerstep01_1_CmdHardStop(deviceId);
			Powerstep01_1_CmdSoftStop(deviceId);
			WorkInfo.cEmageStop = 1; 
			break;
		}

        
        if(s_PlateLRM==1) //2022.8.31//处理特殊报警
        {
            if(s_SpecialAlarmType==2) //摆臂保护
            {
              
                s_SewWorkState = 3;
                s_MotorFaultFlag = 0;  //电机故障 
                s_MotorOutFlag = 0;  //电机失步
                s_ExtiStopState = 0;//清除标志位
                s_StepStopState = 1;  // 添加步序终止标志位
                
                Powerstep01_1_CmdHardStop(deviceId);       
                
                BackLedLevel(s_LedLevelArr[1]);    //灯亮
            
              }  
        
          }  
     
       
        DelayMS(2); //20223.5.25   Delayms  时间太短
        iCoutStep++;
        
		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE); //临时添加   
		
		if (Powerstep01_1_IsDeviceBusy(deviceId) == 0) //电机运行到位停止
		{
			
            value2 = Powerstep01_1_GetPosition(deviceId);
            CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
            
            StepMotoRunInfo[deviceId].iMotorRunPos=value2; //2024.9.13
        
            if(deviceId==2)
            {
                StepMotoRunInfo[deviceId].iMotorBMQ=Get_Encoder(2);
            
             }     
                
             WriteAllPowerSaveInfo(); //2024.9.21上电掉电参数初始化
             iCoutSExit++;
            if(iCoutSExit>8)
            {  
            
              break;
            }
		}
		else
		{
			value2 = Powerstep01_1_GetPosition(deviceId);
            if(iCoutStep%8==7)
            {
              value1T=value1;
             }  
		}
        		//开中断
		CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);// 2022.01.18临时添加
        
        StepMotoRunInfo[deviceId].iMotorRunPos=value2; //2024.9.13记录运行中的位置 
    
        
        if(deviceId==2)
        {
            StepMotoRunInfo[deviceId].iMotorBMQ=Get_Encoder(2);//读取编码器的值
        
         }  
        WriteAllPowerSaveInfo(); //2024.9.14     
        
        
//		Delayms(50); 

		if ((value1T == value2T)&&(iCoutStep%8==7))
		{
#ifndef NOSTEPMOTOTIMEOUT
			//没走报错
			s_SewWorkState = 3;
			s_MotorFaultFlag = 1;  //电机故障 
			s_MotorOutFlag = 1;  //电机失步
			s_ExtiStopState = 0;//清除标志位
			s_StepStopState = 1;  // 添加步序终止标志位
            BackLedLevel(s_LedLevelArr[1]);    //灯亮
			
			Powerstep01_1_CmdHardStop(deviceId);
			break;
#else
			break;
#endif
		}
      

		Delayms(1); //2024.9.18  50
	}
}

/******************************************************//**
 * @brief  Locks until all devices become not busy
 * @param None
 * @retval None
 **********************************************************/
void Powerstep01_1_WaitForAllDevicesNotBusy(void)
{
	bool busy = TRUE;
	uint8_t loop;

	/* Wait while at least one is active */
	while (busy)
	{
		busy = FALSE;
		for (loop = 0; loop < numberOfDevices1; loop++)
		{
			busy  |= Powerstep01_1_IsDeviceBusy(loop);
		}

	}
}

/******************************************************//**
 * @brief  Handlers of the busy interrupt which calls the user callback (if defined)
 * @param None
 * @retval None
 **********************************************************/
void Powerstep01_1_BusyInterruptHandler(void)
{
	if (busyInterruptCallback1 != 0)
	{
		/* Set isr flag */
		isrFlag1 = TRUE;

		busyInterruptCallback1();

		/* Reset isr flag */
		isrFlag1 = FALSE;
	}
}

/******************************************************//**
 * @brief  Start the step clock by using the given frequency
 * @param[in] newFreq in Hz of the step clock
 * @retval None
 * @note The frequency is directly the current speed of the device
 **********************************************************/


/******************************************************//**
 * @brief  Stops the PWM uses for the step clock
 * @param  None
 * @retval None
 **********************************************************/
void Powerstep01_1_StartStepClock(uint16_t speed)//定时器输出 PWM/脉冲，作为外部 STEP CLOCK 信号给驱动芯片
{
	RCC_ClocksTypeDef  RCC_Clocks;

	RCC_GetClocksFreq(&RCC_Clocks);
	uint16_t newFreq = speed * 200 * (0x0001 << Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_0) / 60;
	uint32_t sysFreq = RCC_Clocks.SYSCLK_Frequency;
	uint32_t period  = (sysFreq / (TIMER_PRESCALER * newFreq) - 1); //ARR计算

	TIM_SetAutoreload(TIM8, period);   //写入ARR
	TIM_SetCompare1(TIM8, period >> 1);    //占空比50
	//	TIM_SetCompare3(TIM4, period >> 1);
	//	TIM_SetCompare4(TIM4, period >> 1);


	//	HAL_TIM_PWM_Start_IT1(TIM4, TIM_Channel_1);
	//	HAL_TIM_PWM_Start_IT1(TIM4, TIM_Channel_3);
	HAL_TIM_PWM_Start_IT1(TIM8, TIM_Channel_1);
}

void  Powerstep01_1_StopStepClock(void)
{

	HAL_TIM_PWM_Stop_IT1(TIM8, TIM_Channel_1);
	HAL_TIM_PWM_Stop_IT1(TIM4, TIM_Channel_3);
	HAL_TIM_PWM_Stop_IT1(TIM4, TIM_Channel_4);

}

void HAL_TIM_PWM_Stop_IT1(TIM_TypeDef *TIMx, uint32_t TIM_Channelx)
{
	TIM_TypeDef *TIM;
	TIM = TIMx;

	switch (TIM_Channelx)
	{
		case TIM_Channel_1:
		{
			/* Enable the TIM Capture/Compare 1 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC1, DISABLE);
		}
		break;

		case TIM_Channel_2:
		{
			/* Enable the TIM Capture/Compare 2 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC2, DISABLE);
		}
		break;

		case TIM_Channel_3:
		{
			/* Enable the TIM Capture/Compare 3 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC3, DISABLE);
		}
		break;

		case TIM_Channel_4:
		{
			/* Enable the TIM Capture/Compare 4 interrupt */
			//  TIM_ITConfig(TIM, TIM_IT_CC4, DISABLE);
		}
		break;

		default:
			break;
	}

	TIM_CCxCmd(TIM, TIM_Channelx, TIM_CCx_Disable);


	TIM_CtrlPWMOutputs(TIM, ENABLE);
	TIM_Cmd(TIM, ENABLE);




}



void HAL_TIM_PWM_Start_IT1(TIM_TypeDef *TIMx, uint32_t TIM_Channelx)
{
	TIM_TypeDef *TIM;
	TIM = TIMx;

	switch (TIM_Channelx)
	{
		case TIM_Channel_1:
		{
			/* Enable the TIM Capture/Compare 1 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC1, ENABLE);
		}
		break;

		case TIM_Channel_2:
		{
			/* Enable the TIM Capture/Compare 2 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC2, ENABLE);
		}
		break;

		case TIM_Channel_3:
		{
			/* Enable the TIM Capture/Compare 3 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC3, ENABLE);
		}
		break;

		case TIM_Channel_4:
		{
			/* Enable the TIM Capture/Compare 4 interrupt */
			//  TIM_ITConfig(TIM, TIM_IT_CC4, ENABLE);
		}
		break;

		default:
			break;
	}

	TIM_CCxCmd(TIM, TIM_Channelx, TIM_CCx_Enable);


	//TIM_CtrlPWMOutputs(TIM, ENABLE);
	TIM_Cmd(TIM, ENABLE);

}



/******************************************************//**
 * @brief  Converts the ABS_POSITION register value to a 32b signed integer
 * @param[in] abs_position_reg value of the ABS_POSITION register
 * @retval operation_result 32b signed integer corresponding to the absolute position
 **********************************************************/
int32_t Powerstep01_1_ConvertPosition(uint32_t abs_position_reg)
{
	int32_t operation_result;

	if (abs_position_reg & Powerstep01_1_ABS_POS_SIGN_BIT_MASK)
	{
		/* Negative register value */
		abs_position_reg = ~abs_position_reg;
		abs_position_reg += 1;

		operation_result = (int32_t) (abs_position_reg & Powerstep01_1_ABS_POS_VALUE_MASK);
		operation_result = -operation_result;
	}
	else
	{
		operation_result = (int32_t) abs_position_reg;
	}
	return operation_result;
}

/******************************************************//**
 * @brief  Releases the Powerstep01 reset (pin set to High) of all devices
 * @param  None
 * @retval None
 **********************************************************/
void Powerstep01_1_ReleaseReset(void)
{

}

/******************************************************//**
 * @brief  Resets the Powerstep01 (reset pin set to low) of all devices
 * @param  None
 * @retval None
 **********************************************************/
void Powerstep01_1_Reset(void)
{

}

/******************************************************//**
 * @brief Error handler which calls the user callback (if defined)
 * @param[in] error Number of the error
 * @retval None
 **********************************************************/
void Powerstep01_1_ErrorHandler(uint16_t error)
{
	if (errorHandlerCallback1 != 0)
	{
		errorHandlerCallback1(error);
	}
	else
	{
		while (1)
		{
			/* Infinite loop */
		}
	}
}

/******************************************************//**
 * @brief  Handlers of the flag interrupt which calls the user callback (if defined)
 * @param None
 * @retval None
 **********************************************************/
void Powerstep01_1_FlagInterruptHandler(void)
{
	if (flagInterruptCallback1 != 0)
	{
		/* Set isr flag */
		isrFlag1 = TRUE;

		flagInterruptCallback1();

		/* Reset isr flag */
		isrFlag1 = FALSE;
	}
}

/******************************************************//**
 * @brief  Sends a command to a given device Id via the SPI
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] param Command to send (all Powerstep01 commmands
 * except Powerstep01_1_SET_PARAM, Powerstep01_1_GET_PARAM,
 * Powerstep01_1_GET_STATUS)
 * @param[in] value arguments to send on 32 bits
 * @retval None
 **********************************************************/
void Powerstep01_1_SendCommand(uint8_t deviceId, uint8_t param, uint32_t value)
{
	if (numberOfDevices1 > deviceId)//deviceId在0 ~ numberOfDevices1-1 是合法的
        {
		uint32_t loop;
		uint8_t maxArgumentNbBytes = 0;//命令参数长度
		uint8_t spiIndex = numberOfDevices1 - deviceId - 1;

		for (loop = 0; loop < numberOfDevices1; loop++)
		{
			spi1TxBursts[0][loop] = Powerstep01_1_NOP;
			spi1TxBursts[1][loop] = Powerstep01_1_NOP;
			spi1TxBursts[2][loop] = Powerstep01_1_NOP;
			spi1TxBursts[3][loop] = Powerstep01_1_NOP;
			//     spi1TxBursts[4][loop] = Powerstep01_1_NOP;
			//     spi1TxBursts[5][loop] = Powerstep01_1_NOP;
			//     spi1TxBursts[6][loop] = Powerstep01_1_NOP;
		}
		switch (param & DAISY_CHAIN_COMMAND_MASK)
		{
			case Powerstep01_1_GO_TO:
			case Powerstep01_1_GO_TO_DIR:
				value = value & Powerstep01_1_ABS_POS_VALUE_MASK;
			case Powerstep01_1_RUN:
			case Powerstep01_1_MOVE:
			case Powerstep01_1_GO_UNTIL:
			case Powerstep01_1_GO_UNTIL_ACT_CPY://1拍命令需要带3个拍字节参数（带参数的命令）
				spi1TxBursts[0][spiIndex] = param;
				spi1TxBursts[1][spiIndex] = (uint8_t)(value >> 16);
				spi1TxBursts[2][spiIndex] = (uint8_t)(value >> 8);
				spi1TxBursts[3][spiIndex] = (uint8_t)(value);
				maxArgumentNbBytes = 3;
				break;
			default://其他命令按不带参数的命令处理
				spi1TxBursts[0][spiIndex] = Powerstep01_1_NOP;
				spi1TxBursts[1][spiIndex] = Powerstep01_1_NOP;
				spi1TxBursts[2][spiIndex] = Powerstep01_1_NOP;
				spi1TxBursts[3][spiIndex] = param;
		}
         __set_PRIMASK(1);//关总中断  2022.10.14
		for (loop = Powerstep01_1_CMD_ARG_MAX_NB_BYTES - 1 - maxArgumentNbBytes;
		        loop < Powerstep01_1_CMD_ARG_MAX_NB_BYTES;
		        loop++)
		{
			Powerstep01_1_WriteBytes(&spi1TxBursts[loop][0], &spi1RxBursts[loop][0]);
		}
        __set_PRIMASK(0);//开总中断   2022.10.14
	}
}
/******************************************************//**
 * @brief  Sets the registers of the Powerstep01 to their predefined values
 * from Powerstep01_1_target_config.h
 * @param[in] deviceId (from 0 to 2)
 * @retval None
 **********************************************************/
void Powerstep01_1_SetRegisterToPredefinedValues(uint8_t deviceId)
{


	Powerstep01_1_CmVm_t cmVm;

	Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ABS_POS, 0);    //设置位置寄存器为零
	Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_EL_POS, 0);     //电气位置
	Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MARK, 0);       //标定位置寄存器

	switch (deviceId)
	{
		case 0:
			cmVm = Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_0;
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ACC,       AccDec_Steps_to_Par(Powerstep01_1_CONF_PARAM_ACC_DEVICE_0));   //加速寄存器      +
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_DEC,       AccDec_Steps_to_Par(Powerstep01_1_CONF_PARAM_DEC_DEVICE_0));   //减速度寄存器
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MAX_SPEED, MaxSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_MAX_SPEED_DEVICE_0));  //最大速度
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MIN_SPEED, Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_0|
			//                                                            MinSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_MIN_SPEED_DEVICE_0));


			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ACC,        AccDec_rmin2_to_Par(Powerstep01_1_rmin2_Par_ACC_DEVICE_0)   );   //加速寄存器      +
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_DEC,        AccDec_rmin2_to_Par(Powerstep01_1_rmin2_Par_DEC_DEVICE_0));   //减速度寄存器
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MAX_SPEED,  MaxSpd_rmin_to_Par(Powerstep01_1_rmin_Par_MAX_SPEED_DEVICE_0));  //最大速度
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MIN_SPEED, Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_0 |
			                          MinSpd_rmin_to_Par(Powerstep01_1_rmin_Par_MIN_SPEED_DEVICE_0));    //最小速度



			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FS_SPD,    Powerstep01_1_CONF_PARAM_BOOST_MODE_DEVICE_0 |
			                          FSSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_FS_SPD_DEVICE_0));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_INT_SPD,   IntSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_INT_SPD_DEVICE_0)); //voltage mode only but not redefined for current mode仅电压模式
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_K_THERM,   KTherm_to_Par(Powerstep01_1_CONF_PARAM_K_THERM_DEVICE_0));       //voltage mode only but not redefined for current mode仅电压模式
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_OCD_TH,    (uint8_t)Powerstep01_1_CONF_PARAM_OCD_TH_DEVICE_0);             //电流阈值281.25mv   +
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STALL_TH,  StallTh_to_Par(Powerstep01_1_CONF_PARAM_STALL_TH_DEVICE_0));      //voltage mode only but not redefined for current mode仅电压模式
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STEP_MODE, (uint8_t)Powerstep01_1_CONF_PARAM_SYNC_MODE_DEVICE_0 |     //2020.2.24  电流模式
			                          (uint8_t)Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_0 |    //并且将1/16微步模式
			                          (uint8_t)Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_0);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ALARM_EN,  Powerstep01_1_CONF_PARAM_ALARM_EN_DEVICE_0);       //报警寄存器设定报警条件
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_GATECFG1,  (uint16_t)Powerstep01_1_CONF_PARAM_IGATE_DEVICE_0 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TCC_DEVICE_0   |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TBOOST_DEVICE_0 |  //mocs管的相关参数
			                          (uint16_t)Powerstep01_1_CONF_PARAM_WD_EN_DEVICE_0);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_GATECFG2,  (uint16_t)Powerstep01_1_CONF_PARAM_TBLANK_DEVICE_0 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TDT_DEVICE_0);

			// Voltage mode
			if (cmVm == Powerstep01_1_CM_VM_VOLTAGE)
			{
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_HOLD,  Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_HOLD_DEVICE_0));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_RUN,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_RUN_DEVICE_0));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_ACC,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_ACC_DEVICE_0));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_DEC,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_DEC_DEVICE_0));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ST_SLP,     BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_ST_SLP_DEVICE_0));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FN_SLP_ACC, BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_FN_SLP_ACC_DEVICE_0));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FN_SLP_DEC, BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_FN_SLP_DEC_DEVICE_0));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_CONFIG,     (uint16_t)Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_0 |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_0       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VS_COMP_DEVICE_0       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_0         |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_0       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_0        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PWM_DIV_DEVICE_0       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PWM_MUL_DEVICE_0);
			}
			else
			{
				// Current mode
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_HOLD, Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_0));          //hold状态下的电流
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_RUN,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_0));           //Run状态下的电流
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_ACC,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_0));           //ACC状态下的电流
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_DEC,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_0));           //DEC状态下的电流
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_T_FAST,    (uint8_t)Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_0 |          //最大衰减时间
				                          (uint8_t)Powerstep01_1_CONF_PARAM_FAST_STEP_DEVICE_0);             //和最大衰减步长
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TON_MIN,   Tmin_Time_to_Par(Powerstep01_1_CONF_PARAM_TON_MIN_DEVICE_0));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TOFF_MIN,  Tmin_Time_to_Par(Powerstep01_1_CONF_PARAM_TOFF_MIN_DEVICE_0));

				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_CONFIG,    (uint16_t)Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_0 |        //16Mhz内部时钟，2MhzOSCOUT
				                          (uint16_t)Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_0       |           //不使用外部开关
				                          (uint16_t)Powerstep01_1_CONF_PARAM_TQ_REG_DEVICE_0        |           //不使用电压补偿
				                          (uint16_t)Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_0         |            //过流时不会强行断桥
				                          (uint16_t)Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_0       |             //UVLO保护的标准
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_0        |             //VCC调节的电压
				                          (uint16_t)Powerstep01_1_CONF_PARAM_TSW_DEVICE_0           |             //设置转换周期
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PRED_EN_DEVICE_0);                   //启用电流控制方法
			}
			break;

		case 1:
			cmVm = Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_1;
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ACC,       AccDec_Steps_to_Par(Powerstep01_1_CONF_PARAM_ACC_DEVICE_1));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_DEC,       AccDec_Steps_to_Par(Powerstep01_1_CONF_PARAM_DEC_DEVICE_1));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MAX_SPEED, MaxSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_MAX_SPEED_DEVICE_1));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MIN_SPEED, Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_1|
			//                                                            MinSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_MIN_SPEED_DEVICE_1));
			//
			//
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ACC,      AccDec_rmin2_to_Par(Powerstep01_1_rmin2_Par_ACC_DEVICE_1));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_DEC,        AccDec_rmin2_to_Par(Powerstep01_1_rmin2_Par_DEC_DEVICE_1));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MAX_SPEED,  MaxSpd_rmin_to_Par(Powerstep01_1_rmin_Par_MAX_SPEED_DEVICE_1));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MIN_SPEED, Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_1 |
			                          MinSpd_rmin_to_Par(Powerstep01_1_rmin_Par_MIN_SPEED_DEVICE_1));



			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FS_SPD,    Powerstep01_1_CONF_PARAM_BOOST_MODE_DEVICE_1 |
			                          FSSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_FS_SPD_DEVICE_1));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_INT_SPD,   IntSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_INT_SPD_DEVICE_1)); //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_K_THERM,   KTherm_to_Par(Powerstep01_1_CONF_PARAM_K_THERM_DEVICE_1));       //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_OCD_TH,    (uint8_t)Powerstep01_1_CONF_PARAM_OCD_TH_DEVICE_1);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STALL_TH,  StallTh_to_Par(Powerstep01_1_CONF_PARAM_STALL_TH_DEVICE_1));      //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STEP_MODE, (uint8_t)Powerstep01_1_CONF_PARAM_SYNC_MODE_DEVICE_1 |
			                          (uint8_t)Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_1 |
			                          (uint8_t)Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_1);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ALARM_EN,  Powerstep01_1_CONF_PARAM_ALARM_EN_DEVICE_1);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_GATECFG1,  (uint16_t)Powerstep01_1_CONF_PARAM_IGATE_DEVICE_1 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TCC_DEVICE_1   |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TBOOST_DEVICE_1 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_WD_EN_DEVICE_1);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_GATECFG2,  (uint16_t)Powerstep01_1_CONF_PARAM_TBLANK_DEVICE_1 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TDT_DEVICE_1);

			// Voltage mode
			if (cmVm == Powerstep01_1_CM_VM_VOLTAGE)
			{
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_HOLD,  Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_HOLD_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_RUN,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_RUN_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_ACC,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_ACC_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_DEC,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_DEC_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ST_SLP,     BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_ST_SLP_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FN_SLP_ACC, BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_FN_SLP_ACC_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FN_SLP_DEC, BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_FN_SLP_DEC_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_CONFIG,     (uint16_t)Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_1 |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_1       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VS_COMP_DEVICE_1       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_1         |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_1       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_1        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PWM_DIV_DEVICE_1       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PWM_MUL_DEVICE_1);
			}
			else
			{
				// Current mode
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_HOLD, Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_RUN,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_ACC,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_DEC,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_T_FAST,    (uint8_t)Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_1 |
				                          (uint8_t)Powerstep01_1_CONF_PARAM_FAST_STEP_DEVICE_1);
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TON_MIN,   Tmin_Time_to_Par(Powerstep01_1_CONF_PARAM_TON_MIN_DEVICE_1));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TOFF_MIN,  Tmin_Time_to_Par(Powerstep01_1_CONF_PARAM_TOFF_MIN_DEVICE_1));

				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_CONFIG,    (uint16_t)Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_1 |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_1       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_TQ_REG_DEVICE_1        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_1         |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_1       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_1        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_TSW_DEVICE_1           |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PRED_EN_DEVICE_1);
			}
			break;
		case 2:
			cmVm = Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_2;
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ACC,       AccDec_Steps_to_Par(Powerstep01_1_CONF_PARAM_ACC_DEVICE_2));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_DEC,       AccDec_Steps_to_Par(Powerstep01_1_CONF_PARAM_DEC_DEVICE_2));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MAX_SPEED, MaxSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_MAX_SPEED_DEVICE_2));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MIN_SPEED, Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_2|
			//                                                            MinSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_MIN_SPEED_DEVICE_2));

			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ACC,      AccDec_rmin2_to_Par(Powerstep01_1_rmin2_Par_ACC_DEVICE_2));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_DEC,        AccDec_rmin2_to_Par(Powerstep01_1_rmin2_Par_DEC_DEVICE_2));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MAX_SPEED,  MaxSpd_rmin_to_Par(Powerstep01_1_rmin_Par_MAX_SPEED_DEVICE_2));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MIN_SPEED, Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_2 |
			                          MinSpd_rmin_to_Par(Powerstep01_1_rmin_Par_MIN_SPEED_DEVICE_2));



			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FS_SPD,    Powerstep01_1_CONF_PARAM_BOOST_MODE_DEVICE_2 |
			                          FSSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_FS_SPD_DEVICE_2));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_INT_SPD,   IntSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_INT_SPD_DEVICE_2)); //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_K_THERM,   KTherm_to_Par(Powerstep01_1_CONF_PARAM_K_THERM_DEVICE_2));       //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_OCD_TH,    (uint8_t)Powerstep01_1_CONF_PARAM_OCD_TH_DEVICE_2);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STALL_TH,  StallTh_to_Par(Powerstep01_1_CONF_PARAM_STALL_TH_DEVICE_2));      //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STEP_MODE, (uint8_t)Powerstep01_1_CONF_PARAM_SYNC_MODE_DEVICE_2 |
			                          (uint8_t)Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_2 |
			                          (uint8_t)Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_2);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ALARM_EN,  Powerstep01_1_CONF_PARAM_ALARM_EN_DEVICE_2);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_GATECFG1,  (uint16_t)Powerstep01_1_CONF_PARAM_IGATE_DEVICE_2 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TCC_DEVICE_2   |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TBOOST_DEVICE_2 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_WD_EN_DEVICE_2);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_GATECFG2,  (uint16_t)Powerstep01_1_CONF_PARAM_TBLANK_DEVICE_2 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TDT_DEVICE_2);

			// Voltage mode
			if (cmVm == Powerstep01_1_CM_VM_VOLTAGE)
			{
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_HOLD,  Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_HOLD_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_RUN,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_RUN_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_ACC,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_ACC_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_DEC,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_DEC_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ST_SLP,     BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_ST_SLP_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FN_SLP_ACC, BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_FN_SLP_ACC_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FN_SLP_DEC, BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_FN_SLP_DEC_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_CONFIG,     (uint16_t)Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_2 |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_2       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VS_COMP_DEVICE_2       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_2         |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_2       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_2        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PWM_DIV_DEVICE_2       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PWM_MUL_DEVICE_2);
			}
			else
			{
				// Current mode
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_HOLD, Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_RUN,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_ACC,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_DEC,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_T_FAST,    (uint8_t)Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_2 |
				                          (uint8_t)Powerstep01_1_CONF_PARAM_FAST_STEP_DEVICE_2);
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TON_MIN,   Tmin_Time_to_Par(Powerstep01_1_CONF_PARAM_TON_MIN_DEVICE_2));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TOFF_MIN,  Tmin_Time_to_Par(Powerstep01_1_CONF_PARAM_TOFF_MIN_DEVICE_2));

				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_CONFIG,    (uint16_t)Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_2 |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_2       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_TQ_REG_DEVICE_2        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_2         |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_2       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_2        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_TSW_DEVICE_2           |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PRED_EN_DEVICE_2);
			}
			break;

		case 3 :
			cmVm = Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_3;
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ACC,       AccDec_Steps_to_Par(Powerstep01_1_CONF_PARAM_ACC_DEVICE_3));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_DEC,       AccDec_Steps_to_Par(Powerstep01_1_CONF_PARAM_DEC_DEVICE_3));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MAX_SPEED, MaxSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_MAX_SPEED_DEVICE_3));
			//      Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MIN_SPEED, Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_3|
			//                                                            MinSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_MIN_SPEED_DEVICE_3));

			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ACC,      AccDec_rmin2_to_Par(Powerstep01_1_rmin2_Par_ACC_DEVICE_3));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_DEC,        AccDec_rmin2_to_Par(Powerstep01_1_rmin2_Par_DEC_DEVICE_3));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MAX_SPEED,  MaxSpd_rmin_to_Par(Powerstep01_1_rmin_Par_MAX_SPEED_DEVICE_3));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_MIN_SPEED, Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_3 |
			                          MinSpd_rmin_to_Par(Powerstep01_1_rmin_Par_MIN_SPEED_DEVICE_3));



			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FS_SPD,    Powerstep01_1_CONF_PARAM_BOOST_MODE_DEVICE_3 |
			                          FSSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_FS_SPD_DEVICE_3));
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_INT_SPD,   IntSpd_Steps_to_Par(Powerstep01_1_CONF_PARAM_INT_SPD_DEVICE_3)); //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_K_THERM,   KTherm_to_Par(Powerstep01_1_CONF_PARAM_K_THERM_DEVICE_3));       //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_OCD_TH,    (uint8_t)Powerstep01_1_CONF_PARAM_OCD_TH_DEVICE_3);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STALL_TH,  StallTh_to_Par(Powerstep01_1_CONF_PARAM_STALL_TH_DEVICE_3));      //voltage mode only but not redefined for current mode
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_STEP_MODE, (uint8_t)Powerstep01_1_CONF_PARAM_SYNC_MODE_DEVICE_3 |
			                          (uint8_t)Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_3 |
			                          (uint8_t)Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_3);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ALARM_EN,  Powerstep01_1_CONF_PARAM_ALARM_EN_DEVICE_3);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_GATECFG1,  (uint16_t)Powerstep01_1_CONF_PARAM_IGATE_DEVICE_3 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TCC_DEVICE_3   |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TBOOST_DEVICE_3 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_WD_EN_DEVICE_3);
			Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_GATECFG2,  (uint16_t)Powerstep01_1_CONF_PARAM_TBLANK_DEVICE_3 |
			                          (uint16_t)Powerstep01_1_CONF_PARAM_TDT_DEVICE_3);

			// Voltage mode
			if (cmVm == Powerstep01_1_CM_VM_VOLTAGE)
			{
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_HOLD,  Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_HOLD_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_RUN,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_RUN_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_ACC,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_ACC_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_KVAL_DEC,   Kval_Perc_to_Par(Powerstep01_1_CONF_PARAM_KVAL_DEC_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_ST_SLP,     BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_ST_SLP_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FN_SLP_ACC, BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_FN_SLP_ACC_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_FN_SLP_DEC, BEMF_Slope_Perc_to_Par(Powerstep01_1_CONF_PARAM_FN_SLP_DEC_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_CONFIG,     (uint16_t)Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_3 |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_3      |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VS_COMP_DEVICE_3       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_3        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_3       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_3        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PWM_DIV_DEVICE_3       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PWM_MUL_DEVICE_3);
			}
			else
			{
				// Current mode
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_HOLD, Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_RUN,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_ACC,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TVAL_DEC,  Tval_Real_Current_to_Par(Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_T_FAST,    (uint8_t)Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_3 |
				                          (uint8_t)Powerstep01_1_CONF_PARAM_FAST_STEP_DEVICE_3);
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TON_MIN,   Tmin_Time_to_Par(Powerstep01_1_CONF_PARAM_TON_MIN_DEVICE_3));
				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_TOFF_MIN,  Tmin_Time_to_Par(Powerstep01_1_CONF_PARAM_TOFF_MIN_DEVICE_3));

				Powerstep01_1_CmdSetParam(deviceId, Powerstep01_1_CONFIG,    (uint16_t)Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_3 |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_3       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_TQ_REG_DEVICE_3        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_3         |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_3       |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_3        |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_TSW_DEVICE_3           |
				                          (uint16_t)Powerstep01_1_CONF_PARAM_PRED_EN_DEVICE_3);
			}
			break;



	}
}


/******************************************************//**
 * @brief Write and receive a byte via SPI
 * @param[in] pByteToTransmit pointer to the byte to transmit
 * @param[in] pReceivedByte pointer to the received byte
 * @retval None
 *********************************************************/
void Powerstep01_1_WriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte)
{
	if (BSP_MotorControlBoard1_SpiWriteBytes(pByteToTransmit, pReceivedByte, numberOfDevices1) != 0)
	{
		Powerstep01_1_ErrorHandler(Powerstep01_1_ERROR_1);
	}

	if (isrFlag1)
	{
		spi1PreemtionByIsr = TRUE;
	}
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
void MyFlagInterruptHandler1(void)
{
	/* Get the value of the status register via the command GET_STATUS */
	uint16_t statusRegister = BSP_MotorControl1_CmdGetStatus(0);

	/* Check HIZ flag: if set, power brigdes are disabled */
	if ((statusRegister & Powerstep01_1_STATUS_HIZ) == Powerstep01_1_STATUS_HIZ)
	{
		// HIZ state
	}

	/* Check BUSY flag: if not set, a command is under execution */
	if ((statusRegister & Powerstep01_1_STATUS_BUSY) == 0)
	{
		// BUSY
	}

	/* Check SW_F flag: if not set, the SW input is opened */
	if ((statusRegister & Powerstep01_1_STATUS_SW_F ) == 0)
	{
		// SW OPEN
	}
	else
	{
		// SW CLOSED
	}
	/* Check SW_EN bit */
	if ((statusRegister & Powerstep01_1_STATUS_SW_EVN) == Powerstep01_1_STATUS_SW_EVN)
	{
		// switch turn_on event
	}
	/* Check direction bit */
	if ((statusRegister & Powerstep01_1_STATUS_DIR) == 0)
	{
		// BACKWARD
	}
	else
	{
		// FORWARD
	}
	if ((statusRegister & Powerstep01_1_STATUS_MOT_STATUS) == Powerstep01_1_STATUS_MOT_STATUS_STOPPED )
	{
		// MOTOR STOPPED
	}
	else  if ((statusRegister & Powerstep01_1_STATUS_MOT_STATUS) == Powerstep01_1_STATUS_MOT_STATUS_ACCELERATION )
	{
		// MOTOR ACCELERATION
	}
	else  if ((statusRegister & Powerstep01_1_STATUS_MOT_STATUS) == Powerstep01_1_STATUS_MOT_STATUS_DECELERATION )
	{
		// MOTOR DECELERATION
	}
	else  if ((statusRegister & Powerstep01_1_STATUS_MOT_STATUS) == Powerstep01_1_STATUS_MOT_STATUS_CONST_SPD )
	{
		// MOTOR RUNNING AT CONSTANT SPEED
	}

	/* Check Command Error flag: if set, the command received by SPI can't be performed */
	/* This often occures when a command is sent to the Powerstep01 */
	/* while it is in HIZ state or it the sent command does not exist*/
	if ((statusRegister & Powerstep01_1_STATUS_CMD_ERROR) == Powerstep01_1_STATUS_CMD_ERROR)
	{
		// Command Error
	}

	/* Check Step mode clock flag: if set, the device is working in step clock mode */
	if ((statusRegister & Powerstep01_1_STATUS_STCK_MOD) == Powerstep01_1_STATUS_STCK_MOD)
	{
		//Step clock mode enabled
	}

	/* Check UVLO flag: if not set, there is an undervoltage lock-out */
	if ((statusRegister & Powerstep01_1_STATUS_UVLO) == 0)
	{
		//undervoltage lock-out
	}

	/* Check UVLO ADC flag: if not set, there is an ADC undervoltage lock-out */
	if ((statusRegister & Powerstep01_1_STATUS_UVLO_ADC) == 0)
	{
		//ADC undervoltage lock-out
	}

	/* Check thermal STATUS flags: if  set, the thermal status is not normal */
	if ((statusRegister & Powerstep01_1_STATUS_TH_STATUS) != 0)
	{
		//thermal status: 1: Warning, 2: Bridge shutdown, 3: Device shutdown
	}

	/* Check OCD  flag: if not set, there is an overcurrent detection */
	if ((statusRegister & Powerstep01_1_STATUS_OCD) == 0)
	{
		//overcurrent detection
	}

	/* Check STALL_A flag: if not set, there is a Stall condition on bridge A */
	if ((statusRegister & Powerstep01_1_STATUS_STALL_A) == 0)
	{
		//overcurrent detection
	}

	/* Check STALL_B flag: if not set, there is a Stall condition on bridge B */
	if ((statusRegister & Powerstep01_1_STATUS_STALL_B) == 0)
	{
		//overcurrent detection
	}

}

void MyErrorHandler1(uint16_t error)
{
	/* Backup error number */
	gLastError1 = error;

	/* Infinite loop */
	//while (1)
	{
	}
}


void MyBusyInterruptHandler1(void)
{

	if (BSP_MotorControl1_CheckBusyHw())
	{
		/* Busy pin is low, so at list one Powerstep01 chip is busy */
		/* To be customized (for example Switch on a LED) */
	}
	else
	{
		/* To be customized (for example Switch off a LED) */
	}
}

//等待电机到达 
void Powerstep01_1_WaitReach(uint8_t deviceId)
{
	while (1)
	{
#ifndef  SEWACTOUT  //电机超时报警     
		//如果缝头结束
		if (s_SewNeedleCount >= (SewingNeedleNum  + SewTeoFileContext.SewTeoParam.iSewAfterNdl))
		{
			if (s_SewMotorWaitFlag == 1)
			{
				//缝头结束后+1 SewingStartStep
				if (s_SewingStep < s_SewEndStep ) //自动 小于时候加一
				{
					s_SewingStep++;
				}
			}
            MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.9.15
            s_SewPinRunPro=0;//2023.12.30
            s_SewingMode = NoSewing;   //置成停止标志                 2022.10.14
            s_SewNeedleCount = 0 ; //针数计数器清零 以备下次使用      2022.10.14
            
               //2023.4.18 缝齿电机速度要降低 恢复默认速度
 				//恢复缝齿电机的速度值
			 MotorControl_SetParam(SewPlateMotor, Powerstep01_1_MAX_SPEED, MaxSpd_rmin_to_Par(SewTeoFileContext.SewTeoParam.SewMotSpeed[SewPlateMotor].iMotRunSpeed));     
             //2023.12.27 要有缝头断线，这里取消缝头已经结束
             if(s_SewWorkState==2)
             {
                if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_10) == 0x01) //急停按键松开
                {   
                   s_SewWorkState=1;
                 }  
             
             }  
                
			break;
		}
		if (s_ExtiStopState == 1) //外部中断停止，红色停止按钮按下  s_ExtiStopState
		{
			s_ExtiStopState = 0;  //清除标志位
			s_StepStopState = 1;  // 添加步序终止标志位，0x01是终止当前步序的标志位
            BackLedLevel(s_LedLevelArr[1]);    //灯亮
            MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.9.15
            s_SewPinRunPro=0;//2023.12.30
            //2024.10.29 

			break;
		}
        
        WriteAllPowerSaveInfo(); //2024.9.14
//===
                  
		//如果缝头编码器出现错误
		if (s_SewPlateErrState == 1)
		{
			s_SewWorkState = 3;  //电机编码器故障
			Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
			s_StepTecMode = NoTeching;           //将模式置非工艺状态
			s_ExtiStopState = 0;  //清除急停标志位
			s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
			s_MotorZeroFlag = 0;   //2022.9.14
			s_MotorFaultFlag = 1;  //2022.9.14           
			s_EncoderErrFlag = 1;  //电机编码器报警标志位          
			s_SewPlateErrState = 0;//清除标志位
            BackLedLevel(s_LedLevelArr[1]);    //灯亮
            MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.9.15
            s_SewPinRunPro=0;//2023.12.30

			break;
		}
        else if (s_SewPlateErrState == 2) //2023.6.9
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
         else if (s_SewPlateErrState == 3) //2025.8.9 缝头机探头
        {
             ExtiStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止 2023.6.25
             
 			s_SpecialAlarmType = 5;  //缝头机探头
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
		if (s_SewingMode == NoSewing)
		{
			MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
            s_SewPinRunPro=0;//2023.12.30
			MotorControl_WaitWhileActive(SewingMotor);
			break;
		}
#else
		{
			if (s_SewMotorWaitFlag == 1)
			{
				//缝头结束后+1 SewingStartStep
				if (s_SewingStep < s_SewEndStep ) //自动 小于时候加1
				{
					s_SewingStep++;
				}
			}
			break;

		}
#endif
	}

}



//第二路的函数定义


void Powerstep01_2_Init(void)
{
	u8 loop;
	BSP_MotorControl2_Init(BSP_MOTOR_CONTROL_BOARD_ID_POWERSTEP01, 4);

	BSP_MotorControl2_AttachFlagInterrupt(MyFlagInterruptHandler2);

	/* Attach the function MyBusyInterruptHandler2 (defined below) to the busy interrupt */
	BSP_MotorControl2_AttachBusyInterrupt(MyBusyInterruptHandler2);

	/* Attach the function Error_Handler (defined below) to the error Handler*/
	BSP_MotorControl2_AttachErrorHandler(MyErrorHandler2);

	for (loop = 0 ; loop < 4 ; loop++)
	{
		BSP_MotorControl2_HardStop(loop);  //使能
		BSP_MotorControl2_CmdResetPos(loop); //标记当前为0位
		EncoderRst(loop); //编码器初始化
	}

}

void Powerstep01_2_2_Init(uint8_t nbDevices)
{


	uint8_t  loop;
	numberOfDevices2  =   nbDevices;
	///SPI配置
	Controler_Spi2_GPIO_Init(); ///spi相关IO配置

	Controler_Spi2_Init();

	//       TIM4_Init();
///*    OLD 老板更新逻辑也可以 2022.8.24
#ifdef  OLDEVBOARD    
	GPIO_ResetBits(GPIOD, Powerstep01_2_Reset_PIN);
	Delayms(500);
	GPIO_SetBits(GPIOD, Powerstep01_2_Reset_PIN);
	Delayms(500);
 //*/   
#else    
	GPIO_ResetBits(GPIOC, Powerstep01_1_Reset_PIN);
	Delayms(500);
	GPIO_SetBits(GPIOC, Powerstep01_1_Reset_PIN);
	Delayms(500);    
#endif    


	///未配置时钟初始化

		BSP_MotorControl2_HardStop(3);  //使能
		BSP_MotorControl2_CmdResetPos(3); //标记当前为0位
		EncoderRst(3); //编码器初始化
        
	for (loop = 0; loop < numberOfDevices2; loop++)
	{
		// 将所有的寄存器设置为默认值，电机模式设置为电流驱动
		Powerstep01_2_SetRegisterToPredefinedValues(loop);

		//  Powerstep01_2_CmdSetParam( 0,Powerstep01_2_ALARM_EN,0); ///spi相关IO配置);
		// 将电机设置为高阻态
		Powerstep01_2_CmdHardHiZ(loop);

	}
	Powerstep01_2_CmdSetParam(3, Powerstep01_2_ALARM_EN, 0xA7);
	Powerstep01_2_CmdSetParam(2, Powerstep01_2_ALARM_EN, 0xA7);
	Powerstep01_2_CmdSetParam(1, Powerstep01_2_ALARM_EN, 0xA7);
	Powerstep01_2_CmdSetParam(0, Powerstep01_2_ALARM_EN, 0xA7);

	///清除所有状态寄存器的错误标志
	Powerstep01_2_FetchAndClearAllStatus();

}

/*********************************函数定义*************************************
*函数名称：void Powerstep01_2_2_Init(uint8_t nbDevices)
*输入参数：nbDevices
*输出参数：void
*功能：powerstep电机初始化
*作者：By Liu
*日期：2020-10-17
******************************************************************************/


/******************************************************//**
 * @brief  Attaches a user callback to the error Handler.
 * The call back will be then called each time the library
 * detects an error
 * @param[in] callback Name of the callback to attach
 * to the error Hanlder
 * @retval None
 **********************************************************/
void Powerstep01_2_AttachErrorHandler(void (*callback)(uint16_t))
{
	errorHandlerCallback2 = (void ( *)(uint16_t))callback;
}

/******************************************************//**
 * @brief  Attaches a user callback to the flag Interrupt
 * The call back will be then called each time the status
 * flag pin will be pulled down due to the occurrence of
 * a programmed alarms ( OCD, thermal pre-warning or
 * shutdown, UVLO, wrong command, non-performable command)
 * @param[in] callback Name of the callback to attach
 * to the Flag Interrupt
 * @retval None
 **********************************************************/
void Powerstep01_2_AttachFlagInterrupt(void (*callback)(void))
{
	flagInterruptCallback2 = (void ( *)())callback;
}

/******************************************************//**
 * @brief  Attaches a user callback to the busy Interrupt
 * The call back will be then called each time the busy
 * pin is set or reset
 * @param[in] callback Name of the callback to attach
 * to the Busy Interrupt
 * @retval None
 **********************************************************/
void Powerstep01_2_AttachBusyInterrupt(void (*callback)(void))
{
	busyInterruptCallback2 = (void ( *)())callback;
}

/******************************************************//**
 * @brief Read id
 * @param None
 * @retval Id of the powerSTEP01 Driver Instance
 **********************************************************/
uint16_t Powerstep01_2_ReadId(void)
{
	return(powerstep01DriverInstance2);
}



/******************************************************//**
 * @brief Checks if at least one Powerstep01 is busy by checking
 * busy pin position.
 * The busy pin is shared between all devices.
 * @param None
 * @retval One if at least one Powerstep01 is busy, otherwise zero
 **********************************************************/
uint8_t Powerstep01_2_CheckBusyHw(void)
{
	if (!(BSP_MotorControlBoard2_BUSY_PIN_GetState()))
	{
		return 0x01;
	}
	else
	{
		return 0x00;
	}
}

uint32_t BSP_MotorControlBoard2_BUSY_PIN_GetState()
{
	BusyPinStatus2  =  GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13);

	return BusyPinStatus2;

}

/******************************************************//**
 * @brief Checks if at least one Powerstep01 has an alarm flag set
 * by reading flag pin position.
 * The flag pin is shared between all devices.
 * @param None
 * @retval One if at least one Powerstep01 has an alarm flag set ,
 * otherwise zero
 **********************************************************/
uint8_t Powerstep01_2_CheckStatusHw(void)
{
	if (!(BSP_MotorControlBoard2_FLAG_PIN_GetState()))
	{
		return 0x01;
	}
	else
	{
		return 0x00;
	}
}

uint32_t BSP_MotorControlBoard2_FLAG_PIN_GetState()
{

	FlagPinStatus2   =   GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_12);

	return FlagPinStatus2;
}


/******************************************************//**
 * @brief Issues PowerStep01 Get Param command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] param PowerStep01 register address
 * @retval Register value - 1 to 3 bytes (depends on register)
 *********************************************************/

uint32_t Powerstep01_2_CmdGetParam(uint8_t deviceId, uint32_t param)
{
	uint32_t spiRxData = 0;

	if (numberOfDevices2 > deviceId)
	{
		uint32_t loop;
		uint8_t maxArgumentNbBytes = 0;
		uint8_t spiIndex = numberOfDevices2 - deviceId - 1;

		for (loop = 0; loop < numberOfDevices2; loop++)
		{
			spi2TxBursts[0][loop] = Powerstep01_2_NOP;
			spi2TxBursts[1][loop] = Powerstep01_2_NOP;
			spi2TxBursts[2][loop] = Powerstep01_2_NOP;
			spi2TxBursts[3][loop] = Powerstep01_2_NOP;
			spi2RxBursts[0][loop] = 0;
			spi2RxBursts[1][loop] = 0;
			spi2RxBursts[2][loop] = 0;
			spi2RxBursts[3][loop] = 0;
		}
		switch (param)
		{
			case Powerstep01_2_ABS_POS:
			case Powerstep01_2_MARK:
			case Powerstep01_2_SPEED:
				spi2TxBursts[0][spiIndex] = ((uint8_t)Powerstep01_2_GET_PARAM ) | (param);
				maxArgumentNbBytes = 3;
				break;
			case Powerstep01_2_EL_POS:
			case Powerstep01_2_ACC:
			case Powerstep01_2_DEC:
			case Powerstep01_2_MAX_SPEED:
			case Powerstep01_2_MIN_SPEED:
			case Powerstep01_2_FS_SPD:
			case Powerstep01_2_INT_SPD:
			case Powerstep01_2_CONFIG:
			case Powerstep01_2_GATECFG1:
			case Powerstep01_2_STATUS:
				spi2TxBursts[1][spiIndex] = ((uint8_t)Powerstep01_2_GET_PARAM ) | (param);
				maxArgumentNbBytes = 2;
				break;
			default:
				spi2TxBursts[2][spiIndex] = ((uint8_t)Powerstep01_2_GET_PARAM ) | (param);
				maxArgumentNbBytes = 1;
		}
        __set_PRIMASK(1);//关总中断 2022.10.14
		for (loop = Powerstep01_2_CMD_ARG_MAX_NB_BYTES - 1 - maxArgumentNbBytes;
		        loop < Powerstep01_2_CMD_ARG_MAX_NB_BYTES;
		        loop++)
		{
			Powerstep01_2_WriteBytes(&spi2TxBursts[loop][0],
			                         &spi2RxBursts[loop][0]);

		}
        
		spiRxData = ((uint32_t)spi2RxBursts[1][spiIndex] << 16) |
		            (spi2RxBursts[2][spiIndex] << 8) |
		            (spi2RxBursts[3][spiIndex]);
        __set_PRIMASK(0);//开总中断 2022.10.14
	}
	return (spiRxData);
}

/******************************************************//**
 * @brief Issues PowerStep01 Get Status command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval Status Register content
 *********************************************************/
uint16_t Powerstep01_2_CmdGetStatus(uint8_t deviceId)
{
	uint16_t status = 0;
	if (numberOfDevices2 > deviceId)
	{
		uint32_t loop;
		uint8_t spiIndex = numberOfDevices2 - deviceId - 1;

		for (loop = 0; loop < numberOfDevices2; loop++)
		{
			spi2TxBursts[0][loop] = Powerstep01_2_NOP;
			spi2TxBursts[1][loop] = Powerstep01_2_NOP;
			spi2TxBursts[2][loop] = Powerstep01_2_NOP;
			spi2TxBursts[3][loop] = Powerstep01_2_NOP;
			spi2RxBursts[0][loop] = 0;
			spi2RxBursts[1][loop] = 0;
			spi2RxBursts[2][loop] = 0;
			spi2RxBursts[3][loop] = 0;
		}
		spi2TxBursts[0][spiIndex] = Powerstep01_2_GET_STATUS;
       __set_PRIMASK(1);//关总中断 2022.10.14
		for (loop = 0; loop < Powerstep01_2_CMD_ARG_NB_BYTES_GET_STATUS + Powerstep01_2_RSP_NB_BYTES_GET_STATUS; loop++)
		{
			Powerstep01_2_WriteBytes(&spi2TxBursts[loop][0], &spi2RxBursts[loop][0]);
		}
		status = (spi2RxBursts[1][spiIndex] << 8) | (spi2RxBursts[2][spiIndex]);
      __set_PRIMASK(0);//开总中断 2022.10.14  
	}
	return (status);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go Home command (Shortest path to zero position)
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdGoHome(uint8_t deviceId)
{
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_GO_HOME, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go Mark command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdGoMark(uint8_t deviceId)
{
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_GO_MARK, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go To command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] abs_pos absolute position where requested to move
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdGoTo(uint8_t deviceId, int32_t abs_pos)
{
	Powerstep01_2_SendCommand(deviceId, (uint8_t)Powerstep01_2_GO_TO, abs_pos);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go To Dir command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] direction movement direction
 * @param[in] abs_pos absolute position where requested to move
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdGoToDir(uint8_t deviceId,
                              motorDir_t direction,
                              int32_t abs_pos)
{
	Powerstep01_2_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_2_GO_TO_DIR |
	                          (uint8_t)direction, abs_pos);
}

/******************************************************//**
 * @brief Issues PowerStep01 Go Until command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] action ACTION_RESET or ACTION_COPY
 * @param[in] direction movement direction
 * @param[in] speed
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdGoUntil(uint8_t deviceId,
                              motorAction_t action,
                              motorDir_t direction,
                              uint32_t speed)
{
	uint32_t spd;
	spd = Speed_rmin_to_Par(speed);
	Powerstep01_2_SendCommand(deviceId, (uint8_t)Powerstep01_2_GO_UNTIL | (uint8_t)action | (uint8_t)direction, spd);
}

/******************************************************//**
 * @brief Issues PowerStep01 Hard HiZ command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdHardHiZ(uint8_t deviceId)
{
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_HARD_HIZ, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Hard Stop command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdHardStop(uint8_t deviceId)
{
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_HARD_STOP, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Move command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] direction Movement direction
 * @param[in] n_step number of steps
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdMove(uint8_t deviceId,
                           motorDir_t direction,
                           uint32_t n_step)
{
	Powerstep01_2_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_2_MOVE |
	                          (uint8_t)direction, n_step);
}

/******************************************************//**
 * @brief Issues PowerStep01 NOP command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdNop(uint8_t deviceId)
{
	/* Send NOP operation code to PowerStep01 */
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_NOP, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Release SW command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] action
 * @param[in] direction movement direction
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdReleaseSw(uint8_t deviceId,
                                motorAction_t action,
                                motorDir_t direction)
{
	Powerstep01_2_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_2_RELEASE_SW |
	                          (uint8_t)action |
	                          (uint8_t)direction,
	                          0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Reset Device command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdResetDevice(uint8_t deviceId)
{
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_RESET_DEVICE, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Reset Pos command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdResetPos(uint8_t deviceId)
{
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_RESET_POS, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Run command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] direction Movement direction (FORWARD, BACKWARD)
 * @param[in] speed in steps/s
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdRun(uint8_t deviceId,
                          motorDir_t direction,
                          uint32_t speed)
{
	uint32_t spd;
	spd = Speed_rmin_to_Par(speed);//powerstep 电机写速度函数          /****************************************************************重要************************************************************************/
	Powerstep01_2_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_2_RUN |
	                          (uint8_t)direction, spd);
}

/******************************************************//**
 * @brief Issues the SetParam command to the PowerStep01 of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] param Register adress (Powerstep01_2_ABS_POS, Powerstep01_2_MARK,...)
 * @param[in] value Value to set in the register
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdSetParam(uint8_t deviceId, uint32_t param, uint32_t value)
{

	if (numberOfDevices2 > deviceId)
	{
		uint32_t loop;
		uint8_t maxArgumentNbBytes = 0;
		uint8_t spiIndex = numberOfDevices2 - deviceId - 1;

		for (loop = 0; loop < numberOfDevices2; loop++)
		{
			spi2TxBursts[0][loop] = Powerstep01_2_NOP;
			spi2TxBursts[1][loop] = Powerstep01_2_NOP;
			spi2TxBursts[2][loop] = Powerstep01_2_NOP;
			spi2TxBursts[3][loop] = Powerstep01_2_NOP;
		}

		switch (param)
		{
			case Powerstep01_2_ABS_POS:
				;
			case Powerstep01_2_MARK:
				spi2TxBursts[0][spiIndex] = ((uint8_t)Powerstep01_2_SET_PARAM ) | (param);
				spi2TxBursts[1][spiIndex] = (uint8_t)(value >> 16);
				spi2TxBursts[2][spiIndex] = (uint8_t)(value >> 8);
				maxArgumentNbBytes = 3;
				break;
			case Powerstep01_2_EL_POS:
			case Powerstep01_2_ACC:
			case Powerstep01_2_DEC:
			case Powerstep01_2_MAX_SPEED:
			case Powerstep01_2_MIN_SPEED:
			case Powerstep01_2_FS_SPD:
			case Powerstep01_2_INT_SPD:
			case Powerstep01_2_CONFIG:
			case Powerstep01_2_GATECFG1:
				spi2TxBursts[1][spiIndex] = ((uint8_t)Powerstep01_2_SET_PARAM ) | (param);
				spi2TxBursts[2][spiIndex] = (uint8_t)(value >> 8);
				maxArgumentNbBytes = 2;
				break;
			default:
				spi2TxBursts[2][spiIndex] = ((uint8_t)Powerstep01_2_SET_PARAM ) | (param);
				maxArgumentNbBytes = 1;
		}
		spi2TxBursts[3][spiIndex] = (uint8_t)(value);

		/* SPI transfer */
         __set_PRIMASK(1);//关总中断 2022.10.14
		for (loop = Powerstep01_2_CMD_ARG_MAX_NB_BYTES - 1 - maxArgumentNbBytes;
		        loop < Powerstep01_2_CMD_ARG_MAX_NB_BYTES;
		        loop++)
		{
			Powerstep01_2_WriteBytes(&spi2TxBursts[loop][0], &spi2RxBursts[loop][0]);

		}
        __set_PRIMASK(0);//开总中断 2022.10.14
	}
}

/******************************************************//**
 * @brief Issues PowerStep01 Soft HiZ command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdSoftHiZ(uint8_t deviceId)
{
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_SOFT_HIZ, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Soft Stop command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdSoftStop(uint8_t deviceId)
{
	Powerstep01_2_SendCommand(deviceId, Powerstep01_2_SOFT_STOP, 0);
}

/******************************************************//**
 * @brief Issues PowerStep01 Step Clock command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] direction Movement direction (FORWARD, BACKWARD)
 * @retval None
 *********************************************************/
void Powerstep01_2_CmdStepClock(uint8_t deviceId,
                                motorDir_t direction)
{
	Powerstep01_2_SendCommand(deviceId,
	                          (uint8_t)Powerstep01_2_STEP_CLOCK | (uint8_t)direction,
	                          0);
}

/******************************************************//**
 * @brief Fetch and clear status flags of all devices
 * by issuing a GET_STATUS command simultaneously
 * to all devices.
 * Then, the fetched status of each device can be retrieved
 * by using the Powerstep01_2_GetFetchedStatus function
 * provided there is no other calls to functions which
 * use the SPI in between.
 * @param None
 * @retval None
 *********************************************************/
void Powerstep01_2_FetchAndClearAllStatus(void)
{
	uint8_t loop;

	for (loop = 0; loop < numberOfDevices2; loop++)
	{
		spi2TxBursts[0][loop] = Powerstep01_2_GET_STATUS;
		spi2TxBursts[1][loop] = Powerstep01_2_NOP;
		spi2TxBursts[2][loop] = Powerstep01_2_NOP;
		spi2TxBursts[3][loop] = Powerstep01_2_NOP;
		spi2RxBursts[0][loop] = 0;
		spi2RxBursts[1][loop] = 0;
		spi2RxBursts[2][loop] = 0;
		spi2RxBursts[3][loop] = 0;
	}
     __set_PRIMASK(1);//关总中断 2022.10.14
	for (loop = 0;
	        loop < Powerstep01_2_CMD_ARG_NB_BYTES_GET_STATUS +
	        Powerstep01_2_RSP_NB_BYTES_GET_STATUS;
	        loop++)
	{
		Powerstep01_2_WriteBytes(&spi2TxBursts[loop][0], &spi2RxBursts[loop][0]);
	}
    __set_PRIMASK(0);//开总中断 2022.10.14
}

/******************************************************//**
 * @brief Get the value of the STATUS register which was
 * fetched by using Powerstep01_2_FetchAndClearAllStatus.
 * The fetched values are available  as long as there
 * no other calls to functions which use the SPI.
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval Last fetched value of the STATUS register
 *********************************************************/
uint16_t Powerstep01_2_GetFetchedStatus(uint8_t deviceId)
{
	uint16_t status = 0;
	if (numberOfDevices2 > deviceId)
	{
		uint8_t spiIndex = numberOfDevices2 - deviceId - 1;
		status = (spi2RxBursts[1][spiIndex] << 8) | (spi2RxBursts[2][spiIndex]);
	}
	return (status);
}

/******************************************************//**
 * @brief Return motor handle (pointer to the powerSTEP01 motor driver structure)
 * @param None
 * @retval Pointer to the motorDrv_t1 structure
 **********************************************************/
motorDrv_t1 *Powerstep01_2_GetMotorHandle(void)
{
	return (&powerstep01Drv2);
}

/******************************************************//**
 * @brief Returns the FW version of the library
 * @param None
 * @retval Powerstep01_2_FW_VERSION
 **********************************************************/
uint8_t Powerstep01_2_GetFwVersion(void)
{
	return (Powerstep01_2_FW_VERSION);
}

/******************************************************//**
 * @brief  Returns the mark position  of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval Mark register value converted in a 32b signed integer
 **********************************************************/
int32_t Powerstep01_2_GetMark(uint8_t deviceId)
{
	return Powerstep01_2_ConvertPosition(Powerstep01_2_CmdGetParam(deviceId, Powerstep01_2_MARK));
}

/******************************************************//**
 * @brief Return the number of devices in the daisy chain
 * @param None
 * @retval number of devices from 1 to MAX_NUMBER2_OF_DEVICES
 *********************************************************/
uint8_t Powerstep01_2_GetNbDevices(void)
{
	return (numberOfDevices2);
}

/******************************************************//**
 * @brief  Returns the ABS_POSITION of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval ABS_POSITION register value converted in a 32b signed integer
 **********************************************************/
int32_t Powerstep01_2_GetPosition(uint8_t deviceId)
{
	return Powerstep01_2_ConvertPosition(Powerstep01_2_CmdGetParam(deviceId, Powerstep01_2_ABS_POS));
}

/******************************************************//**
 * @brief Checks if the specified device is busy
 * by reading the Busy flag bit ot its status Register
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval true if device is busy, false zero
 *********************************************************/
bool Powerstep01_2_IsDeviceBusy(uint8_t deviceId)
{
	if (!(Powerstep01_2_CmdGetStatus(deviceId) & Powerstep01_2_STATUS_BUSY))
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

/******************************************************//**
 * @brief Put commands in queue before synchronous sending
 * done by calling Powerstep01_2_SendQueuedCommands.
 * Any call to functions that use the SPI between the calls of
 * Powerstep01_2_QueueCommands and Powerstep01_2_SendQueuedCommands
 * will corrupt the queue.
 * A command for each device of the daisy chain must be
 * specified before calling Powerstep01_2_SendQueuedCommands.
 * @param[in] deviceId deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] param Command to queue (all Powerstep01 commmands
 * except Powerstep01_2_SET_PARAM, Powerstep01_2_GET_PARAM,
 * Powerstep01_2_GET_STATUS)
 * @param[in] value argument of the command to queue
 * @retval None
 *********************************************************/
void Powerstep01_2_QueueCommands(uint8_t deviceId, uint8_t param, int32_t value)
{
	if (numberOfDevices2 > deviceId)
	{
		uint8_t spiIndex = numberOfDevices2 - deviceId - 1;

		switch (param & DAISY_CHAIN_COMMAND_MASK)
		{
			case Powerstep01_2_RUN:
				;
			case Powerstep01_2_MOVE:
				;
			case Powerstep01_2_GO_TO:
				;
			case Powerstep01_2_GO_TO_DIR:
				;
			case Powerstep01_2_GO_UNTIL:
				;
			case Powerstep01_2_GO_UNTIL_ACT_CPY:
				spi2TxBursts[0][spiIndex] = param;
				spi2TxBursts[1][spiIndex] = (uint8_t)(value >> 16);
				spi2TxBursts[2][spiIndex] = (uint8_t)(value >> 8);
				spi2TxBursts[3][spiIndex] = (uint8_t)(value);
				break;
			default:
				spi2TxBursts[0][spiIndex] = Powerstep01_2_NOP;
				spi2TxBursts[1][spiIndex] = Powerstep01_2_NOP;
				spi2TxBursts[2][spiIndex] = Powerstep01_2_NOP;
				spi2TxBursts[3][spiIndex] = param;
		}
	}
}

/******************************************************//**
 * @brief  Set the stepping mode
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] stepMode from full step to 1/128 microstep as specified in enum motorStepMode_t
 * @retval None
 **********************************************************/
void Powerstep01_2_SelectStepMode(uint8_t deviceId, motorStepMode_t stepMode)
{
	uint8_t stepModeRegister;
	Powerstep01_2_StepSel_t powerstep01StepMode;

	switch (stepMode)
	{
		case STEP_MODE_FULL:
			powerstep01StepMode = Powerstep01_2_STEP_SEL_1;
			break;
		case STEP_MODE_HALF:
			powerstep01StepMode = Powerstep01_2_STEP_SEL_1_2;
			break;
		case STEP_MODE_1_4:
			powerstep01StepMode = Powerstep01_2_STEP_SEL_1_4;
			break;
		case STEP_MODE_1_8:
			powerstep01StepMode = Powerstep01_2_STEP_SEL_1_8;
			break;
		case STEP_MODE_1_16:
			powerstep01StepMode = Powerstep01_2_STEP_SEL_1_16;
			break;
		case STEP_MODE_1_32:
			powerstep01StepMode = Powerstep01_2_STEP_SEL_1_32;
			break;
		case STEP_MODE_1_64:
			powerstep01StepMode = Powerstep01_2_STEP_SEL_1_64;
			break;
		case STEP_MODE_1_128:
		default:
			powerstep01StepMode = Powerstep01_2_STEP_SEL_1_128;
			break;
	}

	/* Set the powerstep01 in HiZ state */
	Powerstep01_2_CmdHardHiZ(deviceId);

	/* Read Step mode register and clear STEP_SEL field */
	stepModeRegister = (uint8_t)(0xF8 & Powerstep01_2_CmdGetParam(deviceId, Powerstep01_2_STEP_MODE)) ;

	/* Apply new step mode */
	Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STEP_MODE, stepModeRegister | (uint8_t)powerstep01StepMode);

	/* Reset abs pos register */
	Powerstep01_2_CmdResetPos(deviceId);
}

/******************************************************//**
 * @brief Sends commands stored previously in the queue by
 * Powerstep01_2_QueueCommands
 * @param None
 * @retval None
 *********************************************************/
void Powerstep01_2_SendQueuedCommands(void)
{
	uint8_t loop;
     __set_PRIMASK(1);//关总中断 2022.10.14
	for (loop = 0;
	        loop < Powerstep01_2_CMD_ARG_MAX_NB_BYTES;
	        loop++)
	{
		Powerstep01_2_WriteBytes(&spi2TxBursts[loop][0], &spi2RxBursts[loop][0]);
	}
    __set_PRIMASK(0);//开总中断 2022.10.14
}

/******************************************************//**
 * @brief  Sets current position to be the Home position (ABS pos set to 0)
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void Powerstep01_2_SetHome(uint8_t deviceId)
{
	Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ABS_POS, 0);
}

/******************************************************//**
 * @brief  Sets current position to be the Mark position
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void Powerstep01_2_SetMark(uint8_t deviceId)
{
	uint32_t mark = Powerstep01_2_CmdGetParam(deviceId, Powerstep01_2_ABS_POS);
	Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MARK, mark);
}

/******************************************************//**
 * @brief  Locks until the device becomes not busy
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 **********************************************************/

void Powerstep01_2_WaitWhileActive(uint8_t deviceId)
{
	int32_t value1 = 0 ;
	int32_t value2 = 0 ;
 	int32_t value1T = 0 ;
	int32_t value2T = 0 ;   
    unsigned int iCoutStep=0;
    unsigned int iCoutSExit=0;
	/* Wait while motor is running */
	/*1.电机运行到位
	2.外部按钮紧急停止
	3.暂停当前任务*/
	while (1)
	{

		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  // 2022.01.18临时添加  2022.02.21
		if (Powerstep01_2_IsDeviceBusy(deviceId) == 0) //电机运行到位停止
		{
			
            value1 = Powerstep01_2_GetPosition(deviceId);
            CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // 2022.01.18临时添加
            
            StepMotoRunInfo[deviceId+4].iMotorRunPos=value1; //2024.9.13          
            if((deviceId==0)||(deviceId==1)||(deviceId==3))
            {
                StepMotoRunInfo[deviceId+4].iMotorBMQ=Get_Encoder(deviceId+4);
            
             } 
            WriteAllPowerSaveInfo(); //2024.9.14            
            iCoutSExit++;
            if(iCoutSExit>8)
            {  
            
              break;
            }
		}
		else
		{
            value1 = Powerstep01_2_GetPosition(deviceId);
			//PRINTF("电机位置1:%d\n",value1);//2022.02.22
            if(iCoutStep%8==1)
            {
              value1T=value1;
             }  

		}
        
        CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // 2022.01.18临时添加
        StepMotoRunInfo[deviceId+4].iMotorRunPos=value1; //2024.9.13
        
        if((deviceId==0)||(deviceId==1)||(deviceId==3))
        {
            StepMotoRunInfo[deviceId+4].iMotorBMQ=Get_Encoder(deviceId+4);
        
         }       
         WriteAllPowerSaveInfo(); //2024.9.14       


        IWDG_ReloadCounter();	//喂狗   2023.4.18
		if (s_ExtiStopState == 1) //外部中断停止
		{
			s_ExtiStopState = 0;//清除标志位
			s_StepStopState = 1;  // 添加步序终止标志位

			Powerstep01_2_CmdSoftStop(deviceId);
			WorkInfo.cEmageStop = 1; 
			break;
		}

        if(s_PlateLRM==1) //2022.8.31
        {
            if(s_SpecialAlarmType==2) //摆臂保护
            {
                s_SewWorkState = 3;
                s_MotorFaultFlag = 0;  //电机故障 
                s_MotorOutFlag = 0;  //电机失步
                s_ExtiStopState = 0;//清除标志位
                s_StepStopState = 1;  // 添加步序终止标志位			
                BackLedLevel(s_LedLevelArr[1]);    //灯亮
                Powerstep01_2_CmdHardStop(deviceId);                 
            
              }  
        
          }  
	//	Delayms(50); // 2022.01.18临时添加

        DelayMS(2); //20223.5.25   Delayms  时间太短
        iCoutStep++;
		CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);  
		if (Powerstep01_2_IsDeviceBusy(deviceId) == 0) //电机运行到位停止
		{

            value2 = Powerstep01_2_GetPosition(deviceId);
			CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);             
            StepMotoRunInfo[deviceId+4].iMotorRunPos=value2; //2024.9.13          
            if((deviceId==0)||(deviceId==1)||(deviceId==3))
            {
                StepMotoRunInfo[deviceId+4].iMotorBMQ=Get_Encoder(deviceId+4);
            
             }             
            iCoutSExit++;
            WriteAllPowerSaveInfo(); //2024.9.14            
            if(iCoutSExit>8)
            {  
            
              break;
            }
		}
		else
		{
			value2 = Powerstep01_2_GetPosition(deviceId);
            if(iCoutStep%8==7)
            {
              value1T=value1;
             }  
		}
        CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE); // 2022.01.18临时添加
        
        StepMotoRunInfo[deviceId+4].iMotorRunPos=value2; //2024.9.13
        
        if((deviceId==0)||(deviceId==1)||(deviceId==3))
        {
            StepMotoRunInfo[deviceId+4].iMotorBMQ=Get_Encoder(deviceId+4);
        
         }  
         WriteAllPowerSaveInfo(); //2024.9.14


		if ((value1T == value2T)&&(iCoutStep%8==7))
		{
#ifndef NOSTEPMOTOTIMEOUT
			//没走报错			
			s_SewWorkState = 3;
			s_MotorFaultFlag = 1;  //电机故障 
			s_MotorOutFlag = 1;  //电机失步
			s_ExtiStopState = 0;//清除标志位
			s_StepStopState = 1;  // 添加步序终止标志位	
            BackLedLevel(s_LedLevelArr[1]);    //灯亮
			
			Powerstep01_2_CmdHardStop(deviceId);
			break;
#else
			break;
#endif
		}

		Delayms(5);// 2022.01.18临时添加  2024.9.18 50

	}


}

/******************************************************//**
 * @brief  Locks until all devices become not busy
 * @param None
 * @retval None
 **********************************************************/
void Powerstep01_2_WaitForAllDevicesNotBusy(void)
{
	bool busy = TRUE;
	uint8_t loop;

	/* Wait while at least one is active */
	while (busy)
	{
		busy = FALSE;
		for (loop = 0; loop < numberOfDevices2; loop++)
		{
			busy  |= Powerstep01_2_IsDeviceBusy(loop);
		}
	}
}

/******************************************************//**
 * @brief  Handlers of the busy interrupt which calls the user callback (if defined)
 * @param None
 * @retval None
 **********************************************************/
void Powerstep01_2_BusyInterruptHandler(void)
{
	if (busyInterruptCallback2 != 0)
	{
		/* Set isr flag */
		isrFlag2 = TRUE;

		busyInterruptCallback2();

		/* Reset isr flag */
		isrFlag2 = FALSE;
	}
}

/******************************************************//**
 * @brief  Start the step clock by using the given frequency
 * @param[in] newFreq in Hz of the step clock
 * @retval None
 * @note The frequency is directly the current speed of the device
 **********************************************************/


/******************************************************//**
 * @brief  Stops the PWM uses for the step clock
 * @param  None
 * @retval None
 **********************************************************/
void Powerstep01_2_StartStepClock(uint16_t speed)
{

	RCC_ClocksTypeDef  RCC_Clocks;

	RCC_GetClocksFreq(&RCC_Clocks);
	uint16_t newFreq = speed * 200 * (0x0001 << Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_0) / 60;
	uint32_t sysFreq = RCC_Clocks.SYSCLK_Frequency;
	uint32_t period  = (sysFreq / (TIMER_PRESCALER * newFreq) - 1);
	TIM_SetAutoreload(TIM4, period);
	TIM_SetCompare1(TIM4, period >> 1);
	TIM_SetCompare3(TIM4, period >> 1);
	TIM_SetCompare4(TIM4, period >> 1);
	/*占空比50%  */

	HAL_TIM_PWM_Start_IT2(TIM4, TIM_Channel_1);
	HAL_TIM_PWM_Start_IT2(TIM4, TIM_Channel_3);
	HAL_TIM_PWM_Start_IT2(TIM4, TIM_Channel_4);
}

void  Powerstep01_2_StopStepClock(void)
{

	HAL_TIM_PWM_Stop_IT2(TIM4, TIM_Channel_1);
	HAL_TIM_PWM_Stop_IT2(TIM4, TIM_Channel_3);
	HAL_TIM_PWM_Stop_IT2(TIM4, TIM_Channel_4);

}

void HAL_TIM_PWM_Stop_IT2(TIM_TypeDef *TIMx, uint32_t TIM_Channelx)
{
	TIM_TypeDef *TIM;
	TIM = TIMx;

	switch (TIM_Channelx)
	{
		case TIM_Channel_1:
		{
			/* Enable the TIM Capture/Compare 1 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC1, DISABLE);
		}
		break;

		case TIM_Channel_2:
		{
			/* Enable the TIM Capture/Compare 2 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC2, DISABLE);
		}
		break;

		case TIM_Channel_3:
		{
			/* Enable the TIM Capture/Compare 3 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC3, DISABLE);
		}
		break;

		case TIM_Channel_4:
		{
			/* Enable the TIM Capture/Compare 4 interrupt */
			//  TIM_ITConfig(TIM, TIM_IT_CC4, DISABLE);
		}
		break;

		default:
			break;
	}

	TIM_CCxCmd(TIM, TIM_Channelx, TIM_CCx_Disable);


	TIM_CtrlPWMOutputs(TIM, ENABLE);
	TIM_Cmd(TIM, ENABLE);




}



void HAL_TIM_PWM_Start_IT2(TIM_TypeDef *TIMx, uint32_t TIM_Channelx)
{
	TIM_TypeDef *TIM;
	TIM = TIMx;

	switch (TIM_Channelx)
	{
		case TIM_Channel_1:
		{
			/* Enable the TIM Capture/Compare 1 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC1, ENABLE);
		}
		break;

		case TIM_Channel_2:
		{
			/* Enable the TIM Capture/Compare 2 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC2, ENABLE);
		}
		break;

		case TIM_Channel_3:
		{
			/* Enable the TIM Capture/Compare 3 interrupt */
			TIM_ITConfig(TIM, TIM_IT_CC3, ENABLE);
		}
		break;

		case TIM_Channel_4:
		{
			/* Enable the TIM Capture/Compare 4 interrupt */
			//  TIM_ITConfig(TIM, TIM_IT_CC4, ENABLE);
		}
		break;

		default:
			break;
	}

	TIM_CCxCmd(TIM, TIM_Channelx, TIM_CCx_Enable);


	//	TIM_CtrlPWMOutputs(TIM, ENABLE);
	TIM_Cmd(TIM, ENABLE);

}



/******************************************************//**
 * @brief  Converts the ABS_POSITION register value to a 32b signed integer
 * @param[in] abs_position_reg value of the ABS_POSITION register
 * @retval operation_result 32b signed integer corresponding to the absolute position
 **********************************************************/
int32_t Powerstep01_2_ConvertPosition(uint32_t abs_position_reg)
{
	int32_t operation_result;

	if (abs_position_reg & Powerstep01_2_ABS_POS_SIGN_BIT_MASK)
	{
		/* Negative register value */
		abs_position_reg = ~abs_position_reg;
		abs_position_reg += 1;

		operation_result = (int32_t) (abs_position_reg & Powerstep01_2_ABS_POS_VALUE_MASK);
		operation_result = -operation_result;
	}
	else
	{
		operation_result = (int32_t) abs_position_reg;
	}
	return operation_result;
}

/******************************************************//**
 * @brief  Releases the Powerstep01 reset (pin set to High) of all devices
 * @param  None
 * @retval None
 **********************************************************/
void Powerstep01_2_ReleaseReset(void)
{

}

/******************************************************//**
 * @brief  Resets the Powerstep01 (reset pin set to low) of all devices
 * @param  None
 * @retval None
 **********************************************************/
void Powerstep01_2_Reset(void)
{

}

/******************************************************//**
 * @brief Error handler which calls the user callback (if defined)
 * @param[in] error Number of the error
 * @retval None
 **********************************************************/
void Powerstep01_2_ErrorHandler(uint16_t error)
{
	if (errorHandlerCallback2 != 0)
	{
		errorHandlerCallback2(error);
	}
	else
	{
		while (1)
		{
			/* Infinite loop */
		}
	}
}

/******************************************************//**
 * @brief  Handlers of the flag interrupt which calls the user callback (if defined)
 * @param None
 * @retval None
 **********************************************************/
void Powerstep01_2_FlagInterruptHandler(void)
{
	if (flagInterruptCallback2 != 0)
	{
		/* Set isr flag */
		isrFlag2 = TRUE;

		flagInterruptCallback2();

		/* Reset isr flag */
		isrFlag2 = FALSE;
	}
}

/******************************************************//**
 * @brief  Sends a command to a given device Id via the SPI
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] param Command to send (all Powerstep01 commmands
 * except Powerstep01_2_SET_PARAM, Powerstep01_2_GET_PARAM,
 * Powerstep01_2_GET_STATUS)
 * @param[in] value arguments to send on 32 bits
 * @retval None
 **********************************************************/
void Powerstep01_2_SendCommand(uint8_t deviceId, uint8_t param, uint32_t value)
{
	if (numberOfDevices2 > deviceId)
	{
		uint32_t loop;
		uint8_t maxArgumentNbBytes = 0;
		uint8_t spiIndex = numberOfDevices2 - deviceId - 1;

		for (loop = 0; loop < numberOfDevices2; loop++)
		{
			spi2TxBursts[0][loop] = Powerstep01_2_NOP;
			spi2TxBursts[1][loop] = Powerstep01_2_NOP;
			spi2TxBursts[2][loop] = Powerstep01_2_NOP;
			spi2TxBursts[3][loop] = Powerstep01_2_NOP;
			//     spi2TxBursts[4][loop] = Powerstep01_2_NOP;
			//     spi2TxBursts[5][loop] = Powerstep01_2_NOP;
			//     spi2TxBursts[6][loop] = Powerstep01_2_NOP;
		}
		switch (param & DAISY_CHAIN_COMMAND_MASK)
		{
			case Powerstep01_2_GO_TO:
			case Powerstep01_2_GO_TO_DIR:
				value = value & Powerstep01_2_ABS_POS_VALUE_MASK;
			case Powerstep01_2_RUN:
			case Powerstep01_2_MOVE:
			case Powerstep01_2_GO_UNTIL:
			case Powerstep01_2_GO_UNTIL_ACT_CPY:
				spi2TxBursts[0][spiIndex] = param;
				spi2TxBursts[1][spiIndex] = (uint8_t)(value >> 16);
				spi2TxBursts[2][spiIndex] = (uint8_t)(value >> 8);
				spi2TxBursts[3][spiIndex] = (uint8_t)(value);
				maxArgumentNbBytes = 3;
				break;
			default:
				spi2TxBursts[0][spiIndex] = Powerstep01_2_NOP;
				spi2TxBursts[1][spiIndex] = Powerstep01_2_NOP;
				spi2TxBursts[2][spiIndex] = Powerstep01_2_NOP;
				spi2TxBursts[3][spiIndex] = param;
		}
         __set_PRIMASK(1);//关总中断 2022.10.14
		for (loop = Powerstep01_2_CMD_ARG_MAX_NB_BYTES - 1 - maxArgumentNbBytes;
		        loop < Powerstep01_2_CMD_ARG_MAX_NB_BYTES;
		        loop++)
		{
			Powerstep01_2_WriteBytes(&spi2TxBursts[loop][0], &spi2RxBursts[loop][0]);
		}
        __set_PRIMASK(0);//开总中断 2022.10.14
	}
}
/******************************************************//**
 * @brief  Sets the registers of the Powerstep01 to their predefined values
 * from Powerstep01_2_target_config.h
 * @param[in] deviceId (from 0 to 2)
 * @retval None
 **********************************************************/
void Powerstep01_2_SetRegisterToPredefinedValues(uint8_t deviceId)
{
	Powerstep01_2_CmVm_t cmVm;

	Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ABS_POS, 0);    //设置位置寄存器为零
	Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_EL_POS, 0);     //电气位置
	Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MARK, 0);       //标定位置寄存器

	switch (deviceId)
	{
		case 0:
			cmVm = Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_0;
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ACC,       AccDec_Steps_to_Par(Powerstep01_2_CONF_PARAM_ACC_DEVICE_0));   //加速寄存器      +
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_DEC,       AccDec_Steps_to_Par(Powerstep01_2_CONF_PARAM_DEC_DEVICE_0));   //减速度寄存器
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MAX_SPEED, MaxSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_MAX_SPEED_DEVICE_0));  //最大速度
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MIN_SPEED, Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_0|
			//                                                            MinSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_MIN_SPEED_DEVICE_0));

			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ACC,       AccDec_rmin2_to_Par(Powerstep01_2_rmin2_Par_ACC_DEVICE_0));   //加速寄存器      +
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_DEC,        AccDec_rmin2_to_Par(Powerstep01_2_rmin2_Par_DEC_DEVICE_0));   //减速度寄存器
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MAX_SPEED,  MaxSpd_rmin_to_Par(Powerstep01_2_rmin_Par_MAX_SPEED_DEVICE_0));  //最大速度
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MIN_SPEED, Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_0 |
			                          MinSpd_rmin_to_Par(Powerstep01_2_rmin_Par_MIN_SPEED_DEVICE_0));    //最小速度



			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FS_SPD,    Powerstep01_2_CONF_PARAM_BOOST_MODE_DEVICE_0 |
			                          FSSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_FS_SPD_DEVICE_0));                                         //全步 模式速度（电机达到这个速度自动变成FULL-STEP模式）
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_INT_SPD,   IntSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_INT_SPD_DEVICE_0)); //voltage mode only but not redefined for current mode仅电压模式
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_K_THERM,   KTherm_to_Par(Powerstep01_2_CONF_PARAM_K_THERM_DEVICE_0));       //voltage mode only but not redefined for current mode仅电压模式
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_OCD_TH,    (uint8_t)Powerstep01_2_CONF_PARAM_OCD_TH_DEVICE_0);             //电流阈值281.25mv   +
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STALL_TH,  StallTh_to_Par(Powerstep01_2_CONF_PARAM_STALL_TH_DEVICE_0));      //voltage mode only but not redefined for current mode仅电压模式
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STEP_MODE, (uint8_t)Powerstep01_2_CONF_PARAM_SYNC_MODE_DEVICE_0 |     //2020.2.24  电流模式
			                          (uint8_t)Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_0 |    //并且将1/16微步模式
			                          (uint8_t)Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_0);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ALARM_EN,  Powerstep01_2_CONF_PARAM_ALARM_EN_DEVICE_0);       //报警寄存器设定报警条件
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_GATECFG1,  (uint16_t)Powerstep01_2_CONF_PARAM_IGATE_DEVICE_0 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TCC_DEVICE_0   |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TBOOST_DEVICE_0 |  //mocs管的相关参数
			                          (uint16_t)Powerstep01_2_CONF_PARAM_WD_EN_DEVICE_0);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_GATECFG2,  (uint16_t)Powerstep01_2_CONF_PARAM_TBLANK_DEVICE_0 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TDT_DEVICE_0);

			// Voltage mode
			if (cmVm == Powerstep01_2_CM_VM_VOLTAGE)
			{
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_HOLD,  Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_HOLD_DEVICE_0));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_RUN,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_RUN_DEVICE_0));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_ACC,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_ACC_DEVICE_0));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_DEC,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_DEC_DEVICE_0));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ST_SLP,     BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_ST_SLP_DEVICE_0));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FN_SLP_ACC, BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_FN_SLP_ACC_DEVICE_0));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FN_SLP_DEC, BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_FN_SLP_DEC_DEVICE_0));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_CONFIG,     (uint16_t)Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_0 |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_0       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VS_COMP_DEVICE_0       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_0         |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_0       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_0        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PWM_DIV_DEVICE_0       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PWM_MUL_DEVICE_0);
			}
			else
			{
				// Current mode
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_HOLD, Tval_Real_Current_to_Par(      Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_0       ));          //hold状态下的电流
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_RUN,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_0));           //Run状态下的电流
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_ACC,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_0));           //ACC状态下的电流
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_DEC,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_0));           //DEC状态下的电流
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_T_FAST,    (uint8_t)Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_0 |          //最大衰减时间
				                          (uint8_t)Powerstep01_2_CONF_PARAM_FAST_STEP_DEVICE_0);             //和最大衰减步长
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TON_MIN,   Tmin_Time_to_Par(Powerstep01_2_CONF_PARAM_TON_MIN_DEVICE_0));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TOFF_MIN,  Tmin_Time_to_Par(Powerstep01_2_CONF_PARAM_TOFF_MIN_DEVICE_0));

				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_CONFIG,    (uint16_t)Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_0 |        //16Mhz内部时钟，2MhzOSCOUT
				                          (uint16_t)Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_0       |           //不使用外部开关
				                          (uint16_t)Powerstep01_2_CONF_PARAM_TQ_REG_DEVICE_0        |           //不使用电压补偿
				                          (uint16_t)Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_0         |            //过流时不会强行断桥
				                          (uint16_t)Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_0       |             //UVLO保护的标准
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_0        |             //VCC调节的电压
				                          (uint16_t)Powerstep01_2_CONF_PARAM_TSW_DEVICE_0           |             //设置转换周期
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PRED_EN_DEVICE_0);                   //启用电流控制方法
			}
			break;
		case 1:
			cmVm = Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_1;
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ACC,       AccDec_Steps_to_Par(Powerstep01_2_CONF_PARAM_ACC_DEVICE_1));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_DEC,       AccDec_Steps_to_Par(Powerstep01_2_CONF_PARAM_DEC_DEVICE_1));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MAX_SPEED, MaxSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_MAX_SPEED_DEVICE_1));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MIN_SPEED, Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_1|
			//                                                            MinSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_MIN_SPEED_DEVICE_1));
			//

			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ACC,       AccDec_rmin2_to_Par(Powerstep01_2_rmin2_Par_ACC_DEVICE_1));   //加速寄存器      +
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_DEC,        AccDec_rmin2_to_Par(Powerstep01_2_rmin2_Par_DEC_DEVICE_1));   //减速度寄存器
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MAX_SPEED,  MaxSpd_rmin_to_Par(Powerstep01_2_rmin_Par_MAX_SPEED_DEVICE_1));  //最大速度
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MIN_SPEED, Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_1 |
			                          MinSpd_rmin_to_Par(Powerstep01_2_rmin_Par_MIN_SPEED_DEVICE_1));    //最小速度

			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FS_SPD,    Powerstep01_2_CONF_PARAM_BOOST_MODE_DEVICE_1 |
			                          FSSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_FS_SPD_DEVICE_1));
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_INT_SPD,   IntSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_INT_SPD_DEVICE_1)); //voltage mode only but not redefined for current mode
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_K_THERM,   KTherm_to_Par(Powerstep01_2_CONF_PARAM_K_THERM_DEVICE_1));       //voltage mode only but not redefined for current mode
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_OCD_TH,    (uint8_t)Powerstep01_2_CONF_PARAM_OCD_TH_DEVICE_1);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STALL_TH,  StallTh_to_Par(Powerstep01_2_CONF_PARAM_STALL_TH_DEVICE_1));      //voltage mode only but not redefined for current mode
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STEP_MODE, (uint8_t)Powerstep01_2_CONF_PARAM_SYNC_MODE_DEVICE_1 |
			                          (uint8_t)Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_1 |
			                          (uint8_t)Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_1);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ALARM_EN,  Powerstep01_2_CONF_PARAM_ALARM_EN_DEVICE_1);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_GATECFG1,  (uint16_t)Powerstep01_2_CONF_PARAM_IGATE_DEVICE_1 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TCC_DEVICE_1   |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TBOOST_DEVICE_1 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_WD_EN_DEVICE_1);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_GATECFG2,  (uint16_t)Powerstep01_2_CONF_PARAM_TBLANK_DEVICE_1 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TDT_DEVICE_1);

			// Voltage mode
			if (cmVm == Powerstep01_2_CM_VM_VOLTAGE)
			{
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_HOLD,  Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_HOLD_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_RUN,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_RUN_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_ACC,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_ACC_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_DEC,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_DEC_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ST_SLP,     BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_ST_SLP_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FN_SLP_ACC, BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_FN_SLP_ACC_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FN_SLP_DEC, BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_FN_SLP_DEC_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_CONFIG,     (uint16_t)Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_1 |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_1       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VS_COMP_DEVICE_1       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_1         |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_1       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_1        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PWM_DIV_DEVICE_1       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PWM_MUL_DEVICE_1);
			}
			else
			{
				// Current mode
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_HOLD, Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_RUN,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_ACC,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_DEC,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_T_FAST,    (uint8_t)Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_1 |
				                          (uint8_t)Powerstep01_2_CONF_PARAM_FAST_STEP_DEVICE_1);
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TON_MIN,   Tmin_Time_to_Par(Powerstep01_2_CONF_PARAM_TON_MIN_DEVICE_1));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TOFF_MIN,  Tmin_Time_to_Par(Powerstep01_2_CONF_PARAM_TOFF_MIN_DEVICE_1));

				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_CONFIG,    (uint16_t)Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_1 |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_1       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_TQ_REG_DEVICE_1        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_1         |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_1       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_1        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_TSW_DEVICE_1           |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PRED_EN_DEVICE_1);
			}
			break;
		case 2:
			cmVm = Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_2;
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ACC,       AccDec_Steps_to_Par(Powerstep01_2_CONF_PARAM_ACC_DEVICE_2));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_DEC,       AccDec_Steps_to_Par(Powerstep01_2_CONF_PARAM_DEC_DEVICE_2));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MAX_SPEED, MaxSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_MAX_SPEED_DEVICE_2));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MIN_SPEED, Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_2|
			//                                                            MinSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_MIN_SPEED_DEVICE_2));

			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ACC,       AccDec_rmin2_to_Par(Powerstep01_2_rmin2_Par_ACC_DEVICE_2));   //加速寄存器      +
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_DEC,        AccDec_rmin2_to_Par(Powerstep01_2_rmin2_Par_DEC_DEVICE_2));   //减速度寄存器
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MAX_SPEED,  MaxSpd_rmin_to_Par(Powerstep01_2_rmin_Par_MAX_SPEED_DEVICE_2));  //最大速度
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MIN_SPEED, Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_2 |
			                          MinSpd_rmin_to_Par(Powerstep01_2_rmin_Par_MIN_SPEED_DEVICE_2));    //最小速度


			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FS_SPD,    Powerstep01_2_CONF_PARAM_BOOST_MODE_DEVICE_2 |
			                          FSSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_FS_SPD_DEVICE_2));
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_INT_SPD,   IntSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_INT_SPD_DEVICE_2)); //voltage mode only but not redefined for current mode
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_K_THERM,   KTherm_to_Par(Powerstep01_2_CONF_PARAM_K_THERM_DEVICE_2));       //voltage mode only but not redefined for current mode
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_OCD_TH,    (uint8_t)Powerstep01_2_CONF_PARAM_OCD_TH_DEVICE_2);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STALL_TH,  StallTh_to_Par(Powerstep01_2_CONF_PARAM_STALL_TH_DEVICE_2));      //voltage mode only but not redefined for current mode
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STEP_MODE, (uint8_t)Powerstep01_2_CONF_PARAM_SYNC_MODE_DEVICE_2 |
			                          (uint8_t)Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_2 |
			                          (uint8_t)Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_2);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ALARM_EN,  Powerstep01_2_CONF_PARAM_ALARM_EN_DEVICE_2);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_GATECFG1,  (uint16_t)Powerstep01_2_CONF_PARAM_IGATE_DEVICE_2 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TCC_DEVICE_2   |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TBOOST_DEVICE_2 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_WD_EN_DEVICE_2);
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_GATECFG2,  (uint16_t)Powerstep01_2_CONF_PARAM_TBLANK_DEVICE_2 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TDT_DEVICE_2);

			// Voltage mode
			if (cmVm == Powerstep01_2_CM_VM_VOLTAGE)
			{
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_HOLD,  Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_HOLD_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_RUN,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_RUN_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_ACC,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_ACC_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_DEC,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_DEC_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ST_SLP,     BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_ST_SLP_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FN_SLP_ACC, BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_FN_SLP_ACC_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FN_SLP_DEC, BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_FN_SLP_DEC_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_CONFIG,     (uint16_t)Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_2 |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_2       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VS_COMP_DEVICE_2       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_2         |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_2       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_2        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PWM_DIV_DEVICE_2       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PWM_MUL_DEVICE_2);
			}
			else
			{
				// Current mode
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_HOLD, Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_RUN,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_ACC,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_DEC,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_T_FAST,    (uint8_t)Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_2 |
				                          (uint8_t)Powerstep01_2_CONF_PARAM_FAST_STEP_DEVICE_2);
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TON_MIN,   Tmin_Time_to_Par(Powerstep01_2_CONF_PARAM_TON_MIN_DEVICE_2));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TOFF_MIN,  Tmin_Time_to_Par(Powerstep01_2_CONF_PARAM_TOFF_MIN_DEVICE_2));

				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_CONFIG,    (uint16_t)Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_2 |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_2       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_TQ_REG_DEVICE_2        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_2         |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_2       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_2        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_TSW_DEVICE_2           |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PRED_EN_DEVICE_2);
			}

			break;
		case 3 :
			cmVm = Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_3;
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ACC,       AccDec_Steps_to_Par(Powerstep01_2_CONF_PARAM_ACC_DEVICE_3));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_DEC,       AccDec_Steps_to_Par(Powerstep01_2_CONF_PARAM_DEC_DEVICE_3));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MAX_SPEED, MaxSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_MAX_SPEED_DEVICE_3));
			//      Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MIN_SPEED, Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_3|
			//                                                            MinSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_MIN_SPEED_DEVICE_3));

           
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ACC,       AccDec_rmin2_to_Par(Powerstep01_2_rmin2_Par_ACC_DEVICE_3));   //加速寄存器      +
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_DEC,        AccDec_rmin2_to_Par(Powerstep01_2_rmin2_Par_DEC_DEVICE_3));   //减速度寄存器
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MAX_SPEED,  MaxSpd_rmin_to_Par(Powerstep01_2_rmin_Par_MAX_SPEED_DEVICE_3));  //最大速度
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_MIN_SPEED, Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_3 |
			                          MinSpd_rmin_to_Par(Powerstep01_2_rmin_Par_MIN_SPEED_DEVICE_3));    //最小速度



			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FS_SPD,    Powerstep01_2_CONF_PARAM_BOOST_MODE_DEVICE_3 |
			                          FSSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_FS_SPD_DEVICE_3));
            
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_INT_SPD,   IntSpd_Steps_to_Par(Powerstep01_2_CONF_PARAM_INT_SPD_DEVICE_3)); //voltage mode only but not redefined for current mode
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_K_THERM,   KTherm_to_Par(Powerstep01_2_CONF_PARAM_K_THERM_DEVICE_3));       //voltage mode only but not redefined for current mode
	
            Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_OCD_TH,    (uint8_t)Powerstep01_2_CONF_PARAM_OCD_TH_DEVICE_3);
		
            Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STALL_TH,  StallTh_to_Par(Powerstep01_2_CONF_PARAM_STALL_TH_DEVICE_3));      //voltage mode only but not redefined for current mode
		
            Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_STEP_MODE, (uint8_t)Powerstep01_2_CONF_PARAM_SYNC_MODE_DEVICE_3 |
			                          (uint8_t)Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_3 |
			                          (uint8_t)Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_3);
   
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ALARM_EN,  Powerstep01_2_CONF_PARAM_ALARM_EN_DEVICE_3);


			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_GATECFG1,  (uint16_t)Powerstep01_2_CONF_PARAM_IGATE_DEVICE_3 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TCC_DEVICE_3   |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TBOOST_DEVICE_3 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_WD_EN_DEVICE_3);
            
			Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_GATECFG2,  (uint16_t)Powerstep01_2_CONF_PARAM_TBLANK_DEVICE_3 |
			                          (uint16_t)Powerstep01_2_CONF_PARAM_TDT_DEVICE_3);
			// Voltage mode
			if (cmVm == Powerstep01_2_CM_VM_VOLTAGE)
			{
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_HOLD,  Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_HOLD_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_RUN,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_RUN_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_ACC,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_ACC_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_KVAL_DEC,   Kval_Perc_to_Par(Powerstep01_2_CONF_PARAM_KVAL_DEC_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_ST_SLP,     BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_ST_SLP_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FN_SLP_ACC, BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_FN_SLP_ACC_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_FN_SLP_DEC, BEMF_Slope_Perc_to_Par(Powerstep01_2_CONF_PARAM_FN_SLP_DEC_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_CONFIG,     (uint16_t)Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_3 |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_3      |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VS_COMP_DEVICE_3       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_3        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_3       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_3        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PWM_DIV_DEVICE_3       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PWM_MUL_DEVICE_3);
			}
			else
			{
				// Current mode
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_HOLD, Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_RUN,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_ACC,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TVAL_DEC,  Tval_Real_Current_to_Par(Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_T_FAST,    (uint8_t)Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_3 |
				                          (uint8_t)Powerstep01_2_CONF_PARAM_FAST_STEP_DEVICE_3);
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TON_MIN,   Tmin_Time_to_Par(Powerstep01_2_CONF_PARAM_TON_MIN_DEVICE_3));
				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_TOFF_MIN,  Tmin_Time_to_Par(Powerstep01_2_CONF_PARAM_TOFF_MIN_DEVICE_3));

				Powerstep01_2_CmdSetParam(deviceId, Powerstep01_2_CONFIG,    (uint16_t)Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_3 |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_3       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_TQ_REG_DEVICE_3        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_3         |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_3       |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_3        |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_TSW_DEVICE_3           |
				                          (uint16_t)Powerstep01_2_CONF_PARAM_PRED_EN_DEVICE_3);
			}
			break;
	}
}

/******************************************************//**
 * @brief Write and receive a byte via SPI
 * @param[in] pByteToTransmit pointer to the byte to transmit
 * @param[in] pReceivedByte pointer to the received byte
 * @retval None
 *********************************************************/
void Powerstep01_2_WriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte)
{

	if (BSP_MotorControlBoard2_SpiWriteBytes(pByteToTransmit, pReceivedByte, numberOfDevices2) != 0)
	{
		Powerstep01_2_ErrorHandler(Powerstep01_2_ERROR_1);
	}

	if (isrFlag2)
	{
		spi2PreemtionByIsr = TRUE;
	}
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
void MyFlagInterruptHandler2(void)
{
	/* Get the value of the status register via the command GET_STATUS */
	uint16_t statusRegister = BSP_MotorControl2_CmdGetStatus(0);

	/* Check HIZ flag: if set, power brigdes are disabled */
	if ((statusRegister & Powerstep01_2_STATUS_HIZ) == Powerstep01_2_STATUS_HIZ)
	{
		// HIZ state
	}

	/* Check BUSY flag: if not set, a command is under execution */
	if ((statusRegister & Powerstep01_2_STATUS_BUSY) == 0)
	{
		// BUSY
	}

	/* Check SW_F flag: if not set, the SW input is opened */
	if ((statusRegister & Powerstep01_2_STATUS_SW_F ) == 0)
	{
		// SW OPEN
	}
	else
	{
		// SW CLOSED
	}
	/* Check SW_EN bit */
	if ((statusRegister & Powerstep01_2_STATUS_SW_EVN) == Powerstep01_2_STATUS_SW_EVN)
	{
		// switch turn_on event
	}
	/* Check direction bit */
	if ((statusRegister & Powerstep01_2_STATUS_DIR) == 0)
	{
		// BACKWARD
	}
	else
	{
		// FORWARD
	}
	if ((statusRegister & Powerstep01_2_STATUS_MOT_STATUS) == Powerstep01_2_STATUS_MOT_STATUS_STOPPED )
	{
		// MOTOR STOPPED
	}
	else  if ((statusRegister & Powerstep01_2_STATUS_MOT_STATUS) == Powerstep01_2_STATUS_MOT_STATUS_ACCELERATION )
	{
		// MOTOR ACCELERATION
	}
	else  if ((statusRegister & Powerstep01_2_STATUS_MOT_STATUS) == Powerstep01_2_STATUS_MOT_STATUS_DECELERATION )
	{
		// MOTOR DECELERATION
	}
	else  if ((statusRegister & Powerstep01_2_STATUS_MOT_STATUS) == Powerstep01_2_STATUS_MOT_STATUS_CONST_SPD )
	{
		// MOTOR RUNNING AT CONSTANT SPEED
	}

	/* Check Command Error flag: if set, the command received by SPI can't be performed */
	/* This often occures when a command is sent to the Powerstep01 */
	/* while it is in HIZ state or it the sent command does not exist*/
	if ((statusRegister & Powerstep01_2_STATUS_CMD_ERROR) == Powerstep01_2_STATUS_CMD_ERROR)
	{
		// Command Error
	}

	/* Check Step mode clock flag: if set, the device is working in step clock mode */
	if ((statusRegister & Powerstep01_2_STATUS_STCK_MOD) == Powerstep01_2_STATUS_STCK_MOD)
	{
		//Step clock mode enabled
	}

	/* Check UVLO flag: if not set, there is an undervoltage lock-out */
	if ((statusRegister & Powerstep01_2_STATUS_UVLO) == 0)
	{
		//undervoltage lock-out
	}

	/* Check UVLO ADC flag: if not set, there is an ADC undervoltage lock-out */
	if ((statusRegister & Powerstep01_2_STATUS_UVLO_ADC) == 0)
	{
		//ADC undervoltage lock-out
	}

	/* Check thermal STATUS flags: if  set, the thermal status is not normal */
	if ((statusRegister & Powerstep01_2_STATUS_TH_STATUS) != 0)
	{
		//thermal status: 1: Warning, 2: Bridge shutdown, 3: Device shutdown
	}

	/* Check OCD  flag: if not set, there is an overcurrent detection */
	if ((statusRegister & Powerstep01_2_STATUS_OCD) == 0)
	{
		//overcurrent detection
	}

	/* Check STALL_A flag: if not set, there is a Stall condition on bridge A */
	if ((statusRegister & Powerstep01_2_STATUS_STALL_A) == 0)
	{
		//overcurrent detection
	}

	/* Check STALL_B flag: if not set, there is a Stall condition on bridge B */
	if ((statusRegister & Powerstep01_2_STATUS_STALL_B) == 0)
	{
		//overcurrent detection
	}

}

void MyErrorHandler2(uint16_t error)
{
	/* Backup error number */
	gLastError2 = error;

	/* Infinite loop */
	//	while (1)
	//	{
	//		if (gLastError2 == 0x01)
	//		{
	//			break;
	//		}
	//	}
}


void MyBusyInterruptHandler2(void)
{

	if (BSP_MotorControl2_CheckBusyHw())
	{
		/* Busy pin is low, so at list one Powerstep01 chip is busy */
		/* To be customized (for example Switch on a LED) */
	}
	else
	{
		/* To be customized (for example Switch off a LED) */
	}
}
