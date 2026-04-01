/**************************************************************************//**
  * @file    powerstep01.h
  * @author  IPC Rennes
  * @version V1.1.0
  * @date    November 12, 2014
  * @brief   Header for Powerstep01 motor driver (Microstepping controller with power MOSFETs)
  * @note    (C) COPYRIGHT 2014 STMicroelectronics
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _Powerstep01_1_H_INCLUDED
#define _Powerstep01_1_H_INCLUDED

#ifdef __cplusplus
extern "C" {
#endif

	/* Includes ------------------------------------------------------------------*/
#include "powerstep_target.h"
#include "stm32f10x.h"
#include "stdint.h"
#include "motor.h"
#include "main.h"

	/** @addtogroup BSP
	  * @{
	  */

	/** @addtogroup POWERSTEP01
	  * @{
	  */

	/* Exported Constants --------------------------------------------------------*/

	/** @addtogroup Powerstep01_1_Exported_Constants
	  * @{
	  */

	motorDrv_t1 *Powerstep01_1_GetMotorHandle(void);
	motorDrv_t1 *Powerstep01_2_GetMotorHandle(void);

	///各个指令需要的命令+参数  的字节数

	void MyBusyInterruptHandler1(void);
	void MyFlagInterruptHandler1(void);
	void MyErrorHandler1(uint16_t);

	void MyBusyInterruptHandler2(void);
	void MyFlagInterruptHandler2(void);
	void MyErrorHandler2(uint16_t);

	/// Current FW version
#define Powerstep01_1_FW_VERSION (1)

	/// Powerstep01 max number of bytes of command & arguments to set a parameter
#define Powerstep01_1_CMD_ARG_MAX_NB_BYTES              (4)

	/// Powerstep01 command + argument bytes number for NOP command
#define Powerstep01_1_CMD_ARG_NB_BYTES_NOP              (1)
	/// Powerstep01 command + argument bytes number for RUN command
#define Powerstep01_1_CMD_ARG_NB_BYTES_RUN              (4)
	/// Powerstep01 command + argument bytes number for STEP_CLOCK command
#define Powerstep01_1_CMD_ARG_NB_BYTES_STEP_CLOCK       (1)
	/// Powerstep01 command + argument bytes number for MOVE command
#define Powerstep01_1_CMD_ARG_NB_BYTES_MOVE             (4)
	/// Powerstep01 command + argument bytes number for GO_TO command
#define Powerstep01_1_CMD_ARG_NB_BYTES_GO_TO            (4)
	/// Powerstep01 command + argument bytes number for GO_TO_DIR command
#define Powerstep01_1_CMD_ARG_NB_BYTES_GO_TO_DIR        (4)
	/// Powerstep01 command + argument bytes number for GO_UNTIL command
#define Powerstep01_1_CMD_ARG_NB_BYTES_GO_UNTIL         (4)
	/// Powerstep01 command + argument bytes number for RELEASE_SW command
#define Powerstep01_1_CMD_ARG_NB_BYTES_RELEASE_SW       (1)
	/// Powerstep01 command + argument bytes number for GO_HOME command
#define Powerstep01_1_CMD_ARG_NB_BYTES_GO_HOME          (1)
	/// Powerstep01 command + argument bytes number for GO_MARK command
#define Powerstep01_1_CMD_ARG_NB_BYTES_GO_MARK          (1)
	/// Powerstep01 command + argument bytes number for RESET_POS command
#define Powerstep01_1_CMD_ARG_NB_BYTES_RESET_POS        (1)
	/// Powerstep01 command + argument bytes number for RESET_DEVICE command
#define Powerstep01_1_CMD_ARG_NB_BYTES_RESET_DEVICE     (1)
	/// Powerstep01 command + argument bytes number for NOP command
#define Powerstep01_1_CMD_ARG_NB_BYTES_SOFT_STOP        (1)
	/// Powerstep01 command + argument bytes number for HARD_STOP command
#define Powerstep01_1_CMD_ARG_NB_BYTES_HARD_STOP        (1)
	/// Powerstep01 command + argument bytes number for SOFT_HIZ command
#define Powerstep01_1_CMD_ARG_NB_BYTES_SOFT_HIZ         (1)
	/// Powerstep01 command + argument bytes number for ARD_HIZ command
#define Powerstep01_1_CMD_ARG_NB_BYTES_HARD_HIZ         (1)
	/// Powerstep01 command + argument bytes number for GET_STATUS command
#define Powerstep01_1_CMD_ARG_NB_BYTES_GET_STATUS       (1)

	/// Powerstep01 response bytes number
#define Powerstep01_1_RSP_NB_BYTES_GET_STATUS           (2)

	/// Daisy chain command mask
#define DAISY_CHAIN_COMMAND_MASK (0xFA)  //两路用同一个

	/// powerSTEP01 max absolute position
#define Powerstep01_1_MAX_POSITION (int32_t)(0x001FFFFF)

	/// powerSTEP01 min absolute position
#define Powerstep01_1_MIN_POSITION (int32_t)(0xFFE00000)




	/// Current FW version
#define Powerstep01_2_FW_VERSION (1)

	/// Powerstep01 max number of bytes of command & arguments to set a parameter
#define Powerstep01_2_CMD_ARG_MAX_NB_BYTES              (4)

	/// Powerstep01 command + argument bytes number for NOP command
#define Powerstep01_2_CMD_ARG_NB_BYTES_NOP              (1)
	/// Powerstep01 command + argument bytes number for RUN command
#define Powerstep01_2_CMD_ARG_NB_BYTES_RUN              (4)
	/// Powerstep01 command + argument bytes number for STEP_CLOCK command
#define Powerstep01_2_CMD_ARG_NB_BYTES_STEP_CLOCK       (1)
	/// Powerstep01 command + argument bytes number for MOVE command
#define Powerstep01_2_CMD_ARG_NB_BYTES_MOVE             (4)
	/// Powerstep01 command + argument bytes number for GO_TO command
#define Powerstep01_2_CMD_ARG_NB_BYTES_GO_TO            (4)
	/// Powerstep01 command + argument bytes number for GO_TO_DIR command
#define Powerstep01_2_CMD_ARG_NB_BYTES_GO_TO_DIR        (4)
	/// Powerstep01 command + argument bytes number for GO_UNTIL command
#define Powerstep01_2_CMD_ARG_NB_BYTES_GO_UNTIL         (4)
	/// Powerstep01 command + argument bytes number for RELEASE_SW command
#define Powerstep01_2_CMD_ARG_NB_BYTES_RELEASE_SW       (1)
	/// Powerstep01 command + argument bytes number for GO_HOME command
#define Powerstep01_2_CMD_ARG_NB_BYTES_GO_HOME          (1)
	/// Powerstep01 command + argument bytes number for GO_MARK command
#define Powerstep01_2_CMD_ARG_NB_BYTES_GO_MARK          (1)
	/// Powerstep01 command + argument bytes number for RESET_POS command
#define Powerstep01_2_CMD_ARG_NB_BYTES_RESET_POS        (1)
	/// Powerstep01 command + argument bytes number for RESET_DEVICE command
#define Powerstep01_2_CMD_ARG_NB_BYTES_RESET_DEVICE     (1)
	/// Powerstep01 command + argument bytes number for NOP command
#define Powerstep01_2_CMD_ARG_NB_BYTES_SOFT_STOP        (1)
	/// Powerstep01 command + argument bytes number for HARD_STOP command
#define Powerstep01_2_CMD_ARG_NB_BYTES_HARD_STOP        (1)
	/// Powerstep01 command + argument bytes number for SOFT_HIZ command
#define Powerstep01_2_CMD_ARG_NB_BYTES_SOFT_HIZ         (1)
	/// Powerstep01 command + argument bytes number for ARD_HIZ command
#define Powerstep01_2_CMD_ARG_NB_BYTES_HARD_HIZ         (1)
	/// Powerstep01 command + argument bytes number for GET_STATUS command
#define Powerstep01_2_CMD_ARG_NB_BYTES_GET_STATUS       (1)

	/// Powerstep01 response bytes number
#define Powerstep01_2_RSP_NB_BYTES_GET_STATUS           (2)

	/// Daisy chain command mask
#define DAISY_CHAIN_COMMAND_MASK (0xFA)  //两路用同一个

	/// powerSTEP01 max absolute position
#define Powerstep01_2_MAX_POSITION (int32_t)(0x001FFFFF)

	/// powerSTEP01 min absolute position
#define Powerstep01_2_MIN_POSITION (int32_t)(0xFFE00000)

	/**
	  * @}
	  */

	/* Exported Types  -------------------------------------------------------*/

	/** @defgroup Powerstep01_1_Exported_Types
	  * @{
	  */


	///寄存器的值的定义





	/// masks for ABS_POS register of PowerStep01
	typedef enum
	{
	    Powerstep01_1_ABS_POS_VALUE_MASK        = ((uint32_t) 0x003FFFFF),
	    Powerstep01_1_ABS_POS_SIGN_BIT_MASK     = ((uint32_t) 0x00200000)
	} Powerstep01_1_AbsPosMasks_t;

	/// masks for EL_POS register of PowerStep01
	typedef enum
	{
	    Powerstep01_1_ELPOS_STEP_MASK       = ((uint8_t)0xC0),
	    Powerstep01_1_ELPOS_MICROSTEP_MASK  = ((uint8_t)0x3F)
	} Powerstep01_1_ElPosMasks_t;

	/// masks for MIN_SPEED register of PowerStep01
	typedef enum
	{
	    Powerstep01_1_LSPD_OPT        = ((uint16_t) ((0x1) << 12)),
	    Powerstep01_1_MIN_SPEED_MASK  = ((uint16_t)0x0FFF)
	} Powerstep01_1_MinSpeedMasks_t;

	/// Low speed optimization (MIN_SPEED register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_LSPD_OPT_OFF    = ((uint16_t)0x0000),
	    Powerstep01_1_LSPD_OPT_ON     = ((uint16_t)Powerstep01_1_LSPD_OPT)
	} Powerstep01_1_LspdOpt_t;

	/// masks for FS_SPD register of PowerStep01
	typedef enum
	{
	    Powerstep01_1_BOOST_MODE   = ((uint16_t) ((0x1) << 10)),
	    Powerstep01_1_FS_SPD_MASK  = ((uint16_t)0x03FF)
	} Powerstep01_1_FsSpdMasks_t;

	/// Full step boost (FS_SPD register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_BOOST_MODE_OFF    = ((uint16_t)0x0000),
	    Powerstep01_1_BOOST_MODE_ON     = ((uint16_t)Powerstep01_1_BOOST_MODE)
	} Powerstep01_1_BoostMode_t;

	/// Maximum fall step times (T_FAST register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_FAST_STEP_2us     = ((uint8_t)0x00),
	    Powerstep01_1_FAST_STEP_4us     = ((uint8_t)0x01),
	    Powerstep01_1_FAST_STEP_6us     = ((uint8_t)0x02),
	    Powerstep01_1_FAST_STEP_8us     = ((uint8_t)0x03),
	    Powerstep01_1_FAST_STEP_10us    = ((uint8_t)0x04),
	    Powerstep01_1_FAST_STEP_12us    = ((uint8_t)0x05),
	    Powerstep01_1_FAST_STEP_14us    = ((uint8_t)0x06),
	    Powerstep01_1_FAST_STEP_16us    = ((uint8_t)0x07),
	    Powerstep01_1_FAST_STEP_18us    = ((uint8_t)0x08),
	    Powerstep01_1_FAST_STEP_20us    = ((uint8_t)0x09),
	    Powerstep01_1_FAST_STEP_22us    = ((uint8_t)0x0A),
	    Powerstep01_1_FAST_STEP_24s     = ((uint8_t)0x0B),
	    Powerstep01_1_FAST_STEP_26us    = ((uint8_t)0x0C),
	    Powerstep01_1_FAST_STEP_28us    = ((uint8_t)0x0D),
	    Powerstep01_1_FAST_STEP_30us    = ((uint8_t)0x0E),
	    Powerstep01_1_FAST_STEP_32us    = ((uint8_t)0x0F)
	} Powerstep01_1_FastStep_t;

#ifdef Powerstep01
    //2022.7.29
 	/// Maximum fast decay times (T_FAST register of PowerStep01)
	typedef enum
	{
		Powerstep01_1_TOFF_FAST_2us     = (((uint8_t)0x00) << 4),
		Powerstep01_1_TOFF_FAST_4us     = (((uint8_t)0x01) << 4),
		Powerstep01_1_TOFF_FAST_6us     = (((uint8_t)0x02) << 4),
		Powerstep01_1_TOFF_FAST_8us     = (((uint8_t)0x03) << 4),
		Powerstep01_1_TOFF_FAST_10us    = (((uint8_t)0x04) << 4),
		Powerstep01_1_TOFF_FAST_12us    = (((uint8_t)0x05) << 4),
		Powerstep01_1_TOFF_FAST_14us    = (((uint8_t)0x06) << 4),
		Powerstep01_1_TOFF_FAST_16us    = (((uint8_t)0x07) << 4),
		Powerstep01_1_TOFF_FAST_18us    = (((uint8_t)0x08) << 4),
		Powerstep01_1_TOFF_FAST_20us    = (((uint8_t)0x09) << 4),
		Powerstep01_1_TOFF_FAST_22us    = (((uint8_t)0x0A) << 4),
		Powerstep01_1_TOFF_FAST_24us    = (((uint8_t)0x0B) << 4),
		Powerstep01_1_TOFF_FAST_26us    = (((uint8_t)0x0C) << 4),
		Powerstep01_1_TOFF_FAST_28us    = (((uint8_t)0x0D) << 4),
		Powerstep01_1_TOFF_FAST_30us    = (((uint8_t)0x0E) << 4),
		Powerstep01_1_TOFF_FAST_32us    = (((uint8_t)0x0F) << 4)
	} Powerstep01_1_ToffFast_t;
   
    
    

