/**
  ******************************************************************************
  * @file    motorcontrol.h
  * @author  IPC Rennes
  * @version V1.0.0
  * @date    12-November-2014
  * @brief   This file provides common definitions for motor control
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT(c) 2014 STMicroelectronics</center></h2>
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */

#include "ToeTechnology.h"
#include "SPI1.h"
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MOTOR_CONTROL_H
#define __MOTOR_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

	/* Includes ------------------------------------------------------------------*/
#include "motor.h"

	/** @addtogroup BSP
	  * @{
	  */

	/** @addtogroup MOTOR_CONTROL
	  * @{
	  */

	/** @defgroup MOTOR_CONTROL_Exported_Types
	  * @{
	  */



	/**
	  * @}
	  */

	/** @defgroup MOTOR_CONTROL_Exported_Constants
	  * @{
	  */

	///Motor control board id for Powerstep01
#define BSP_MOTOR_CONTROL_BOARD_ID_POWERSTEP01 (0001)   //powerstep芯片类型--两路相同

	/**
	  * @}
	  */


	/** @defgroup MOTOR_CONTROL_Exported_Macros
	  * @{
	  */
#if  defined ( __GNUC__ )
#ifndef __weak
#define __weak   __attribute__((weak))
#endif /* __weak */
#endif /* __GNUC__ */           //相同
	/**
	  * @}
	  */

	/** @defgroup MOTOR_CONTROL_Weak_Function_Prototypes
	  * @{
	  */

	__weak motorDrv_t1 *Powerstep01_1_GetMotorHandle(void);
	__weak motorDrv_t1 *Powerstep01_2_GetMotorHandle(void);

	/**
	  * @}
	  */

	/** @defgroup MOTOR_CONTROL_Exported_Functions
	  * @{
	  */


	//SPI第一路声明
	extern	void BSP_MotorControl1_AttachErrorHandler(void (*callback)(uint16_t));
	extern void BSP_MotorControl1_AttachFlagInterrupt(void (*callback)(void));
	void BSP_MotorControl1_AttachBusyInterrupt(void (*callback)(void));
	void BSP_MotorControl1_ErrorHandler(uint16_t error);

	void BSP_MotorControl1_FlagInterruptHandler(void);
	uint16_t BSP_MotorControl1_GetAcceleration(uint8_t deviceId);
	uint16_t BSP_MotorControl1_GetBoardId(void);
	uint16_t BSP_MotorControl1_GetCurrentSpeed(uint8_t deviceId);
	uint16_t BSP_MotorControl1_GetDeceleration(uint8_t deviceId);
	motorState_t BSP_MotorControl1_GetDeviceState(uint8_t deviceId);
	uint8_t BSP_MotorControl1_GetFwVersion(void);
	int32_t BSP_MotorControl1_GetMark(uint8_t deviceId);
	uint16_t BSP_MotorControl1_GetMaxSpeed(uint8_t deviceId);
	uint16_t BSP_MotorControl1_GetMinSpeed(uint8_t deviceId);
	int32_t BSP_MotorControl1_GetPosition(uint8_t deviceId);
	void BSP_MotorControl1_GoHome(uint8_t deviceId);
	void BSP_MotorControl1_GoMark(uint8_t deviceId);
	void BSP_MotorControl1_GoTo(uint8_t deviceId, int32_t targetPosition);
	void BSP_MotorControl1_HardStop(uint8_t deviceId);
	void BSP_MotorControl1_Move(uint8_t deviceId, motorDir_t direction, uint32_t stepCount);
	void BSP_MotorControl1_ResetAllDevices(void);
	void BSP_MotorControl1_Run(uint8_t deviceId, motorDir_t direction);
	bool BSP_MotorControl1_SetAcceleration(uint8_t deviceId, uint16_t newAcc);
	bool BSP_MotorControl1_SetDeceleration(uint8_t deviceId, uint16_t newDec);
	void BSP_MotorControl1_SetHome(uint8_t deviceId);
	void BSP_MotorControl1_SetMark(uint8_t deviceId);
	bool BSP_MotorControl1_SetMaxSpeed(uint8_t deviceId, uint16_t newMaxSpeed);
	bool BSP_MotorControl1_SetMinSpeed(uint8_t deviceId, uint16_t newMinSpeed);
	bool BSP_MotorControl1_SoftStop(uint8_t deviceId);
	void BSP_MotorControl1_StepClockHandler(uint8_t deviceId);
	void BSP_MotorControl1_WaitWhileActive(uint8_t deviceId);
	void BSP_MotorControl1_CmdDisable(uint8_t deviceId);
	void BSP_MotorControl1_CmdEnable(uint8_t deviceId);
	uint32_t BSP_MotorControl1_CmdGetParam(uint8_t deviceId, uint32_t param);
	uint16_t BSP_MotorControl1_CmdGetStatus(uint8_t deviceId);
	void BSP_MotorControl1_CmdNop(uint8_t deviceId);
	void BSP_MotorControl1_CmdSetParam(uint8_t deviceId, uint32_t param, uint32_t value);
	uint16_t BSP_MotorControl1_ReadStatusRegister(uint8_t deviceId);
	void BSP_MotorControl1_ReleaseReset(void) ;
	void BSP_MotorControl1_Reset(void);
	void BSP_MotorControl1_SelectStepMode(uint8_t deviceId,  motorStepMode_t stepMod);
	void BSP_MotorControl1_SetDirection(uint8_t deviceId, motorDir_t dir);
	void BSP_MotorControl1_CmdGoToDir(uint8_t deviceId, motorDir_t dir, int32_t abs_pos);
	uint8_t BSP_MotorControl1_CheckBusyHw(void);
	uint8_t BSP_MotorControl1_CheckStatusHw(void);
	void BSP_MotorControl1_CmdGoUntil(uint8_t deviceId, motorAction_t action, motorDir_t dir, uint32_t speed);
	void BSP_MotorControl1_CmdHardHiZ(uint8_t deviceId);
	void BSP_MotorControl1_CmdReleaseSw(uint8_t deviceId, motorAction_t action, motorDir_t dir);
	void BSP_MotorControl1_CmdResetDevice(uint8_t deviceId);
	void BSP_MotorControl1_CmdResetPos(uint8_t deviceId);
	void BSP_MotorControl1_CmdRun(uint8_t deviceId, motorDir_t dir, uint32_t speed);
	void BSP_MotorControl1_CmdSoftHiZ(uint8_t deviceId);
	void BSP_MotorControl1_CmdStepClock(uint8_t deviceId, motorDir_t dir);
	void BSP_MotorControl1_FetchAndClearAllStatus(void);
	uint16_t BSP_MotorControl1_GetFetchedStatus(uint8_t deviceId);
	uint8_t BSP_MotorControl1_GetNbDevices(void);
	bool BSP_MotorControl1_IsDeviceBusy(uint8_t deviceId);
	void BSP_MotorControl1_SendQueuedCommands(void);
	void BSP_MotorControl1_QueueCommands(uint8_t deviceId, uint8_t param, int32_t value);
	void BSP_MotorControl1_WaitForAllDevicesNotBusy(void);
	void BSP_MotorControl1_BusyInterruptHandler(void);
	void BSP_MotorControl1_CmdSoftStop(uint8_t deviceId);
	void BSP_MotorControl1_StartStepClock(uint16_t newFreq);
	void BSP_MotorControl1_StopStepClock(void);
	void BSP_MotorControl1_Init( uint8_t id, uint8_t nbDevices);
    



	//第二路函数声明
	void BSP_MotorControl2_AttachErrorHandler(void (*callback)(uint16_t));
	void BSP_MotorControl2_AttachFlagInterrupt(void (*callback)(void));
	void BSP_MotorControl2_AttachBusyInterrupt(void (*callback)(void));
	void BSP_MotorControl2_ErrorHandler(uint16_t error);

	void BSP_MotorControl2_FlagInterruptHandler(void);
	uint16_t BSP_MotorControl2_GetAcceleration(uint8_t deviceId);
	uint16_t BSP_MotorControl2_GetBoardId(void);
	uint16_t BSP_MotorControl2_GetCurrentSpeed(uint8_t deviceId);
	uint16_t BSP_MotorControl2_GetDeceleration(uint8_t deviceId);
	motorState_t BSP_MotorControl2_GetDeviceState(uint8_t deviceId);
	uint8_t BSP_MotorControl2_GetFwVersion(void);
	int32_t BSP_MotorControl2_GetMark(uint8_t deviceId);
	uint16_t BSP_MotorControl2_GetMaxSpeed(uint8_t deviceId);
	uint16_t BSP_MotorControl2_GetMinSpeed(uint8_t deviceId);
	int32_t BSP_MotorControl2_GetPosition(uint8_t deviceId);
	void BSP_MotorControl2_GoHome(uint8_t deviceId);
	void BSP_MotorControl2_GoMark(uint8_t deviceId);
	void BSP_MotorControl2_GoTo(uint8_t deviceId, int32_t targetPosition);
	void BSP_MotorControl2_HardStop(uint8_t deviceId);
	void BSP_MotorControl2_Move(uint8_t deviceId, motorDir_t direction, uint32_t stepCount);
	void BSP_MotorControl2_ResetAllDevices(void);              //假的
	void BSP_MotorControl2_Run(uint8_t deviceId, motorDir_t direction);              //假的
	bool BSP_MotorControl2_SetAcceleration(uint8_t deviceId, uint16_t newAcc);              //假的
	bool BSP_MotorControl2_SetDeceleration(uint8_t deviceId, uint16_t newDec);              //假的
	void BSP_MotorControl2_SetHome(uint8_t deviceId);
	void BSP_MotorControl2_SetMark(uint8_t deviceId);
	bool BSP_MotorControl2_SetMaxSpeed(uint8_t deviceId, uint16_t newMaxSpeed);              //假的
	bool BSP_MotorControl2_SetMinSpeed(uint8_t deviceId, uint16_t newMinSpeed);              //假的
	bool BSP_MotorControl2_SoftStop(uint8_t deviceId);                                      //假的
	void BSP_MotorControl2_StepClockHandler(uint8_t deviceId);              //假的
	void BSP_MotorControl2_WaitWhileActive(uint8_t deviceId);
	void BSP_MotorControl2_CmdDisable(uint8_t deviceId);              //假的
	void BSP_MotorControl2_CmdEnable(uint8_t deviceId);              //假的
	uint32_t BSP_MotorControl2_CmdGetParam(uint8_t deviceId, uint32_t param);
	uint16_t BSP_MotorControl2_CmdGetStatus(uint8_t deviceId);
	void BSP_MotorControl2_CmdNop(uint8_t deviceId);
	void BSP_MotorControl2_CmdSetParam(uint8_t deviceId, uint32_t param, uint32_t value);
	uint16_t BSP_MotorControl2_ReadStatusRegister(uint8_t deviceId);                                    //假的
	void BSP_MotorControl2_ReleaseReset(void) ;                                    //自己写
	void BSP_MotorControl2_Reset(void);                                    //自己写
	void BSP_MotorControl2_SelectStepMode(uint8_t deviceId,  motorStepMode_t stepMod);
	void BSP_MotorControl2_SetDirection(uint8_t deviceId, motorDir_t dir);                                    //假的
	void BSP_MotorControl2_CmdGoToDir(uint8_t deviceId, motorDir_t dir, int32_t abs_pos);
	uint8_t BSP_MotorControl2_CheckBusyHw(void);
	uint8_t BSP_MotorControl2_CheckStatusHw(void);
	void BSP_MotorControl2_CmdGoUntil(uint8_t deviceId, motorAction_t action, motorDir_t dir, uint32_t speed);
	void BSP_MotorControl2_CmdHardHiZ(uint8_t deviceId);
	void BSP_MotorControl2_CmdReleaseSw(uint8_t deviceId, motorAction_t action, motorDir_t dir);  //----
	void BSP_MotorControl2_CmdResetDevice(uint8_t deviceId);
	void BSP_MotorControl2_CmdResetPos(uint8_t deviceId);   //---==sethome
	void BSP_MotorControl2_CmdRun(uint8_t deviceId, motorDir_t dir, uint32_t speed);
	void BSP_MotorControl2_CmdSoftHiZ(uint8_t deviceId);
	void BSP_MotorControl2_CmdStepClock(uint8_t deviceId, motorDir_t dir);
	void BSP_MotorControl2_FetchAndClearAllStatus(void);//------
	uint16_t BSP_MotorControl2_GetFetchedStatus(uint8_t deviceId);//------
	uint8_t BSP_MotorControl2_GetNbDevices(void);//------
	bool BSP_MotorControl2_IsDeviceBusy(uint8_t deviceId);//------
	void BSP_MotorControl2_SendQueuedCommands(void);
	void BSP_MotorControl2_QueueCommands(uint8_t deviceId, uint8_t param, int32_t value);
	void BSP_MotorControl2_WaitForAllDevicesNotBusy(void);
	void BSP_MotorControl2_BusyInterruptHandler(void);
	void BSP_MotorControl2_CmdSoftStop(uint8_t deviceId);
	void BSP_MotorControl2_StartStepClock(uint16_t newFreq);
	void BSP_MotorControl2_StopStepClock(void);
	void BSP_MotorControl2_Init( uint8_t id, uint8_t nbDevices);

	/**
	  * @}
	  */

	/**
	  * @}
	  */

	/**
	  * @}
	  */

#ifdef __cplusplus
}
#endif

#endif /* __MOTOR_CONTROL_H */



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