#else

	/// Maximum fast decay times (T_FAST register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_TOFF_FAST_0_5us     = (((uint8_t)0x00) << 4),
	    Powerstep01_1_TOFF_FAST_1us     = (((uint8_t)0x01) << 4),
	    Powerstep01_1_TOFF_FAST_1_5us     = (((uint8_t)0x02) << 4),
	    Powerstep01_1_TOFF_FAST_2us     = (((uint8_t)0x03) << 4),
	    Powerstep01_1_TOFF_FAST_2_5us    = (((uint8_t)0x04) << 4),
	    Powerstep01_1_TOFF_FAST_3us    = (((uint8_t)0x05) << 4),
	    Powerstep01_1_TOFF_FAST_3_5us    = (((uint8_t)0x06) << 4),
	    Powerstep01_1_TOFF_FAST_4us    = (((uint8_t)0x07) << 4),
	    Powerstep01_1_TOFF_FAST_4_5us    = (((uint8_t)0x08) << 4),
	    Powerstep01_1_TOFF_FAST_5us    = (((uint8_t)0x09) << 4),
	    Powerstep01_1_TOFF_FAST_5_5us    = (((uint8_t)0x0A) << 4),
	    Powerstep01_1_TOFF_FAST_6us    = (((uint8_t)0x0B) << 4),
	    Powerstep01_1_TOFF_FAST_6_5us    = (((uint8_t)0x0C) << 4),
	    Powerstep01_1_TOFF_FAST_7us    = (((uint8_t)0x0D) << 4),
	    Powerstep01_1_TOFF_FAST_7_5us    = (((uint8_t)0x0E) << 4),
	    Powerstep01_1_TOFF_FAST_8us    = (((uint8_t)0x0F) << 4)
	} Powerstep01_1_ToffFast_t;


#endif

	/// Overcurrent threshold options (OCD register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_OCD_TH_31_25mV    = ((uint8_t)0x00),
	    Powerstep01_1_OCD_TH_62_5mV     = ((uint8_t)0x01),
	    Powerstep01_1_OCD_TH_93_75mV    = ((uint8_t)0x02),
	    Powerstep01_1_OCD_TH_125mV      = ((uint8_t)0x03),
	    Powerstep01_1_OCD_TH_156_25mV   = ((uint8_t)0x04),
	    Powerstep01_1_OCD_TH_187_50mV   = ((uint8_t)0x05),
	    Powerstep01_1_OCD_TH_218_75mV   = ((uint8_t)0x06),
	    Powerstep01_1_OCD_TH_250mV      = ((uint8_t)0x07),
	    Powerstep01_1_OCD_TH_281_25mV   = ((uint8_t)0x08),
	    Powerstep01_1_OCD_TH_312_5mV    = ((uint8_t)0x09),
	    Powerstep01_1_OCD_TH_343_75mV   = ((uint8_t)0x0A),
	    Powerstep01_1_OCD_TH_375mV      = ((uint8_t)0x0B),
	    Powerstep01_1_OCD_TH_406_25mV   = ((uint8_t)0x0C),
	    Powerstep01_1_OCD_TH_437_5mV    = ((uint8_t)0x0D),
	    Powerstep01_1_OCD_TH_468_75mV   = ((uint8_t)0x0E),
	    Powerstep01_1_OCD_TH_500mV      = ((uint8_t)0x0F),
	    Powerstep01_1_OCD_TH_531_25mV   = ((uint8_t)0x10),
	    Powerstep01_1_OCD_TH_562_5mV    = ((uint8_t)0x11),
	    Powerstep01_1_OCD_TH_593_75mV   = ((uint8_t)0x12),
	    Powerstep01_1_OCD_TH_625mV      = ((uint8_t)0x13),
	    Powerstep01_1_OCD_TH_656_25mV   = ((uint8_t)0x14),
	    Powerstep01_1_OCD_TH_687_5mV    = ((uint8_t)0x15),
	    Powerstep01_1_OCD_TH_718_75mV   = ((uint8_t)0x16),
	    Powerstep01_1_OCD_TH_750mV      = ((uint8_t)0x17),
	    Powerstep01_1_OCD_TH_781_25mV   = ((uint8_t)0x18),
	    Powerstep01_1_OCD_TH_812_5mV    = ((uint8_t)0x19),
	    Powerstep01_1_OCD_TH_843_75mV   = ((uint8_t)0x1A),
	    Powerstep01_1_OCD_TH_875mV      = ((uint8_t)0x1B),
	    Powerstep01_1_OCD_TH_906_25mV   = ((uint8_t)0x1C),
	    Powerstep01_1_OCD_TH_937_75mV   = ((uint8_t)0x1D),
	    Powerstep01_1_OCD_TH_968_75mV   = ((uint8_t)0x1E),
	    Powerstep01_1_OCD_TH_1V         = ((uint8_t)0x1F)
	} Powerstep01_1_OcdTh_t;

	/// masks for STEP_MODE register of PowerStep01
	typedef enum
	{
	    Powerstep01_1_STEP_MODE_STEP_SEL    = ((uint8_t)0x07),
	    Powerstep01_1_STEP_MODE_CM_VM       = ((uint8_t)0x08),
	    Powerstep01_1_STEP_MODE_SYNC_SEL    = ((uint8_t)0x70),
	    Powerstep01_1_STEP_MODE_SYNC_EN     = ((uint8_t)0x80)
	} Powerstep01_1_StepModeMasks_t;

	/// Voltage or Current mode selection (CM_VM field of STEP_MODE register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_CM_VM_VOLTAGE    = ((uint8_t)0x00),
	    Powerstep01_1_CM_VM_CURRENT    = ((uint8_t)0x08)
	} Powerstep01_1_CmVm_t;

	/// Stepping options (field STEP_SEL of STEP_MODE register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_STEP_SEL_1      = ((uint8_t)0x00),
	    Powerstep01_1_STEP_SEL_1_2    = ((uint8_t)0x01),
	    Powerstep01_1_STEP_SEL_1_4    = ((uint8_t)0x02),
	    Powerstep01_1_STEP_SEL_1_8    = ((uint8_t)0x03),
	    Powerstep01_1_STEP_SEL_1_16   = ((uint8_t)0x04),
	    Powerstep01_1_STEP_SEL_1_32   = ((uint8_t)0x05),
	    Powerstep01_1_STEP_SEL_1_64   = ((uint8_t)0x06),
	    Powerstep01_1_STEP_SEL_1_128  = ((uint8_t)0x07)
	} Powerstep01_1_StepSel_t;

	/// Powerstep01 Sync Output frequency enabling bitw
#define Powerstep01_1_SYNC_EN   ((0x1) << 7)

	/// SYNC_SEL options (STEP_MODE register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_SYNC_SEL_DISABLED   = ((uint8_t)0x00),
	    Powerstep01_1_SYNC_SEL_1_2        = ((uint8_t)(Powerstep01_1_SYNC_EN | 0x00)),
	    Powerstep01_1_SYNC_SEL_1          = ((uint8_t)(Powerstep01_1_SYNC_EN | 0x10)),
	    Powerstep01_1_SYNC_SEL_2          = ((uint8_t)(Powerstep01_1_SYNC_EN | 0x20)),
	    Powerstep01_1_SYNC_SEL_4          = ((uint8_t)(Powerstep01_1_SYNC_EN | 0x30)),
	    Powerstep01_1_SYNC_SEL_8          = ((uint8_t)(Powerstep01_1_SYNC_EN | 0x40)),
	    Powerstep01_1_SYNC_SEL_16         = ((uint8_t)(Powerstep01_1_SYNC_EN | 0x50)),
	    Powerstep01_1_SYNC_SEL_32         = ((uint8_t)(Powerstep01_1_SYNC_EN | 0x60)),
	    Powerstep01_1_SYNC_SEL_64         = ((uint8_t)(Powerstep01_1_SYNC_EN | 0x70))
	} Powerstep01_1_SyncSel_t;

	/// Alarms conditions (ALARM_EN register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_ALARM_EN_OVERCURRENT        = ((uint8_t)0x01),
	    Powerstep01_1_ALARM_EN_THERMAL_SHUTDOWN   = ((uint8_t)0x02),
	    Powerstep01_1_ALARM_EN_THERMAL_WARNING    = ((uint8_t)0x04),
	    Powerstep01_1_ALARM_EN_UVLO               = ((uint8_t)0x08),
	    Powerstep01_1_ALARM_EN_ADC_UVLO           = ((uint8_t)0x10),
	    Powerstep01_1_ALARM_EN_STALL_DETECTION    = ((uint8_t)0x20),
	    Powerstep01_1_ALARM_EN_SW_TURN_ON         = ((uint8_t)0x40),
	    Powerstep01_1_ALARM_EN_WRONG_NPERF_CMD    = ((uint8_t)0x80)
	} Powerstep01_1_AlarmEn_t;


	/// masks for GATECFG1 register of PowerStep01
	typedef enum
	{
	    Powerstep01_1_GATECFG1_TCC         = ((uint16_t)0x001F),
	    Powerstep01_1_GATECFG1_IGATE       = ((uint16_t)0x00E0),
	    Powerstep01_1_GATECFG1_TBOOST      = ((uint16_t)0x0700),
	    Powerstep01_1_GATECFG1_WD_EN       = ((uint16_t)0x0800)
	} Powerstep01_1_GateCfg1Masks_t;

	/// Control current Time (field TCC of GATECFG1 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_TCC_125ns       = ((uint8_t)0x00),
	    Powerstep01_1_TCC_250ns       = ((uint8_t)0x01),
	    Powerstep01_1_TCC_375ns       = ((uint8_t)0x02),
	    Powerstep01_1_TCC_500ns       = ((uint8_t)0x03),
	    Powerstep01_1_TCC_625ns       = ((uint8_t)0x04),
	    Powerstep01_1_TCC_750ns       = ((uint8_t)0x05),
	    Powerstep01_1_TCC_875ns       = ((uint8_t)0x06),
	    Powerstep01_1_TCC_1000ns      = ((uint8_t)0x07),
	    Powerstep01_1_TCC_1125ns      = ((uint8_t)0x08),
	    Powerstep01_1_TCC_1250ns      = ((uint8_t)0x09),
	    Powerstep01_1_TCC_1375ns      = ((uint8_t)0x0A),
	    Powerstep01_1_TCC_1500ns      = ((uint8_t)0x0B),
	    Powerstep01_1_TCC_1625ns      = ((uint8_t)0x0C),
	    Powerstep01_1_TCC_1750ns      = ((uint8_t)0x0D),
	    Powerstep01_1_TCC_1875ns      = ((uint8_t)0x0E),
	    Powerstep01_1_TCC_2000ns      = ((uint8_t)0x0F),
	    Powerstep01_1_TCC_2125ns      = ((uint8_t)0x10),
	    Powerstep01_1_TCC_2250ns      = ((uint8_t)0x11),
	    Powerstep01_1_TCC_2375ns      = ((uint8_t)0x12),
	    Powerstep01_1_TCC_2500ns      = ((uint8_t)0x13),
	    Powerstep01_1_TCC_2625ns      = ((uint8_t)0x14),
	    Powerstep01_1_TCC_2750ns      = ((uint8_t)0x15),
	    Powerstep01_1_TCC_2875ns      = ((uint8_t)0x16),
	    Powerstep01_1_TCC_3000ns      = ((uint8_t)0x17),
	    Powerstep01_1_TCC_3125ns      = ((uint8_t)0x18),
	    Powerstep01_1_TCC_3250ns      = ((uint8_t)0x19),
	    Powerstep01_1_TCC_3375ns      = ((uint8_t)0x1A),
	    Powerstep01_1_TCC_3500ns      = ((uint8_t)0x1B),
	    Powerstep01_1_TCC_3625ns      = ((uint8_t)0x1C),
	    Powerstep01_1_TCC_3750ns      = ((uint8_t)0x1D),
	    Powerstep01_1_TCC_3750ns_bis  = ((uint8_t)0x1E),
	    Powerstep01_1_TCC_3750ns_ter  = ((uint8_t)0x1F)
	} Powerstep01_1_Tcc_t;

	/// Igate options (GATECFG1 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_IGATE_4mA     = (((uint8_t)0x00) << 5),
	    Powerstep01_1_IGATE_4mA_Bis = (((uint8_t)0x01) << 5),
	    Powerstep01_1_IGATE_8mA     = (((uint8_t)0x02) << 5),
	    Powerstep01_1_IGATE_16mA    = (((uint8_t)0x03) << 5),
	    Powerstep01_1_IGATE_24mA    = (((uint8_t)0x04) << 5),
	    Powerstep01_1_IGATE_32mA    = (((uint8_t)0x05) << 5),
	    Powerstep01_1_IGATE_64mA    = (((uint8_t)0x06) << 5),
	    Powerstep01_1_IGATE_96mA    = (((uint8_t)0x07) << 5),
	} Powerstep01_1_Igate_t;

	/// Turn off boost time (TBOOST field of GATECFG1 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_TBOOST_0ns                = (((uint8_t)0x00) << 8),
	    Powerstep01_1_TBOOST_62_5__83_3__125ns  = (((uint8_t)0x01) << 8),
	    Powerstep01_1_TBOOST_125ns              = (((uint8_t)0x02) << 8),
	    Powerstep01_1_TBOOST_250ns              = (((uint8_t)0x03) << 8),
	    Powerstep01_1_TBOOST_375ns              = (((uint8_t)0x04) << 8),
	    Powerstep01_1_TBOOST_500ns              = (((uint8_t)0x05) << 8),
	    Powerstep01_1_TBOOST_750ns              = (((uint8_t)0x06) << 8),
	    Powerstep01_1_TBOOST_1000ns             = (((uint8_t)0x07) << 8),
	} Powerstep01_1_Tboost_t;

	/// External clock watchdog (WD_EN field of GATECFG1 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_WD_EN_DISABLE   = ((uint16_t)0x0000),
	    Powerstep01_1_WD_EN_ENABLE    = ((uint16_t) ((0x1) << 11))
	} Powerstep01_1_WdEn_t;


	/// masks for GATECFG2 register of PowerStep01
	typedef enum
	{
	    Powerstep01_1_GATECFG2_TDT      = ((uint8_t)0x1F),
	    Powerstep01_1_GATECFG2_TBLANK   = ((uint8_t)0xE0)
	} Powerstep01_1_GateCfg2Masks_t;

	/// Blanking time (TBLANK field of GATECFG2 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_TBLANK_125ns    = (((uint8_t)0x00) << 5),
	    Powerstep01_1_TBLANK_250ns    = (((uint8_t)0x01) << 5),
	    Powerstep01_1_TBLANK_375ns    = (((uint8_t)0x02) << 5),
	    Powerstep01_1_TBLANK_500ns    = (((uint8_t)0x03) << 5),
	    Powerstep01_1_TBLANK_625ns    = (((uint8_t)0x04) << 5),
	    Powerstep01_1_TBLANK_750ns    = (((uint8_t)0x05) << 5),
	    Powerstep01_1_TBLANK_875ns    = (((uint8_t)0x06) << 5),
	    Powerstep01_1_TBLANK_1000ns   = (((uint8_t)0x07) << 5),
	} Powerstep01_1_TBlank_t;

	/// Dead time (TDT field of GATECFG2 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_TDT_125ns   = ((uint8_t)0x00),
	    Powerstep01_1_TDT_250ns   = ((uint8_t)0x01),
	    Powerstep01_1_TDT_375ns   = ((uint8_t)0x02),
	    Powerstep01_1_TDT_500ns   = ((uint8_t)0x03),
	    Powerstep01_1_TDT_625ns   = ((uint8_t)0x04),
	    Powerstep01_1_TDT_750ns   = ((uint8_t)0x05),
	    Powerstep01_1_TDT_875ns   = ((uint8_t)0x06),
	    Powerstep01_1_TDT_1000ns  = ((uint8_t)0x07),
	    Powerstep01_1_TDT_1125ns  = ((uint8_t)0x08),
	    Powerstep01_1_TDT_1250ns  = ((uint8_t)0x09),
	    Powerstep01_1_TDT_1375ns  = ((uint8_t)0x0A),
	    Powerstep01_1_TDT_1500ns  = ((uint8_t)0x0B),
	    Powerstep01_1_TDT_1625ns  = ((uint8_t)0x0C),
	    Powerstep01_1_TDT_1750ns  = ((uint8_t)0x0D),
	    Powerstep01_1_TDT_1875ns  = ((uint8_t)0x0E),
	    Powerstep01_1_TDT_2000ns  = ((uint8_t)0x0F),
	    Powerstep01_1_TDT_2125ns  = ((uint8_t)0x10),
	    Powerstep01_1_TDT_2250ns  = ((uint8_t)0x11),
	    Powerstep01_1_TDT_2375ns  = ((uint8_t)0x12),
	    Powerstep01_1_TDT_2500ns  = ((uint8_t)0x13),
	    Powerstep01_1_TDT_2625ns  = ((uint8_t)0x14),
	    Powerstep01_1_TDT_2750ns  = ((uint8_t)0x15),
	    Powerstep01_1_TDT_2875ns  = ((uint8_t)0x16),
	    Powerstep01_1_TDT_3000ns  = ((uint8_t)0x17),
	    Powerstep01_1_TDT_3125ns  = ((uint8_t)0x18),
	    Powerstep01_1_TDT_3250ns  = ((uint8_t)0x19),
	    Powerstep01_1_TDT_3375ns  = ((uint8_t)0x1A),
	    Powerstep01_1_TDT_3500ns  = ((uint8_t)0x1B),
	    Powerstep01_1_TDT_3625ns  = ((uint8_t)0x1C),
	    Powerstep01_1_TDT_3750ns  = ((uint8_t)0x1D),
	    Powerstep01_1_TDT_3875ns  = ((uint8_t)0x1E),
	    Powerstep01_1_TDT_4000ns  = ((uint8_t)0x1F)
	} Powerstep01_1_Tdt_t;

	/// Masks for CONFIG register of Powerstep01
	typedef enum
	{
	    Powerstep01_1_CONFIG_OSC_SEL      = ((uint16_t)0x0007),
	    Powerstep01_1_CONFIG_EXT_CLK      = ((uint16_t)0x0008),
	    Powerstep01_1_CONFIG_SW_MODE      = ((uint16_t)0x0010),
	    Powerstep01_1_CONFIG_OC_SD        = ((uint16_t)0x0080),
	    Powerstep01_1_CONFIG_UVLOVAL      = ((uint16_t)0x0100),
	    Powerstep01_1_CONFIG_VCCVAL       = ((uint16_t)0x0200),
	    // Masks specific for voltage mode
	    Powerstep01_1_CONFIG_EN_VSCOMP    = ((uint16_t)0x0020),
	    Powerstep01_1_CONFIG_F_PWM_DEC    = ((uint16_t)0x1C00),
	    Powerstep01_1_CONFIG_F_PWM_INT    = ((uint16_t)0xE000),
	    // Masks specific for current mode
	    Powerstep01_1_CONFIG_TSW          = ((uint16_t)0x7C00),
	    Powerstep01_1_CONFIG_PRED_EN      = ((uint16_t)0x8000)
	} Powerstep01_1_ConfigMasks_t;

	/// Masks for CONFIG register of Powerstep01  (specific for current mode)
#define Powerstep01_1_CONFIG_EN_TQREG (Powerstep01_1_CONFIG_EN_VSCOMP)

	/// Oscillator management (EXT_CLK and OSC_SEL fields of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_INT_16MHZ               = ((uint16_t)0x0000),
	    Powerstep01_1_CONFIG_INT_16MHZ_OSCOUT_2MHZ   = ((uint16_t)0x0008),
	    Powerstep01_1_CONFIG_INT_16MHZ_OSCOUT_4MHZ   = ((uint16_t)0x0009),
	    Powerstep01_1_CONFIG_INT_16MHZ_OSCOUT_8MHZ   = ((uint16_t)0x000A),
	    Powerstep01_1_CONFIG_INT_16MHZ_OSCOUT_16MHZ  = ((uint16_t)0x000B),
	    Powerstep01_1_CONFIG_EXT_8MHZ_XTAL_DRIVE     = ((uint16_t)0x0004),
	    Powerstep01_1_CONFIG_EXT_16MHZ_XTAL_DRIVE    = ((uint16_t)0x0005),
	    Powerstep01_1_CONFIG_EXT_24MHZ_XTAL_DRIVE    = ((uint16_t)0x0006),
	    Powerstep01_1_CONFIG_EXT_32MHZ_XTAL_DRIVE    = ((uint16_t)0x0007),
	    Powerstep01_1_CONFIG_EXT_8MHZ_OSCOUT_INVERT  = ((uint16_t)0x000C),
	    Powerstep01_1_CONFIG_EXT_16MHZ_OSCOUT_INVERT = ((uint16_t)0x000D),
	    Powerstep01_1_CONFIG_EXT_24MHZ_OSCOUT_INVERT = ((uint16_t)0x000E),
	    Powerstep01_1_CONFIG_EXT_32MHZ_OSCOUT_INVERT = ((uint16_t)0x000F)
	} Powerstep01_1_ConfigOscMgmt_t;

	/// Oscillator management (EXT_CLK and OSC_SEL fields of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_SW_HARD_STOP = ((uint16_t)0x0000),
	    Powerstep01_1_CONFIG_SW_USER      = ((uint16_t)0x0010)
	} Powerstep01_1_ConfigSwMode_t;

	/// Voltage supply compensation enabling for voltage mode (EN_VSCOMP field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_VS_COMP_DISABLE  = ((uint16_t)0x0000),
	    Powerstep01_1_CONFIG_VS_COMP_ENABLE   = ((uint16_t)0x0020)
	} Powerstep01_1_ConfigEnVscomp_t;

	/// External torque regulation enabling (EN_TQREG field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_TQ_REG_TVAL_USED = ((uint16_t)0x0000),
	    Powerstep01_1_CONFIG_TQ_REG_ADC_OUT   = ((uint16_t)0x0020)
	} Powerstep01_1_ConfigEnTqReg_t;

	/// Overcurrent shutdown (OC_SD field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_OC_SD_DISABLE  = ((uint16_t)0x0000),
	    Powerstep01_1_CONFIG_OC_SD_ENABLE   = ((uint16_t)0x0080)
	} Powerstep01_1_ConfigOcSd_t;

	/// UVLO thresholds (UVLOVAL field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_UVLOVAL_LOW      = ((uint16_t)0x0000),
	    Powerstep01_1_CONFIG_UVLOVAL_HIGH     = ((uint16_t)0x0100),
	} Powerstep01_1_ConfigUvLoVal_t;

	/// Vcc voltage  (VCCVAL field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_VCCVAL_7_5V    = ((uint16_t)0x0000),
	    Powerstep01_1_CONFIG_VCCVAL_15V     = ((uint16_t)0x0200)
	} Powerstep01_1_ConfigVccVal_t;

	/// PWM frequency division factor (F_PWM_INT field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_PWM_DIV_1    = (((uint16_t)0x00) << 13),
	    Powerstep01_1_CONFIG_PWM_DIV_2    = (((uint16_t)0x01) << 13),
	    Powerstep01_1_CONFIG_PWM_DIV_3    = (((uint16_t)0x02) << 13),
	    Powerstep01_1_CONFIG_PWM_DIV_4    = (((uint16_t)0x03) << 13),
	    Powerstep01_1_CONFIG_PWM_DIV_5    = (((uint16_t)0x04) << 13),
	    Powerstep01_1_CONFIG_PWM_DIV_6    = (((uint16_t)0x05) << 13),
	    Powerstep01_1_CONFIG_PWM_DIV_7    = (((uint16_t)0x06) << 13)
	} Powerstep01_1_ConfigFPwmInt_t;

	/// PWM frequency multiplication factor (F_PWM_DEC field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_PWM_MUL_0_625  = (((uint16_t)0x00) << 10),
	    Powerstep01_1_CONFIG_PWM_MUL_0_75   = (((uint16_t)0x01) << 10),
	    Powerstep01_1_CONFIG_PWM_MUL_0_875  = (((uint16_t)0x02) << 10),
	    Powerstep01_1_CONFIG_PWM_MUL_1      = (((uint16_t)0x03) << 10),
	    Powerstep01_1_CONFIG_PWM_MUL_1_25   = (((uint16_t)0x04) << 10),
	    Powerstep01_1_CONFIG_PWM_MUL_1_5    = (((uint16_t)0x05) << 10),
	    Powerstep01_1_CONFIG_PWM_MUL_1_75   = (((uint16_t)0x06) << 10),
	    Powerstep01_1_CONFIG_PWM_MUL_2      = (((uint16_t)0x07) << 10)
	} Powerstep01_1_ConfigFPwmDec_t;

	/// Switching period  (TSW field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_TSW_004us    = (((uint16_t)0x01) << 10),
	    Powerstep01_1_CONFIG_TSW_008us    = (((uint16_t)0x02) << 10),
	    Powerstep01_1_CONFIG_TSW_012us    = (((uint16_t)0x03) << 10),
	    Powerstep01_1_CONFIG_TSW_016us    = (((uint16_t)0x04) << 10),
	    Powerstep01_1_CONFIG_TSW_020us    = (((uint16_t)0x05) << 10),
	    Powerstep01_1_CONFIG_TSW_024us    = (((uint16_t)0x06) << 10),
	    Powerstep01_1_CONFIG_TSW_028us    = (((uint16_t)0x07) << 10),
	    Powerstep01_1_CONFIG_TSW_032us    = (((uint16_t)0x08) << 10),
	    Powerstep01_1_CONFIG_TSW_036us    = (((uint16_t)0x09) << 10),
	    Powerstep01_1_CONFIG_TSW_040us    = (((uint16_t)0x0A) << 10),
	    Powerstep01_1_CONFIG_TSW_044us    = (((uint16_t)0x0B) << 10),
	    Powerstep01_1_CONFIG_TSW_048us    = (((uint16_t)0x0C) << 10),
	    Powerstep01_1_CONFIG_TSW_052us    = (((uint16_t)0x0D) << 10),
	    Powerstep01_1_CONFIG_TSW_056us    = (((uint16_t)0x0E) << 10),
	    Powerstep01_1_CONFIG_TSW_060us    = (((uint16_t)0x0F) << 10),
	    Powerstep01_1_CONFIG_TSW_064us    = (((uint16_t)0x10) << 10),
	    Powerstep01_1_CONFIG_TSW_068us    = (((uint16_t)0x11) << 10),
	    Powerstep01_1_CONFIG_TSW_072us    = (((uint16_t)0x12) << 10),
	    Powerstep01_1_CONFIG_TSW_076us    = (((uint16_t)0x13) << 10),
	    Powerstep01_1_CONFIG_TSW_080us    = (((uint16_t)0x14) << 10),
	    Powerstep01_1_CONFIG_TSW_084us    = (((uint16_t)0x15) << 10),
	    Powerstep01_1_CONFIG_TSW_088us    = (((uint16_t)0x16) << 10),
	    Powerstep01_1_CONFIG_TSW_092us    = (((uint16_t)0x17) << 10),
	    Powerstep01_1_CONFIG_TSW_096us    = (((uint16_t)0x18) << 10),
	    Powerstep01_1_CONFIG_TSW_100us    = (((uint16_t)0x19) << 10),
	    Powerstep01_1_CONFIG_TSW_104us    = (((uint16_t)0x1A) << 10),
	    Powerstep01_1_CONFIG_TSW_108us    = (((uint16_t)0x1B) << 10),
	    Powerstep01_1_CONFIG_TSW_112us    = (((uint16_t)0x1C) << 10),
	    Powerstep01_1_CONFIG_TSW_116us    = (((uint16_t)0x1D) << 10),
	    Powerstep01_1_CONFIG_TSW_120us    = (((uint16_t)0x1E) << 10),
	    Powerstep01_1_CONFIG_TSW_124us    = (((uint16_t)0x1F) << 10)
	} Powerstep01_1_ConfigTsw_t;

	/// Voltage supply compensation enabling for current mode(EN_PRED field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_1_CONFIG_PRED_DISABLE = ((uint16_t)0x0000),
	    Powerstep01_1_CONFIG_PRED_ENABLE  = ((uint16_t)0x8000)
	} Powerstep01_1_ConfigPredEn_t;

	/// Bit mask for STATUS Register of PowerStep01?
	typedef enum
	{
	    Powerstep01_1_STATUS_HIZ          = (((uint16_t)0x0001)),
	    Powerstep01_1_STATUS_BUSY         = (((uint16_t)0x0002)),
	    Powerstep01_1_STATUS_SW_F         = (((uint16_t)0x0004)),
	    Powerstep01_1_STATUS_SW_EVN       = (((uint16_t)0x0008)),
	    Powerstep01_1_STATUS_DIR          = (((uint16_t)0x0010)),
	    Powerstep01_1_STATUS_MOT_STATUS   = (((uint16_t)0x0060)),
	    Powerstep01_1_STATUS_CMD_ERROR    = (((uint16_t)0x0080)),
	    Powerstep01_1_STATUS_STCK_MOD     = (((uint16_t)0x0100)),
	    Powerstep01_1_STATUS_UVLO         = (((uint16_t)0x0200)),
	    Powerstep01_1_STATUS_UVLO_ADC     = (((uint16_t)0x0400)),
	    Powerstep01_1_STATUS_TH_STATUS    = (((uint16_t)0x1800)),
	    Powerstep01_1_STATUS_OCD          = (((uint16_t)0x2000)),
	    Powerstep01_1_STATUS_STALL_A      = (((uint16_t)0x4000)),
	    Powerstep01_1_STATUS_STALL_B      = (((uint16_t)0x8000))
	} Powerstep01_1_StatusMasks_t;

	/// Motor state (MOT_STATUS filed of STATUS register of PowerStep01)
	typedef enum
	{
	    Powerstep01_1_STATUS_MOT_STATUS_STOPPED       = (((uint16_t)0x0000) << 5),
	    Powerstep01_1_STATUS_MOT_STATUS_ACCELERATION  = (((uint16_t)0x0001) << 5),
	    Powerstep01_1_STATUS_MOT_STATUS_DECELERATION  = (((uint16_t)0x0002) << 5),
	    Powerstep01_1_STATUS_MOT_STATUS_CONST_SPD     = (((uint16_t)0x0003) << 5)
	} Powerstep01_1_Status_t;

	/// Powerstep01 internal register addresses（Powerstep01内部寄存器地址）
	typedef enum
	{
	    Powerstep01_1_ABS_POS     = ((uint8_t)0x01),
	    Powerstep01_1_EL_POS      = ((uint8_t)0x02),
	    Powerstep01_1_MARK        = ((uint8_t)0x03),
	    Powerstep01_1_SPEED       = ((uint8_t)0x04),
	    Powerstep01_1_ACC         = ((uint8_t)0x05),
	    Powerstep01_1_DEC         = ((uint8_t)0x06),
	    Powerstep01_1_MAX_SPEED   = ((uint8_t)0x07),
	    Powerstep01_1_MIN_SPEED   = ((uint8_t)0x08),
	    Powerstep01_1_FS_SPD      = ((uint8_t)0x15),
	    Powerstep01_1_KVAL_HOLD   = ((uint8_t)0x09),
	    Powerstep01_1_KVAL_RUN    = ((uint8_t)0x0A),
	    Powerstep01_1_KVAL_ACC    = ((uint8_t)0x0B),
	    Powerstep01_1_KVAL_DEC    = ((uint8_t)0x0C),
	    Powerstep01_1_INT_SPD     = ((uint8_t)0x0D),
	    Powerstep01_1_ST_SLP      = ((uint8_t)0x0E),
	    Powerstep01_1_FN_SLP_ACC  = ((uint8_t)0x0F),
	    Powerstep01_1_FN_SLP_DEC  = ((uint8_t)0x10),
	    Powerstep01_1_K_THERM     = ((uint8_t)0x11),
	    Powerstep01_1_ADC_OUT     = ((uint8_t)0x12),
	    Powerstep01_1_OCD_TH      = ((uint8_t)0x13),
	    Powerstep01_1_STALL_TH    = ((uint8_t)0x14),
	    Powerstep01_1_STEP_MODE   = ((uint8_t)0x16),
	    Powerstep01_1_ALARM_EN    = ((uint8_t)0x17),
	    Powerstep01_1_GATECFG1    = ((uint8_t)0x18),
	    Powerstep01_1_GATECFG2    = ((uint8_t)0x19),
	    Powerstep01_1_CONFIG      = ((uint8_t)0x1A),
	    Powerstep01_1_STATUS      = ((uint8_t)0x1B)
	} Powerstep01_1_Registers_t;

	/// Powerstep01 address of register TVAL_HOLD (Current mode only)
#define   Powerstep01_1_TVAL_HOLD  (Powerstep01_1_KVAL_HOLD )
	/// Powerstep01 address of register TVAL_RUN (Current mode only)
#define   Powerstep01_1_TVAL_RUN   (Powerstep01_1_KVAL_RUN)
	/// Powerstep01 address of register TVAL_HOLD (Current mode only)
#define   Powerstep01_1_TVAL_ACC   (Powerstep01_1_KVAL_ACC)
	/// Powerstep01 address of register TVAL_DEC (Current mode only)
#define   Powerstep01_1_TVAL_DEC   (Powerstep01_1_KVAL_DEC)
	/// Powerstep01 address of register T_FAST  (Current mode only)
#define   Powerstep01_1_T_FAST     (Powerstep01_1_ST_SLP)
	/// Powerstep01 address of register TON_MIN  (Current mode only)
#define   Powerstep01_1_TON_MIN    (Powerstep01_1_FN_SLP_ACC)
	/// Powerstep01 address of register TOFF_MIN (Current mode only)
#define   Powerstep01_1_TOFF_MIN   (Powerstep01_1_FN_SLP_DEC)



	/// Powerstep01 application commands
	///Powerstep01 指令



	typedef enum
	{
	    Powerstep01_1_NOP               = ((uint8_t)0x00),
	    Powerstep01_1_SET_PARAM         = ((uint8_t)0x00),
	    Powerstep01_1_GET_PARAM         = ((uint8_t)0x20),
	    Powerstep01_1_RUN               = ((uint8_t)0x50),
	    Powerstep01_1_STEP_CLOCK        = ((uint8_t)0x58),
	    Powerstep01_1_MOVE              = ((uint8_t)0x40),
	    Powerstep01_1_GO_TO             = ((uint8_t)0x60),
	    Powerstep01_1_GO_TO_DIR         = ((uint8_t)0x68),
	    Powerstep01_1_GO_UNTIL          = ((uint8_t)0x82),
	    Powerstep01_1_GO_UNTIL_ACT_CPY  = ((uint8_t)0x8A),
	    Powerstep01_1_RELEASE_SW        = ((uint8_t)0x92),
	    Powerstep01_1_GO_HOME           = ((uint8_t)0x70),
	    Powerstep01_1_GO_MARK           = ((uint8_t)0x78),
	    Powerstep01_1_RESET_POS         = ((uint8_t)0xD8),
	    Powerstep01_1_RESET_DEVICE      = ((uint8_t)0xC0),
	    Powerstep01_1_SOFT_STOP         = ((uint8_t)0xB0),
	    Powerstep01_1_HARD_STOP         = ((uint8_t)0xB8),
	    Powerstep01_1_SOFT_HIZ          = ((uint8_t)0xA0),
	    Powerstep01_1_HARD_HIZ          = ((uint8_t)0xA8),
	    Powerstep01_1_GET_STATUS        = ((uint8_t)0xD0),
	    Powerstep01_1_RESERVED_CMD1     = ((uint8_t)0xEB),
	    Powerstep01_1_RESERVED_CMD2     = ((uint8_t)0xF8)
	} Powerstep01_1_Commands_t;






	//第二路
	typedef enum
	{
	    Powerstep01_2_ABS_POS_VALUE_MASK        = ((uint32_t) 0x003FFFFF),
	    Powerstep01_2_ABS_POS_SIGN_BIT_MASK     = ((uint32_t) 0x00200000)
	} Powerstep01_2_AbsPosMasks_t;

	/// masks for EL_POS register of PowerStep01
	typedef enum
	{
	    Powerstep01_2_ELPOS_STEP_MASK       = ((uint8_t)0xC0),
	    Powerstep01_2_ELPOS_MICROSTEP_MASK  = ((uint8_t)0x3F)
	} Powerstep01_2_ElPosMasks_t;

	/// masks for MIN_SPEED register of PowerStep01
	typedef enum
	{
	    Powerstep01_2_LSPD_OPT        = ((uint16_t) ((0x1) << 12)),
	    Powerstep01_2_MIN_SPEED_MASK  = ((uint16_t)0x0FFF)
	} Powerstep01_2_MinSpeedMasks_t;

	/// Low speed optimization (MIN_SPEED register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_LSPD_OPT_OFF    = ((uint16_t)0x0000),
	    Powerstep01_2_LSPD_OPT_ON     = ((uint16_t)Powerstep01_2_LSPD_OPT)
	} Powerstep01_2_LspdOpt_t;

	/// masks for FS_SPD register of PowerStep01
	typedef enum
	{
	    Powerstep01_2_BOOST_MODE   = ((uint16_t) ((0x1) << 10)),
	    Powerstep01_2_FS_SPD_MASK  = ((uint16_t)0x03FF)
	} Powerstep01_2_FsSpdMasks_t;

	/// Full step boost (FS_SPD register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_BOOST_MODE_OFF    = ((uint16_t)0x0000),
	    Powerstep01_2_BOOST_MODE_ON     = ((uint16_t)Powerstep01_2_BOOST_MODE)
	} Powerstep01_2_BoostMode_t;

	/// Maximum fall step times (T_FAST register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_FAST_STEP_2us     = ((uint8_t)0x00),
	    Powerstep01_2_FAST_STEP_4us     = ((uint8_t)0x01),
	    Powerstep01_2_FAST_STEP_6us     = ((uint8_t)0x02),
	    Powerstep01_2_FAST_STEP_8us     = ((uint8_t)0x03),
	    Powerstep01_2_FAST_STEP_10us    = ((uint8_t)0x04),
	    Powerstep01_2_FAST_STEP_12us    = ((uint8_t)0x05),
	    Powerstep01_2_FAST_STEP_14us    = ((uint8_t)0x06),
	    Powerstep01_2_FAST_STEP_16us    = ((uint8_t)0x07),
	    Powerstep01_2_FAST_STEP_18us    = ((uint8_t)0x08),
	    Powerstep01_2_FAST_STEP_20us    = ((uint8_t)0x09),
	    Powerstep01_2_FAST_STEP_22us    = ((uint8_t)0x0A),
	    Powerstep01_2_FAST_STEP_24s     = ((uint8_t)0x0B),
	    Powerstep01_2_FAST_STEP_26us    = ((uint8_t)0x0C),
	    Powerstep01_2_FAST_STEP_28us    = ((uint8_t)0x0D),
	    Powerstep01_2_FAST_STEP_30us    = ((uint8_t)0x0E),
	    Powerstep01_2_FAST_STEP_32us    = ((uint8_t)0x0F)
	} Powerstep01_2_FastStep_t;

	/// Maximum fast decay times (T_FAST register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_TOFF_FAST_2us     = (((uint8_t)0x00) << 4),
	    Powerstep01_2_TOFF_FAST_4us     = (((uint8_t)0x01) << 4),
	    Powerstep01_2_TOFF_FAST_6us     = (((uint8_t)0x02) << 4),
	    Powerstep01_2_TOFF_FAST_8us     = (((uint8_t)0x03) << 4),
	    Powerstep01_2_TOFF_FAST_10us    = (((uint8_t)0x04) << 4),
	    Powerstep01_2_TOFF_FAST_12us    = (((uint8_t)0x05) << 4),
	    Powerstep01_2_TOFF_FAST_14us    = (((uint8_t)0x06) << 4),
	    Powerstep01_2_TOFF_FAST_16us    = (((uint8_t)0x07) << 4),
	    Powerstep01_2_TOFF_FAST_18us    = (((uint8_t)0x08) << 4),
	    Powerstep01_2_TOFF_FAST_20us    = (((uint8_t)0x09) << 4),
	    Powerstep01_2_TOFF_FAST_22us    = (((uint8_t)0x0A) << 4),
	    Powerstep01_2_TOFF_FAST_24us    = (((uint8_t)0x0B) << 4),
	    Powerstep01_2_TOFF_FAST_26us    = (((uint8_t)0x0C) << 4),
	    Powerstep01_2_TOFF_FAST_28us    = (((uint8_t)0x0D) << 4),
	    Powerstep01_2_TOFF_FAST_30us    = (((uint8_t)0x0E) << 4),
	    Powerstep01_2_TOFF_FAST_32us    = (((uint8_t)0x0F) << 4)
	} Powerstep01_2_ToffFast_t;

	/// Overcurrent threshold options (OCD register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_OCD_TH_31_25mV    = ((uint8_t)0x00),
	    Powerstep01_2_OCD_TH_62_5mV     = ((uint8_t)0x01),
	    Powerstep01_2_OCD_TH_93_75mV    = ((uint8_t)0x02),
	    Powerstep01_2_OCD_TH_125mV      = ((uint8_t)0x03),
	    Powerstep01_2_OCD_TH_156_25mV   = ((uint8_t)0x04),
	    Powerstep01_2_OCD_TH_187_50mV   = ((uint8_t)0x05),
	    Powerstep01_2_OCD_TH_218_75mV   = ((uint8_t)0x06),
	    Powerstep01_2_OCD_TH_250mV      = ((uint8_t)0x07),
	    Powerstep01_2_OCD_TH_281_25mV   = ((uint8_t)0x08),
	    Powerstep01_2_OCD_TH_312_5mV    = ((uint8_t)0x09),
	    Powerstep01_2_OCD_TH_343_75mV   = ((uint8_t)0x0A),
	    Powerstep01_2_OCD_TH_375mV      = ((uint8_t)0x0B),
	    Powerstep01_2_OCD_TH_406_25mV   = ((uint8_t)0x0C),
	    Powerstep01_2_OCD_TH_437_5mV    = ((uint8_t)0x0D),
	    Powerstep01_2_OCD_TH_468_75mV   = ((uint8_t)0x0E),
	    Powerstep01_2_OCD_TH_500mV      = ((uint8_t)0x0F),
	    Powerstep01_2_OCD_TH_531_25mV   = ((uint8_t)0x10),
	    Powerstep01_2_OCD_TH_562_5mV    = ((uint8_t)0x11),
	    Powerstep01_2_OCD_TH_593_75mV   = ((uint8_t)0x12),
	    Powerstep01_2_OCD_TH_625mV      = ((uint8_t)0x13),
	    Powerstep01_2_OCD_TH_656_25mV   = ((uint8_t)0x14),
	    Powerstep01_2_OCD_TH_687_5mV    = ((uint8_t)0x15),
	    Powerstep01_2_OCD_TH_718_75mV   = ((uint8_t)0x16),
	    Powerstep01_2_OCD_TH_750mV      = ((uint8_t)0x17),
	    Powerstep01_2_OCD_TH_781_25mV   = ((uint8_t)0x18),
	    Powerstep01_2_OCD_TH_812_5mV    = ((uint8_t)0x19),
	    Powerstep01_2_OCD_TH_843_75mV   = ((uint8_t)0x1A),
	    Powerstep01_2_OCD_TH_875mV      = ((uint8_t)0x1B),
	    Powerstep01_2_OCD_TH_906_25mV   = ((uint8_t)0x1C),
	    Powerstep01_2_OCD_TH_937_75mV   = ((uint8_t)0x1D),
	    Powerstep01_2_OCD_TH_968_75mV   = ((uint8_t)0x1E),
	    Powerstep01_2_OCD_TH_1V         = ((uint8_t)0x1F)
	} Powerstep01_2_OcdTh_t;

	/// masks for STEP_MODE register of PowerStep01
	typedef enum
	{
	    Powerstep01_2_STEP_MODE_STEP_SEL    = ((uint8_t)0x07),
	    Powerstep01_2_STEP_MODE_CM_VM       = ((uint8_t)0x08),
	    Powerstep01_2_STEP_MODE_SYNC_SEL    = ((uint8_t)0x70),
	    Powerstep01_2_STEP_MODE_SYNC_EN     = ((uint8_t)0x80)
	} Powerstep01_2_StepModeMasks_t;

	/// Voltage or Current mode selection (CM_VM field of STEP_MODE register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_CM_VM_VOLTAGE    = ((uint8_t)0x00),
	    Powerstep01_2_CM_VM_CURRENT    = ((uint8_t)0x08)
	} Powerstep01_2_CmVm_t;

	/// Stepping options (field STEP_SEL of STEP_MODE register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_STEP_SEL_1      = ((uint8_t)0x00),
	    Powerstep01_2_STEP_SEL_1_2    = ((uint8_t)0x01),
	    Powerstep01_2_STEP_SEL_1_4    = ((uint8_t)0x02),
	    Powerstep01_2_STEP_SEL_1_8    = ((uint8_t)0x03),
	    Powerstep01_2_STEP_SEL_1_16   = ((uint8_t)0x04),
	    Powerstep01_2_STEP_SEL_1_32   = ((uint8_t)0x05),
	    Powerstep01_2_STEP_SEL_1_64   = ((uint8_t)0x06),
	    Powerstep01_2_STEP_SEL_1_128  = ((uint8_t)0x07)
	} Powerstep01_2_StepSel_t;

	/// Powerstep01 Sync Output frequency enabling bitw
#define Powerstep01_2_SYNC_EN   ((0x1) << 7)

	/// SYNC_SEL options (STEP_MODE register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_SYNC_SEL_DISABLED   = ((uint8_t)0x00),
	    Powerstep01_2_SYNC_SEL_1_2        = ((uint8_t)(Powerstep01_2_SYNC_EN | 0x00)),
	    Powerstep01_2_SYNC_SEL_1          = ((uint8_t)(Powerstep01_2_SYNC_EN | 0x10)),
	    Powerstep01_2_SYNC_SEL_2          = ((uint8_t)(Powerstep01_2_SYNC_EN | 0x20)),
	    Powerstep01_2_SYNC_SEL_4          = ((uint8_t)(Powerstep01_2_SYNC_EN | 0x30)),
	    Powerstep01_2_SYNC_SEL_8          = ((uint8_t)(Powerstep01_2_SYNC_EN | 0x40)),
	    Powerstep01_2_SYNC_SEL_16         = ((uint8_t)(Powerstep01_2_SYNC_EN | 0x50)),
	    Powerstep01_2_SYNC_SEL_32         = ((uint8_t)(Powerstep01_2_SYNC_EN | 0x60)),
	    Powerstep01_2_SYNC_SEL_64         = ((uint8_t)(Powerstep01_2_SYNC_EN | 0x70))
	} Powerstep01_2_SyncSel_t;

	/// Alarms conditions (ALARM_EN register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_ALARM_EN_OVERCURRENT        = ((uint8_t)0x01),
	    Powerstep01_2_ALARM_EN_THERMAL_SHUTDOWN   = ((uint8_t)0x02),
	    Powerstep01_2_ALARM_EN_THERMAL_WARNING    = ((uint8_t)0x04),
	    Powerstep01_2_ALARM_EN_UVLO               = ((uint8_t)0x08),
	    Powerstep01_2_ALARM_EN_ADC_UVLO           = ((uint8_t)0x10),
	    Powerstep01_2_ALARM_EN_STALL_DETECTION    = ((uint8_t)0x20),
	    Powerstep01_2_ALARM_EN_SW_TURN_ON         = ((uint8_t)0x40),
	    Powerstep01_2_ALARM_EN_WRONG_NPERF_CMD    = ((uint8_t)0x80)
	} Powerstep01_2_AlarmEn_t;


	/// masks for GATECFG1 register of PowerStep01
	typedef enum
	{
	    Powerstep01_2_GATECFG1_TCC         = ((uint16_t)0x001F),
	    Powerstep01_2_GATECFG1_IGATE       = ((uint16_t)0x00E0),
	    Powerstep01_2_GATECFG1_TBOOST      = ((uint16_t)0x0700),
	    Powerstep01_2_GATECFG1_WD_EN       = ((uint16_t)0x0800)
	} Powerstep01_2_GateCfg1Masks_t;

	/// Control current Time (field TCC of GATECFG1 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_TCC_125ns       = ((uint8_t)0x00),
	    Powerstep01_2_TCC_250ns       = ((uint8_t)0x01),
	    Powerstep01_2_TCC_375ns       = ((uint8_t)0x02),
	    Powerstep01_2_TCC_500ns       = ((uint8_t)0x03),
	    Powerstep01_2_TCC_625ns       = ((uint8_t)0x04),
	    Powerstep01_2_TCC_750ns       = ((uint8_t)0x05),
	    Powerstep01_2_TCC_875ns       = ((uint8_t)0x06),
	    Powerstep01_2_TCC_1000ns      = ((uint8_t)0x07),
	    Powerstep01_2_TCC_1125ns      = ((uint8_t)0x08),
	    Powerstep01_2_TCC_1250ns      = ((uint8_t)0x09),
	    Powerstep01_2_TCC_1375ns      = ((uint8_t)0x0A),
	    Powerstep01_2_TCC_1500ns      = ((uint8_t)0x0B),
	    Powerstep01_2_TCC_1625ns      = ((uint8_t)0x0C),
	    Powerstep01_2_TCC_1750ns      = ((uint8_t)0x0D),
	    Powerstep01_2_TCC_1875ns      = ((uint8_t)0x0E),
	    Powerstep01_2_TCC_2000ns      = ((uint8_t)0x0F),
	    Powerstep01_2_TCC_2125ns      = ((uint8_t)0x10),
	    Powerstep01_2_TCC_2250ns      = ((uint8_t)0x11),
	    Powerstep01_2_TCC_2375ns      = ((uint8_t)0x12),
	    Powerstep01_2_TCC_2500ns      = ((uint8_t)0x13),
	    Powerstep01_2_TCC_2625ns      = ((uint8_t)0x14),
	    Powerstep01_2_TCC_2750ns      = ((uint8_t)0x15),
	    Powerstep01_2_TCC_2875ns      = ((uint8_t)0x16),
	    Powerstep01_2_TCC_3000ns      = ((uint8_t)0x17),
	    Powerstep01_2_TCC_3125ns      = ((uint8_t)0x18),
	    Powerstep01_2_TCC_3250ns      = ((uint8_t)0x19),
	    Powerstep01_2_TCC_3375ns      = ((uint8_t)0x1A),
	    Powerstep01_2_TCC_3500ns      = ((uint8_t)0x1B),
	    Powerstep01_2_TCC_3625ns      = ((uint8_t)0x1C),
	    Powerstep01_2_TCC_3750ns      = ((uint8_t)0x1D),
	    Powerstep01_2_TCC_3750ns_bis  = ((uint8_t)0x1E),
	    Powerstep01_2_TCC_3750ns_ter  = ((uint8_t)0x1F)
	} Powerstep01_2_Tcc_t;

	/// Igate options (GATECFG1 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_IGATE_4mA     = (((uint8_t)0x00) << 5),
	    Powerstep01_2_IGATE_4mA_Bis = (((uint8_t)0x01) << 5),
	    Powerstep01_2_IGATE_8mA     = (((uint8_t)0x02) << 5),
	    Powerstep01_2_IGATE_16mA    = (((uint8_t)0x03) << 5),
	    Powerstep01_2_IGATE_24mA    = (((uint8_t)0x04) << 5),
	    Powerstep01_2_IGATE_32mA    = (((uint8_t)0x05) << 5),
	    Powerstep01_2_IGATE_64mA    = (((uint8_t)0x06) << 5),
	    Powerstep01_2_IGATE_96mA    = (((uint8_t)0x07) << 5),
	} Powerstep01_2_Igate_t;

	/// Turn off boost time (TBOOST field of GATECFG1 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_TBOOST_0ns                = (((uint8_t)0x00) << 8),
	    Powerstep01_2_TBOOST_62_5__83_3__125ns  = (((uint8_t)0x01) << 8),
	    Powerstep01_2_TBOOST_125ns              = (((uint8_t)0x02) << 8),
	    Powerstep01_2_TBOOST_250ns              = (((uint8_t)0x03) << 8),
	    Powerstep01_2_TBOOST_375ns              = (((uint8_t)0x04) << 8),
	    Powerstep01_2_TBOOST_500ns              = (((uint8_t)0x05) << 8),
	    Powerstep01_2_TBOOST_750ns              = (((uint8_t)0x06) << 8),
	    Powerstep01_2_TBOOST_1000ns             = (((uint8_t)0x07) << 8),
	} Powerstep01_2_Tboost_t;

	/// External clock watchdog (WD_EN field of GATECFG1 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_WD_EN_DISABLE   = ((uint16_t)0x0000),
	    Powerstep01_2_WD_EN_ENABLE    = ((uint16_t) ((0x1) << 11))
	} Powerstep01_2_WdEn_t;


	/// masks for GATECFG2 register of PowerStep01
	typedef enum
	{
	    Powerstep01_2_GATECFG2_TDT      = ((uint8_t)0x1F),
	    Powerstep01_2_GATECFG2_TBLANK   = ((uint8_t)0xE0)
	} Powerstep01_2_GateCfg2Masks_t;

	/// Blanking time (TBLANK field of GATECFG2 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_TBLANK_125ns    = (((uint8_t)0x00) << 5),
	    Powerstep01_2_TBLANK_250ns    = (((uint8_t)0x01) << 5),
	    Powerstep01_2_TBLANK_375ns    = (((uint8_t)0x02) << 5),
	    Powerstep01_2_TBLANK_500ns    = (((uint8_t)0x03) << 5),
	    Powerstep01_2_TBLANK_625ns    = (((uint8_t)0x04) << 5),
	    Powerstep01_2_TBLANK_750ns    = (((uint8_t)0x05) << 5),
	    Powerstep01_2_TBLANK_875ns    = (((uint8_t)0x06) << 5),
	    Powerstep01_2_TBLANK_1000ns   = (((uint8_t)0x07) << 5),
	} Powerstep01_2_TBlank_t;

	/// Dead time (TDT field of GATECFG2 register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_TDT_125ns   = ((uint8_t)0x00),
	    Powerstep01_2_TDT_250ns   = ((uint8_t)0x01),
	    Powerstep01_2_TDT_375ns   = ((uint8_t)0x02),
	    Powerstep01_2_TDT_500ns   = ((uint8_t)0x03),
	    Powerstep01_2_TDT_625ns   = ((uint8_t)0x04),
	    Powerstep01_2_TDT_750ns   = ((uint8_t)0x05),
	    Powerstep01_2_TDT_875ns   = ((uint8_t)0x06),
	    Powerstep01_2_TDT_1000ns  = ((uint8_t)0x07),
	    Powerstep01_2_TDT_1125ns  = ((uint8_t)0x08),
	    Powerstep01_2_TDT_1250ns  = ((uint8_t)0x09),
	    Powerstep01_2_TDT_1375ns  = ((uint8_t)0x0A),
	    Powerstep01_2_TDT_1500ns  = ((uint8_t)0x0B),
	    Powerstep01_2_TDT_1625ns  = ((uint8_t)0x0C),
	    Powerstep01_2_TDT_1750ns  = ((uint8_t)0x0D),
	    Powerstep01_2_TDT_1875ns  = ((uint8_t)0x0E),
	    Powerstep01_2_TDT_2000ns  = ((uint8_t)0x0F),
	    Powerstep01_2_TDT_2125ns  = ((uint8_t)0x10),
	    Powerstep01_2_TDT_2250ns  = ((uint8_t)0x11),
	    Powerstep01_2_TDT_2375ns  = ((uint8_t)0x12),
	    Powerstep01_2_TDT_2500ns  = ((uint8_t)0x13),
	    Powerstep01_2_TDT_2625ns  = ((uint8_t)0x14),
	    Powerstep01_2_TDT_2750ns  = ((uint8_t)0x15),
	    Powerstep01_2_TDT_2875ns  = ((uint8_t)0x16),
	    Powerstep01_2_TDT_3000ns  = ((uint8_t)0x17),
	    Powerstep01_2_TDT_3125ns  = ((uint8_t)0x18),
	    Powerstep01_2_TDT_3250ns  = ((uint8_t)0x19),
	    Powerstep01_2_TDT_3375ns  = ((uint8_t)0x1A),
	    Powerstep01_2_TDT_3500ns  = ((uint8_t)0x1B),
	    Powerstep01_2_TDT_3625ns  = ((uint8_t)0x1C),
	    Powerstep01_2_TDT_3750ns  = ((uint8_t)0x1D),
	    Powerstep01_2_TDT_3875ns  = ((uint8_t)0x1E),
	    Powerstep01_2_TDT_4000ns  = ((uint8_t)0x1F)
	} Powerstep01_2_Tdt_t;

	/// Masks for CONFIG register of Powerstep01
	typedef enum
	{
	    Powerstep01_2_CONFIG_OSC_SEL      = ((uint16_t)0x0007),
	    Powerstep01_2_CONFIG_EXT_CLK      = ((uint16_t)0x0008),
	    Powerstep01_2_CONFIG_SW_MODE      = ((uint16_t)0x0010),
	    Powerstep01_2_CONFIG_OC_SD        = ((uint16_t)0x0080),
	    Powerstep01_2_CONFIG_UVLOVAL      = ((uint16_t)0x0100),
	    Powerstep01_2_CONFIG_VCCVAL       = ((uint16_t)0x0200),
	    // Masks specific for voltage mode
	    Powerstep01_2_CONFIG_EN_VSCOMP    = ((uint16_t)0x0020),
	    Powerstep01_2_CONFIG_F_PWM_DEC    = ((uint16_t)0x1C00),
	    Powerstep01_2_CONFIG_F_PWM_INT    = ((uint16_t)0xE000),
	    // Masks specific for current mode
	    Powerstep01_2_CONFIG_TSW          = ((uint16_t)0x7C00),
	    Powerstep01_2_CONFIG_PRED_EN      = ((uint16_t)0x8000)
	} Powerstep01_2_ConfigMasks_t;

	/// Masks for CONFIG register of Powerstep01  (specific for current mode)
#define Powerstep01_2_CONFIG_EN_TQREG (Powerstep01_2_CONFIG_EN_VSCOMP)

	/// Oscillator management (EXT_CLK and OSC_SEL fields of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_INT_16MHZ               = ((uint16_t)0x0000),
	    Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_2MHZ   = ((uint16_t)0x0008),
	    Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_4MHZ   = ((uint16_t)0x0009),
	    Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_8MHZ   = ((uint16_t)0x000A),
	    Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_16MHZ  = ((uint16_t)0x000B),
	    Powerstep01_2_CONFIG_EXT_8MHZ_XTAL_DRIVE     = ((uint16_t)0x0004),
	    Powerstep01_2_CONFIG_EXT_16MHZ_XTAL_DRIVE    = ((uint16_t)0x0005),
	    Powerstep01_2_CONFIG_EXT_24MHZ_XTAL_DRIVE    = ((uint16_t)0x0006),
	    Powerstep01_2_CONFIG_EXT_32MHZ_XTAL_DRIVE    = ((uint16_t)0x0007),
	    Powerstep01_2_CONFIG_EXT_8MHZ_OSCOUT_INVERT  = ((uint16_t)0x000C),
	    Powerstep01_2_CONFIG_EXT_16MHZ_OSCOUT_INVERT = ((uint16_t)0x000D),
	    Powerstep01_2_CONFIG_EXT_24MHZ_OSCOUT_INVERT = ((uint16_t)0x000E),
	    Powerstep01_2_CONFIG_EXT_32MHZ_OSCOUT_INVERT = ((uint16_t)0x000F)
	} Powerstep01_2_ConfigOscMgmt_t;

	/// Oscillator management (EXT_CLK and OSC_SEL fields of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_SW_HARD_STOP = ((uint16_t)0x0000),
	    Powerstep01_2_CONFIG_SW_USER      = ((uint16_t)0x0010)
	} Powerstep01_2_ConfigSwMode_t;

	/// Voltage supply compensation enabling for voltage mode (EN_VSCOMP field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_VS_COMP_DISABLE  = ((uint16_t)0x0000),
	    Powerstep01_2_CONFIG_VS_COMP_ENABLE   = ((uint16_t)0x0020)
	} Powerstep01_2_ConfigEnVscomp_t;

	/// External torque regulation enabling (EN_TQREG field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_TQ_REG_TVAL_USED = ((uint16_t)0x0000),
	    Powerstep01_2_CONFIG_TQ_REG_ADC_OUT   = ((uint16_t)0x0020)
	} Powerstep01_2_ConfigEnTqReg_t;

	/// Overcurrent shutdown (OC_SD field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_OC_SD_DISABLE  = ((uint16_t)0x0000),
	    Powerstep01_2_CONFIG_OC_SD_ENABLE   = ((uint16_t)0x0080)
	} Powerstep01_2_ConfigOcSd_t;

	/// UVLO thresholds (UVLOVAL field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_UVLOVAL_LOW      = ((uint16_t)0x0000),
	    Powerstep01_2_CONFIG_UVLOVAL_HIGH     = ((uint16_t)0x0100),
	} Powerstep01_2_ConfigUvLoVal_t;

	/// Vcc voltage  (VCCVAL field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_VCCVAL_7_5V    = ((uint16_t)0x0000),
	    Powerstep01_2_CONFIG_VCCVAL_15V     = ((uint16_t)0x0200)
	} Powerstep01_2_ConfigVccVal_t;

	/// PWM frequency division factor (F_PWM_INT field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_PWM_DIV_1    = (((uint16_t)0x00) << 13),
	    Powerstep01_2_CONFIG_PWM_DIV_2    = (((uint16_t)0x01) << 13),
	    Powerstep01_2_CONFIG_PWM_DIV_3    = (((uint16_t)0x02) << 13),
	    Powerstep01_2_CONFIG_PWM_DIV_4    = (((uint16_t)0x03) << 13),
	    Powerstep01_2_CONFIG_PWM_DIV_5    = (((uint16_t)0x04) << 13),
	    Powerstep01_2_CONFIG_PWM_DIV_6    = (((uint16_t)0x05) << 13),
	    Powerstep01_2_CONFIG_PWM_DIV_7    = (((uint16_t)0x06) << 13)
	} Powerstep01_2_ConfigFPwmInt_t;

	/// PWM frequency multiplication factor (F_PWM_DEC field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_PWM_MUL_0_625  = (((uint16_t)0x00) << 10),
	    Powerstep01_2_CONFIG_PWM_MUL_0_75   = (((uint16_t)0x01) << 10),
	    Powerstep01_2_CONFIG_PWM_MUL_0_875  = (((uint16_t)0x02) << 10),
	    Powerstep01_2_CONFIG_PWM_MUL_1      = (((uint16_t)0x03) << 10),
	    Powerstep01_2_CONFIG_PWM_MUL_1_25   = (((uint16_t)0x04) << 10),
	    Powerstep01_2_CONFIG_PWM_MUL_1_5    = (((uint16_t)0x05) << 10),
	    Powerstep01_2_CONFIG_PWM_MUL_1_75   = (((uint16_t)0x06) << 10),
	    Powerstep01_2_CONFIG_PWM_MUL_2      = (((uint16_t)0x07) << 10)
	} Powerstep01_2_ConfigFPwmDec_t;

	/// Switching period  (TSW field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_TSW_004us    = (((uint16_t)0x01) << 10),
	    Powerstep01_2_CONFIG_TSW_008us    = (((uint16_t)0x02) << 10),
	    Powerstep01_2_CONFIG_TSW_012us    = (((uint16_t)0x03) << 10),
	    Powerstep01_2_CONFIG_TSW_016us    = (((uint16_t)0x04) << 10),
	    Powerstep01_2_CONFIG_TSW_020us    = (((uint16_t)0x05) << 10),
	    Powerstep01_2_CONFIG_TSW_024us    = (((uint16_t)0x06) << 10),
	    Powerstep01_2_CONFIG_TSW_028us    = (((uint16_t)0x07) << 10),
	    Powerstep01_2_CONFIG_TSW_032us    = (((uint16_t)0x08) << 10),
	    Powerstep01_2_CONFIG_TSW_036us    = (((uint16_t)0x09) << 10),
	    Powerstep01_2_CONFIG_TSW_040us    = (((uint16_t)0x0A) << 10),
	    Powerstep01_2_CONFIG_TSW_044us    = (((uint16_t)0x0B) << 10),
	    Powerstep01_2_CONFIG_TSW_048us    = (((uint16_t)0x0C) << 10),
	    Powerstep01_2_CONFIG_TSW_052us    = (((uint16_t)0x0D) << 10),
	    Powerstep01_2_CONFIG_TSW_056us    = (((uint16_t)0x0E) << 10),
	    Powerstep01_2_CONFIG_TSW_060us    = (((uint16_t)0x0F) << 10),
	    Powerstep01_2_CONFIG_TSW_064us    = (((uint16_t)0x10) << 10),
	    Powerstep01_2_CONFIG_TSW_068us    = (((uint16_t)0x11) << 10),
	    Powerstep01_2_CONFIG_TSW_072us    = (((uint16_t)0x12) << 10),
	    Powerstep01_2_CONFIG_TSW_076us    = (((uint16_t)0x13) << 10),
	    Powerstep01_2_CONFIG_TSW_080us    = (((uint16_t)0x14) << 10),
	    Powerstep01_2_CONFIG_TSW_084us    = (((uint16_t)0x15) << 10),
	    Powerstep01_2_CONFIG_TSW_088us    = (((uint16_t)0x16) << 10),
	    Powerstep01_2_CONFIG_TSW_092us    = (((uint16_t)0x17) << 10),
	    Powerstep01_2_CONFIG_TSW_096us    = (((uint16_t)0x18) << 10),
	    Powerstep01_2_CONFIG_TSW_100us    = (((uint16_t)0x19) << 10),
	    Powerstep01_2_CONFIG_TSW_104us    = (((uint16_t)0x1A) << 10),
	    Powerstep01_2_CONFIG_TSW_108us    = (((uint16_t)0x1B) << 10),
	    Powerstep01_2_CONFIG_TSW_112us    = (((uint16_t)0x1C) << 10),
	    Powerstep01_2_CONFIG_TSW_116us    = (((uint16_t)0x1D) << 10),
	    Powerstep01_2_CONFIG_TSW_120us    = (((uint16_t)0x1E) << 10),
	    Powerstep01_2_CONFIG_TSW_124us    = (((uint16_t)0x1F) << 10)
	} Powerstep01_2_ConfigTsw_t;

	/// Voltage supply compensation enabling for current mode(EN_PRED field of CONFIG register of Powerstep01)
	typedef enum
	{
	    Powerstep01_2_CONFIG_PRED_DISABLE = ((uint16_t)0x0000),
	    Powerstep01_2_CONFIG_PRED_ENABLE  = ((uint16_t)0x8000)
	} Powerstep01_2_ConfigPredEn_t;

	/// Bit mask for STATUS Register of PowerStep01?
	typedef enum
	{
	    Powerstep01_2_STATUS_HIZ          = (((uint16_t)0x0001)),
	    Powerstep01_2_STATUS_BUSY         = (((uint16_t)0x0002)),
	    Powerstep01_2_STATUS_SW_F         = (((uint16_t)0x0004)),
	    Powerstep01_2_STATUS_SW_EVN       = (((uint16_t)0x0008)),
	    Powerstep01_2_STATUS_DIR          = (((uint16_t)0x0010)),
	    Powerstep01_2_STATUS_MOT_STATUS   = (((uint16_t)0x0060)),
	    Powerstep01_2_STATUS_CMD_ERROR    = (((uint16_t)0x0080)),
	    Powerstep01_2_STATUS_STCK_MOD     = (((uint16_t)0x0100)),
	    Powerstep01_2_STATUS_UVLO         = (((uint16_t)0x0200)),
	    Powerstep01_2_STATUS_UVLO_ADC     = (((uint16_t)0x0400)),
	    Powerstep01_2_STATUS_TH_STATUS    = (((uint16_t)0x1800)),
	    Powerstep01_2_STATUS_OCD          = (((uint16_t)0x2000)),
	    Powerstep01_2_STATUS_STALL_A      = (((uint16_t)0x4000)),
	    Powerstep01_2_STATUS_STALL_B      = (((uint16_t)0x8000))
	} Powerstep01_2_StatusMasks_t;

	/// Motor state (MOT_STATUS filed of STATUS register of PowerStep01)
	typedef enum
	{
	    Powerstep01_2_STATUS_MOT_STATUS_STOPPED       = (((uint16_t)0x0000) << 5),
	    Powerstep01_2_STATUS_MOT_STATUS_ACCELERATION  = (((uint16_t)0x0001) << 5),
	    Powerstep01_2_STATUS_MOT_STATUS_DECELERATION  = (((uint16_t)0x0002) << 5),
	    Powerstep01_2_STATUS_MOT_STATUS_CONST_SPD     = (((uint16_t)0x0003) << 5)
	} Powerstep01_2_Status_t;

	/// Powerstep01 internal register addresses
	typedef enum
	{
	    Powerstep01_2_ABS_POS     = ((uint8_t)0x01),
	    Powerstep01_2_EL_POS      = ((uint8_t)0x02),
	    Powerstep01_2_MARK        = ((uint8_t)0x03),
	    Powerstep01_2_SPEED       = ((uint8_t)0x04),
	    Powerstep01_2_ACC         = ((uint8_t)0x05),
	    Powerstep01_2_DEC         = ((uint8_t)0x06),
	    Powerstep01_2_MAX_SPEED   = ((uint8_t)0x07),
	    Powerstep01_2_MIN_SPEED   = ((uint8_t)0x08),
	    Powerstep01_2_FS_SPD      = ((uint8_t)0x15),
	    Powerstep01_2_KVAL_HOLD   = ((uint8_t)0x09),
	    Powerstep01_2_KVAL_RUN    = ((uint8_t)0x0A),
	    Powerstep01_2_KVAL_ACC    = ((uint8_t)0x0B),
	    Powerstep01_2_KVAL_DEC    = ((uint8_t)0x0C),
	    Powerstep01_2_INT_SPD     = ((uint8_t)0x0D),
	    Powerstep01_2_ST_SLP      = ((uint8_t)0x0E),
	    Powerstep01_2_FN_SLP_ACC  = ((uint8_t)0x0F),
	    Powerstep01_2_FN_SLP_DEC  = ((uint8_t)0x10),
	    Powerstep01_2_K_THERM     = ((uint8_t)0x11),
	    Powerstep01_2_ADC_OUT     = ((uint8_t)0x12),
	    Powerstep01_2_OCD_TH      = ((uint8_t)0x13),
	    Powerstep01_2_STALL_TH    = ((uint8_t)0x14),
	    Powerstep01_2_STEP_MODE   = ((uint8_t)0x16),
	    Powerstep01_2_ALARM_EN    = ((uint8_t)0x17),
	    Powerstep01_2_GATECFG1    = ((uint8_t)0x18),
	    Powerstep01_2_GATECFG2    = ((uint8_t)0x19),
	    Powerstep01_2_CONFIG      = ((uint8_t)0x1A),
	    Powerstep01_2_STATUS      = ((uint8_t)0x1B)
	} Powerstep01_2_Registers_t;

	/// Powerstep01 address of register TVAL_HOLD (Current mode only)
#define   Powerstep01_2_TVAL_HOLD  (Powerstep01_2_KVAL_HOLD )
	/// Powerstep01 address of register TVAL_RUN (Current mode only)
#define   Powerstep01_2_TVAL_RUN   (Powerstep01_2_KVAL_RUN)
	/// Powerstep01 address of register TVAL_HOLD (Current mode only)
#define   Powerstep01_2_TVAL_ACC   (Powerstep01_2_KVAL_ACC)
	/// Powerstep01 address of register TVAL_DEC (Current mode only)
#define   Powerstep01_2_TVAL_DEC   (Powerstep01_2_KVAL_DEC)
	/// Powerstep01 address of register T_FAST  (Current mode only)
#define   Powerstep01_2_T_FAST     (Powerstep01_2_ST_SLP)
	/// Powerstep01 address of register TON_MIN  (Current mode only)
#define   Powerstep01_2_TON_MIN    (Powerstep01_2_FN_SLP_ACC)
	/// Powerstep01 address of register TOFF_MIN (Current mode only)
#define   Powerstep01_2_TOFF_MIN   (Powerstep01_2_FN_SLP_DEC)



	/// Powerstep01 application commands
	///Powerstep01 指令



	typedef enum
	{
	    Powerstep01_2_NOP               = ((uint8_t)0x00),
	    Powerstep01_2_SET_PARAM         = ((uint8_t)0x00),
	    Powerstep01_2_GET_PARAM         = ((uint8_t)0x20),
	    Powerstep01_2_RUN               = ((uint8_t)0x50),
	    Powerstep01_2_STEP_CLOCK        = ((uint8_t)0x58),
	    Powerstep01_2_MOVE              = ((uint8_t)0x40),
	    Powerstep01_2_GO_TO             = ((uint8_t)0x60),
	    Powerstep01_2_GO_TO_DIR         = ((uint8_t)0x68),
	    Powerstep01_2_GO_UNTIL          = ((uint8_t)0x82),
	    Powerstep01_2_GO_UNTIL_ACT_CPY  = ((uint8_t)0x8A),
	    Powerstep01_2_RELEASE_SW        = ((uint8_t)0x92),
	    Powerstep01_2_GO_HOME           = ((uint8_t)0x70),
	    Powerstep01_2_GO_MARK           = ((uint8_t)0x78),
	    Powerstep01_2_RESET_POS         = ((uint8_t)0xD8),
	    Powerstep01_2_RESET_DEVICE      = ((uint8_t)0xC0),
	    Powerstep01_2_SOFT_STOP         = ((uint8_t)0xB0),
	    Powerstep01_2_HARD_STOP         = ((uint8_t)0xB8),
	    Powerstep01_2_SOFT_HIZ          = ((uint8_t)0xA0),
	    Powerstep01_2_HARD_HIZ          = ((uint8_t)0xA8),
	    Powerstep01_2_GET_STATUS        = ((uint8_t)0xD0),
	    Powerstep01_2_RESERVED_CMD1     = ((uint8_t)0xEB),
	    Powerstep01_2_RESERVED_CMD2     = ((uint8_t)0xF8)
	} Powerstep01_2_Commands_t;
	/**
	  * @}
	  */

	/* Exported macro ------------------------------------------------------------*/

	/** @defgroup Powerstep01_1_Exported_Macros
	  * @{
	  */
	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	///-------------------各种传参与要写入寄存器的值之间的公式
	//————————————————————计算后的值是要存入寄存器的值，计算前的是实际物理意义数值

	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	/***因为重复定义将其屏蔽21.2.22

	/// Macro for Speed conversion (step/s to parameter) range 0 to 15625 steps/s
	#define Speed_Steps_to_Par(steps) ((uint32_t)(((steps)*67.108864)+0.5))
	/// Macro for Speed conversion (parameter to step/s), range 0 to 15625 steps/s
	#define Speed_Par_to_Steps(Par) ((uint32_t)((Par)*0.01490116119))
	*/

	/*******************************************************************************************/
	/// Macro for acc/Dec rates conversion (step/s^2 to parameter), range 14.55 to 59590 steps/s2
#define AccDec_Steps_to_Par(steps) ((uint16_t)(((steps)*0.068719476736)+0.5))     //公式  ACC= a/2^(-40)--其中tick=2.5*10^(-7)
	/// Macro for acc/Dec rates conversion (parameter to step/s^2)
#define AccDec_Par_to_Steps(Par) ((uint16_t)((Par)*14.5519152283))

#define AccDec_rmin2_to_Par(a) (uint32_t)(((a)*0.22909507445583)+0.5)     //加速度（圈每秒次方）与寄存器转换  ^_^0.0034364261168384
	// 13.74570446735395范围 0.07275(r/S2) ~ 298(r/S2)   ^ _ ^
	/*******************************************************************************************/

	/// Macro for max Speed conversion (step/s to parameter), range 15.25 to 15610 steps/s    //公式：MAX和参数转换
#define MaxSpd_Steps_to_Par(steps) ((uint16_t)(((steps)*0.065536)+0.5))
	/// Macro for max Speed conversion (parameter to step/s)
#define MaxSpd_Par_to_Steps(Par) ((uint16_t)((Par)*15.258789))

#define MaxSpd_rmin_to_Par(steps) ((uint16_t)(((steps)*0.21845333)+0.5))     //最大速度（圈每分）与寄存器转换   ^_^(steps)*0.21845333)+0.5)计算公式并最后转化成16位
	//范围：3(r/min) ~ 4683(r/min)

	//#define MaxSpd_rmin_to_Par(steps) ((uint16_t)(((steps)*3.495253/MAXPARAM)+0.5))     //最大速度（圈每分）与寄存器转换   ^_^
	//范围：3(r/min) ~ 4683(r/min)

	//#define MAXPARAM  (2^Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_0)

	/*******************************************************************************************/

	/// Macro for min Speed conversion (step/s to parameter), range 0 to 976.3 steps/s */    //公式：MIN和参数转换
#define MinSpd_Steps_to_Par(steps) ((uint16_t)(((steps)*4.194304)+0.5))
	/// Macro for min Speed conversion (parameter to step/s)
#define MinSpd_Par_to_Steps(Par) ((uint16_t)((Par)*0.238418579))

#define MinSpd_rmin_to_Par(steps) ((uint16_t)(((steps)*13.98101333)+0.5))   //最小速度（圈每分）与寄存器转换   ^_^
	// 0 ~ 293 (r/min)
	/*******************************************************************************************/


#define Speed_Steps_to_Par(steps) ((uint16_t)((steps)*67.108864))  //公式：SPEED与参数转换

#define Speed_Par_to_Steps(Par) ((uint16_t)((Par)*0.01490116119384765625))

#define Speed_rmin_to_Par(steps) ((uint32_t)((steps)*223.696213))   //速度（圈每分）与寄存器转换   ^_^
	//0 ~ 4683(r/min)

#define Speed_Par_to_rmin(steps) ((uint32_t)((steps)*0.00447035))  //寄存器 与 速度（圈每分）转换   ^_^

	/*******************************************************************************************/
	/// Macro for full Step Speed conversion (step/s to parameter), range 7.63 to 15625 steps/s
#define FSSpd_Steps_to_Par(steps) ((uint16_t)(((steps)*0.065536)+0.5))
	/// Macro for full Step Speed conversion (parameter to step/s)
#define FSSpd_Par_to_Steps(Par) ((uint16_t)((Par)*15.258789))

	// Macros for voltage mode
	/// Macro for intersect Speed conversion, range 0 to 3906 steps/s
#define IntSpd_Steps_to_Par(steps) ((uint16_t)(((steps)*16.777216)+0.5))
	/// Macro for KVAL conversions, range 0.4% to 99.6%
#define Kval_Perc_to_Par(perc) ((uint8_t)(((perc)/0.390625)+0.5))
	/// Macro for BEMF compensation slopes, range 0 to 0.4% s/step
#define BEMF_Slope_Perc_to_Par(perc) ((uint8_t)(((perc)/0.00156862745098)+0.5))
	/// Macro for K_THERM compensation conversion, range 1 to 1.46875
#define KTherm_to_Par(KTherm) ((uint8_t)(((KTherm - 1)/0.03125)+0.5))


#ifdef  Powerstep01
#define Tval_Real_Current_to_Par(Cur) ((uint8_t)(((Cur*100 - 7.8)/7.8)+0.5))
#else      //L6472
#define Tval_Real_Current_to_Par(Cur) ((uint8_t)((Cur - 31.25) / 31.25))
#endif


	//#define Tval_Real_Current_to_Par(Cur) ((uint8_t)(((Cur*99.22 - 7.8)/7.8)+0.5))




	/// Macro for minimum time conversion, range 0.5us to 64us
#define Tmin_Time_to_Par(Tmin) ((uint8_t)(((Tmin - 0.5)*2)+0.5))

	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>><<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<

	/*******************************************************************************************/
	/// Macro for acc/Dec rates conversion (step/s^2 to parameter), range 14.55 to 59590 steps/s2
#define AccDec_Steps_to_Par(steps) ((uint16_t)(((steps)*0.068719476736)+0.5))     //公式  ACC= a/2^(-40)--其中tick=2.5*10^(-7)
	/// Macro for acc/Dec rates conversion (parameter to step/s^2)
#define AccDec_Par_to_Steps(Par) ((uint16_t)((Par)*14.5519152283))

	/*******************************************************************************************/

	/// Macro for max Speed conversion (step/s to parameter), range 15.25 to 15610 steps/s    //公式：MAX和参数转换
#define MaxSpd_Steps_to_Par(steps) ((uint16_t)(((steps)*0.065536)+0.5))
	/// Macro for max Speed conversion (parameter to step/s)
#define MaxSpd_Par_to_Steps(Par) ((uint16_t)((Par)*15.258789))

#define MaxSpd_rmin_to_Par(steps) ((uint16_t)(((steps)*0.21845333)+0.5))     //最大速度（圈每分）与寄存器转换   ^_^
	//范围：3(r/min) ~ 4683(r/min)
	/*******************************************************************************************/

	/// Macro for min Speed conversion (step/s to parameter), range 0 to 976.3 steps/s */    //公式：MIN和参数转换
#define MinSpd_Steps_to_Par(steps) ((uint16_t)(((steps)*4.194304)+0.5))
	/// Macro for min Speed conversion (parameter to step/s)
#define MinSpd_Par_to_Steps(Par) ((uint16_t)((Par)*0.238418579))

#define MinSpd_rmin_to_Par(steps) ((uint16_t)(((steps)*13.98101333)+0.5))   //最小速度（圈每分）与寄存器转换   ^_^
	// 0 ~ 293 (r/min)
	/*******************************************************************************************/


#define Speed_Steps_to_Par(steps) ((uint16_t)((steps)*67.108864))  //公式：SPEED与参数转换

#define Speed_Par_to_Steps(Par) ((uint16_t)((Par)*0.01490116119384765625))

#define Speed_rmin_to_Par(steps) ((uint32_t)((steps)*223.696213)) //速度（圈每分）与寄存器转换   ^_^
	//0 ~ 4683(r/min)
	/*******************************************************************************************/
	/// Macro for full Step Speed conversion (step/s to parameter), range 7.63 to 15625 steps/s
#define FSSpd_Steps_to_Par(steps) ((uint16_t)(((steps)*0.065536)+0.5))
	/// Macro for full Step Speed conversion (parameter to step/s)
#define FSSpd_Par_to_Steps(Par) ((uint16_t)((Par)*15.258789))

	// Macros for voltage mode
	/// Macro for intersect Speed conversion, range 0 to 3906 steps/s
#define IntSpd_Steps_to_Par(steps) ((uint16_t)(((steps)*16.777216)+0.5))
	/// Macro for KVAL conversions, range 0.4% to 99.6%
#define Kval_Perc_to_Par(perc) ((uint8_t)(((perc)/0.390625)+0.5))
	/// Macro for BEMF compensation slopes, range 0 to 0.4% s/step
#define BEMF_Slope_Perc_to_Par(perc) ((uint8_t)(((perc)/0.00156862745098)+0.5))
	/// Macro for K_THERM compensation conversion, range 1 to 1.46875
#define KTherm_to_Par(KTherm) ((uint8_t)(((KTherm - 1)/0.03125)+0.5))
	/// Macro for stall Threshold conversion, range 31.25mV to 1000mV
#define StallTh_to_Par(StallTh) ((uint8_t)(((StallTh - 31.25)/31.25)+0.5))

	// Macros for current mode
	/// Macro for torque regulation DAC current conversion, range 7.8mV to 1000mV
#define Tval_Current_to_Par(Tval) ((uint8_t)(((Tval - 7.8)/7.8)+0.5))
	/// Macro for minimum time conversion, range 0.5us to 64us
#define Tmin_Time_to_Par(Tmin) ((uint8_t)(((Tmin - 0.5)*2)+0.5))





	/**
	  * @}
	  */

	/* Exported functions --------------------------------------------------------*/

	/** @addtogroup Powerstep01_1_library_functions
	  * @{
	  */
	void Powerstep01_1_1_Init(uint8_t nbDevices);
	void Powerstep01_1_AttachBusyInterrupt(void (*callback)(void));   //Attach a user callback to the busy interrupt
	void Powerstep01_1_AttachErrorHandler(void (*callback)(uint16_t));
	void Powerstep01_1_AttachFlagInterrupt(void (*callback)(void));  //Attach a user callback to the flag Interrupt
	uint16_t Powerstep01_1_ReadId(void);                             //Read Id to get driver instance
	void Powerstep01_1_1_Init(uint8_t nbDevices);                     //Start the Powerstep01 library
	uint8_t Powerstep01_1_CheckBusyHw(void);
	uint8_t Powerstep01_1_CheckStatusHw(void);
	uint32_t Powerstep01_1_CmdGetParam(uint8_t deviceId, uint32_t param);
	uint16_t Powerstep01_1_CmdGetStatus(uint8_t deviceId);
	void Powerstep01_1_CmdGoHome(uint8_t deviceId);
	void Powerstep01_1_CmdGoMark(uint8_t deviceId);
	void Powerstep01_1_CmdGoTo(uint8_t deviceId, int32_t abs_pos);
	void Powerstep01_1_CmdGoToDir(uint8_t deviceId, motorDir_t direction, int32_t abs_pos);
	void Powerstep01_1_CmdGoUntil(uint8_t deviceId, motorAction_t action, motorDir_t direction, uint32_t speed);
	void Powerstep01_1_CmdHardHiZ(uint8_t deviceId);
	void Powerstep01_1_CmdHardStop(uint8_t deviceId);
	void Powerstep01_1_CmdMove(uint8_t deviceId, motorDir_t direction, uint32_t n_step);
	void Powerstep01_1_CmdNop(uint8_t deviceId);
	void Powerstep01_1_CmdReleaseSw(uint8_t deviceId, motorAction_t action, motorDir_t direction);
	void Powerstep01_1_CmdResetDevice(uint8_t deviceId);
	void Powerstep01_1_CmdResetPos(uint8_t deviceId);
	void Powerstep01_1_CmdRun(uint8_t deviceId, motorDir_t direction, uint32_t speed);
	void Powerstep01_1_CmdSetParam(uint8_t deviceId, uint32_t param, uint32_t value);
	void Powerstep01_1_CmdSoftHiZ(uint8_t deviceId);
	void Powerstep01_1_CmdSoftStop(uint8_t deviceId);
	void Powerstep01_1_CmdStepClock(uint8_t deviceId, motorDir_t direction);
	void Powerstep01_1_FetchAndClearAllStatus(void);                 //Fetch Status register and clear flags
	uint16_t Powerstep01_1_GetFetchedStatus(uint8_t deviceId);       //Get the fetched value of the STATUS register
	motorDrv_t1 *Powerstep01_1_GetMotorHandle(void);                  //Return handle of the motor driver handle
	uint8_t Powerstep01_1_GetFwVersion(void);                        //Return the FW version
	int32_t Powerstep01_1_GetMark(uint8_t deviceId);                 //Return the mark position
	uint8_t Powerstep01_1_GetNbDevices(void);                        //Get the number of devices
	int32_t Powerstep01_1_GetPosition(uint8_t deviceId);             //Return the ABS_POSITION (32b signed)
	bool Powerstep01_1_IsDeviceBusy(uint8_t deviceId);
	void Powerstep01_1_QueueCommands(uint8_t deviceId, uint8_t param, int32_t value);
	void Powerstep01_1_ReleaseReset(void);                        //Release the Powerstep01 reset pin
	void Powerstep01_1_Reset(void);                               //Set the Powerstep01 reset pin
	void Powerstep01_1_SelectStepMode(uint8_t deviceId, motorStepMode_t stepMode);
	void Powerstep01_1_SendQueuedCommands(void);
	void Powerstep01_1_SetMark(uint8_t deviceId);
	void Powerstep01_1_SetHome(uint8_t deviceId);
	void Powerstep01_1_WaitWhileActive(uint8_t deviceId);
	void Powerstep01_1_WaitForAllDevicesNotBusy(void);
	void Powerstep01_1_StartStepClock(uint16_t speed); //Start the step clock by using the given frequency
	void Powerstep01_1_StopStepClock(void);              //Stop the PWM uses for the step clock
	extern void delay_ms(uint16_t delay_ms);
	//extern void Delayms(uint32_t Delayms);

	/**
	  * @}
	  */

	/** @defgroup MotorControl_Board_Linked_Functions
	  * @{
	  */
	void Poverstep01_1_Init(void);
	void delay_ms(uint16_t delay_ms);         //Delay of the requested number of milliseconds
	// void Delayms(uint32_t Delayms);
	void BSP_MotorControlBoard1_EnableIrq(void);               //Disable Irq
	void BSP_MotorControlBoard1_DisableIrq(void);              //Enable Irq
	void BSP_MotorControlBoard1_GpioInit(uint8_t nbDevices);   //Initialise GPIOs used for powerSTEP01s
	void BSP_MotorControlBoard1_StepClockInit(void);           //Initialise the step clock
	void BSP_MotorControlBoard1_StartStepClock(uint16_t newFreq); //Start the step clock by using the given frequency
	void BSP_MotorControlBoard1_StopStepClock(void);              //Stop the PWM uses for the step clock
	void BSP_MotorControlBoard1_ReleaseReset(void);               //Reset the powerSTEP01 reset pin
	void BSP_MotorControlBoard1_Reset(void);                      //Set the powerSTEP01 reset pin
	uint8_t BSP_MotorControlBoard1_SpiInit(void);   //Initialise the SPI used for powerSTEP01s
	uint8_t BSP_MotorControlBoard1_SpiWriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices); //Write bytes to the powerSTEP01s via SPI
	uint32_t BSP_MotorControlBoard1_BUSY_PIN_GetState(void); //Returns the BUSY pin state
	uint32_t BSP_MotorControlBoard1_FLAG_PIN_GetState(void); //Returns the FLAG pin state
	void HAL_TIM_PWM_Stop_IT1(TIM_TypeDef *TIMx, uint32_t TIM_Channelx);
	void HAL_TIM_PWM_Start_IT1(TIM_TypeDef *TIMx, uint32_t TIM_Channelx);
	void Powerstep01_1_WaitReach(uint8_t deviceId); //等待电机到达


	//>>>>>>>>>>>>>>>第二路<><><><><><><><><><><><><><><><><>
	void Powerstep01_2_2_Init(uint8_t nbDevices);
	void Powerstep01_2_AttachBusyInterrupt(void (*callback)(void));   //Attach a user callback to the busy interrupt
	void Powerstep01_2_AttachErrorHandler(void (*callback)(uint16_t));
	void Powerstep01_2_AttachFlagInterrupt(void (*callback)(void));  //Attach a user callback to the flag Interrupt
	uint16_t Powerstep01_2_ReadId(void);                             //Read Id to get driver instance
	void Powerstep01_2_2_Init(uint8_t nbDevices);                     //Start the Powerstep01 library
	uint8_t Powerstep01_2_CheckBusyHw(void);
	uint8_t Powerstep01_2_CheckStatusHw(void);
	uint32_t Powerstep01_2_CmdGetParam(uint8_t deviceId, uint32_t param);
	uint16_t Powerstep01_2_CmdGetStatus(uint8_t deviceId);
	void Powerstep01_2_CmdGoHome(uint8_t deviceId);
	void Powerstep01_2_CmdGoMark(uint8_t deviceId);
	void Powerstep01_2_CmdGoTo(uint8_t deviceId, int32_t abs_pos);
	void Powerstep01_2_CmdGoToDir(uint8_t deviceId, motorDir_t direction, int32_t abs_pos);
	void Powerstep01_2_CmdGoUntil(uint8_t deviceId, motorAction_t action, motorDir_t direction, uint32_t speed);
	void Powerstep01_2_CmdHardHiZ(uint8_t deviceId);
	void Powerstep01_2_CmdHardStop(uint8_t deviceId);
	void Powerstep01_2_CmdMove(uint8_t deviceId, motorDir_t direction, uint32_t n_step);
	void Powerstep01_2_CmdNop(uint8_t deviceId);
	void Powerstep01_2_CmdReleaseSw(uint8_t deviceId, motorAction_t action, motorDir_t direction);
	void Powerstep01_2_CmdResetDevice(uint8_t deviceId);
	void Powerstep01_2_CmdResetPos(uint8_t deviceId);
	void Powerstep01_2_CmdRun(uint8_t deviceId, motorDir_t direction, uint32_t speed);
	void Powerstep01_2_CmdSetParam(uint8_t deviceId, uint32_t param, uint32_t value);
	void Powerstep01_2_CmdSoftHiZ(uint8_t deviceId);
	void Powerstep01_2_CmdSoftStop(uint8_t deviceId);
	void Powerstep01_2_CmdStepClock(uint8_t deviceId, motorDir_t direction);
	void Powerstep01_2_FetchAndClearAllStatus(void);                 //Fetch Status register and clear flags
	uint16_t Powerstep01_2_GetFetchedStatus(uint8_t deviceId);       //Get the fetched value of the STATUS register
	motorDrv_t1 *Powerstep01_2_GetMotorHandle(void);                  //Return handle of the motor driver handle
	uint8_t Powerstep01_2_GetFwVersion(void);                        //Return the FW version
	int32_t Powerstep01_2_GetMark(uint8_t deviceId);                 //Return the mark position
	uint8_t Powerstep01_2_GetNbDevices(void);                        //Get the number of devices
	int32_t Powerstep01_2_GetPosition(uint8_t deviceId);             //Return the ABS_POSITION (32b signed)
	bool Powerstep01_2_IsDeviceBusy(uint8_t deviceId);
	void Powerstep01_2_QueueCommands(uint8_t deviceId, uint8_t param, int32_t value);
	void Powerstep01_2_ReleaseReset(void);                        //Release the Powerstep01 reset pin
	void Powerstep01_2_Reset(void);                               //Set the Powerstep01 reset pin
	void Powerstep01_2_SelectStepMode(uint8_t deviceId, motorStepMode_t stepMode);
	void Powerstep01_2_SendQueuedCommands(void);
	void Powerstep01_2_SetMark(uint8_t deviceId);
	void Powerstep01_2_SetHome(uint8_t deviceId);
	void Powerstep01_2_WaitWhileActive(uint8_t deviceId);
	void Powerstep01_2_WaitForAllDevicesNotBusy(void);
	void Powerstep01_2_StartStepClock(uint16_t speed); //Start the step clock by using the given frequency
	void Powerstep01_2_StopStepClock(void);              //Stop the PWM uses for the step clock
	extern void delay_ms(uint16_t delay_ms);
	//extern void Delayms(uint32_t Delayms);

	/**
	  * @}
	  */

	/** @defgroup MotorControl_Board_Linked_Functions
	  * @{
	  */
	void Powerstep01_2_Init(void);
	void delay_ms(uint16_t delay_ms);         //Delay of the requested number of milliseconds
	//void Delayms(uint32_t Delayms);
	void BSP_MotorControlBoard2_EnableIrq(void);               //Disable Irq
	void BSP_MotorControlBoard2_DisableIrq(void);              //Enable Irq
	void BSP_MotorControlBoard2_GpioInit(uint8_t nbDevices);   //Initialise GPIOs used for powerSTEP01s
	void BSP_MotorControlBoard2_StepClockInit(void);           //Initialise the step clock
	void BSP_MotorControlBoard2_StartStepClock(uint16_t newFreq); //Start the step clock by using the given frequency
	void BSP_MotorControlBoard2_StopStepClock(void);              //Stop the PWM uses for the step clock
	void BSP_MotorControlBoard2_ReleaseReset(void);               //Reset the powerSTEP01 reset pin
	void BSP_MotorControlBoard2_Reset(void);                      //Set the powerSTEP01 reset pin
	uint8_t BSP_MotorControlBoard2_SpiInit(void);   //Initialise the SPI used for powerSTEP01s
	uint8_t BSP_MotorControlBoard2_SpiWriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices); //Write bytes to the powerSTEP01s via SPI
	uint32_t BSP_MotorControlBoard2_BUSY_PIN_GetState(void); //Returns the BUSY pin state
	uint32_t BSP_MotorControlBoard2_FLAG_PIN_GetState(void); //Returns the FLAG pin state
	void HAL_TIM_PWM_Stop_IT2(TIM_TypeDef *TIMx, uint32_t TIM_Channelx);
	void HAL_TIM_PWM_Start_IT2(TIM_TypeDef *TIMx, uint32_t TIM_Channelx);



	/**
	  * @}
	  */

	/**
	* @}
	*/

	/**
	  * @}
	  */

#endif /* #ifndef _Powerstep01_1_H_INCLUDED */

