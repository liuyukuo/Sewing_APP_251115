/**************************************************************************//**
  * @file    Powerstep01_1_target_config.h
  * @author  IPC Rennes
  * @version V1.0.0
  * @date    June 9, 2014
  * @brief   Predefines values for the Powerstep01 registers
  * and for the devices parameters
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
#include "main.h"
#ifndef __Powerstep01_1_TARGET_CONFIG_H
#define __Powerstep01_1_TARGET_CONFIG_H

/// The maximum number of devices in the daisy chain
#define MAX_NUMBER1_OF_DEVICES                 (5)
#define MAX_NUMBER2_OF_DEVICES                 (5)


//第一路：SPI1
//设备0：缝头吸风马达  （缝头风门）  6 ____-400~400 s  
//设备1：翻袜管倾斜马达（袜筒摆动）  1
//设备1：翻袜管上下马达（袜筒升降）  2    ----（编码器）
//设备1：抓臂上下马达（抓手上下）  3
 //设备4：转移盘左右马达（摆臂左右）  4   ----（编码器）

//第二路：SPI2
//设备0：转移盘升降马达（摆臂上下）  5   ----（编码器）
//设备1：缝头马达      （缝头电机）  0   ---只有正传
//设备2：缝盘马达      （缝齿电机）  7   ----（编码器）
//设备3：缝盘转臂马达  （翻盖电机）  8
//设备4：备用                        9


//SPI1
#define   SewingMotor     0   //缝头电机
#define   TubeLRMotor     1   //袜筒摆动(倾斜马达)    反转  2022.8.4  变正转
#define   TubeUDMotor     2   //袜筒升降 (有编码器)^_^
#define   TongsMotor      3   //抓手上下
    
//SPI2
#define   PlateLRMotor    4   //摆臂左右 （有编码器）
#define   PlateUDMotor    5   //摆臂上下 （有编码器）  反转
#define   PlateArmMotor   6   //翻盖电机      反转
#define   SewPlateMotor   7   //缝齿电机  （有编码器）

//DRV8818
#define   WindMotor       8   //缝头风门s     有正有反
#define   BackupsMotor    9   //备用

/****************************************************************************/
/*  SPI1 Device 0      缝头电机                                                           */
/****************************************************************************/

/**************************** Speed Profile *********************************/
/// Register : ACC
/// Acceleration rate in step/s2, range 14.55 to 59590 steps/s^2
//#define Powerstep01_1_CONF_PARAM_ACC_DEVICE_0 (10000)              //大概ACC=40时加速度为582steps/s^2(582step/s^2  =  2,91r/s^2 = 174.6 r/min/s)
#define Powerstep01_1_rmin2_Par_ACC_DEVICE_0 (600)               // 范围 4.365(r/min/s) ~ 17881(r/min/s)
/// Register : DEC
/// Deceleration rate in step/s2, range 14.55 to 59590 steps/s^2
//#define Powerstep01_1_CONF_PARAM_DEC_DEVICE_0 (5820)
#define Powerstep01_1_rmin2_Par_DEC_DEVICE_0 (600)             //600   // 范围 4.365(r/min/s) ~ 17881(r/min/s)

///Register : MAX_SPEED
/// Maximum speed in step/s, range 15.25 to 15610 steps/s
//#define Powerstep01_1_CONF_PARAM_MAX_SPEED_DEVICE_0 (15600)
#define Powerstep01_1_rmin_Par_MAX_SPEED_DEVICE_0 (450)            ////范围：3(r/min) ~ 4683(r/min)

/// Register : MIN_SPEED
/// Minimum speed in step/s, range 0 to 976.3 steps/s
//#define Powerstep01_1_CONF_PARAM_MIN_SPEED_DEVICE_0 (0)
#define Powerstep01_1_rmin_Par_MIN_SPEED_DEVICE_0 (50)         //    0 ~ 293 (r/min)

/*******************************************************************************************/


/*******************************************************************************************/



/// Register : FS_SPD  
/// Full step speed in step/s, range 7.63 to 15625 steps/s
#define Powerstep01_1_CONF_PARAM_FS_SPD_DEVICE_0 (15610) //244.16

/// Register : FS_SPD - field : BOOST_MODE
/// Boost of the amplitude square wave, enum Powerstep01_1_BoostMode_t
#define Powerstep01_1_CONF_PARAM_BOOST_MODE_DEVICE_0 (Powerstep01_1_BOOST_MODE_OFF)


/************************ Voltage mode parameters  **************************///电压模式下的参数设置，没有用到
/// Register : KVAL_ACC
/// Acceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_ACC_DEVICE_0 (16.02)

/// Register : KVAL_DEC
/// Deceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_DEC_DEVICE_0 (16.02)

/// Register : KVAL_RUN
/// Run duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_RUN_DEVICE_0 (16.02)

/// Register : KVAL_HOLD
/// Hold duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_HOLD_DEVICE_0 (16.02)

/************************ Voltage mode parameters  End**************************/

/// Register : CONFIG - field : EN_VSCOMP
/// Motor Supply Voltage Compensation enabling , enum Powerstep01_1_ConfigEnVscomp_t   //补偿电压是否使能()
#define Powerstep01_1_CONF_PARAM_VS_COMP_DEVICE_0 (Powerstep01_1_CONFIG_VS_COMP_DISABLE)

/// Register : MIN_SPEED - field : LSPD_OPT
/// Low speed optimization bit, enum Powerstep01_1_LspdOpt_t                          //低速优化位()
#define Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_0 (Powerstep01_1_LSPD_OPT_OFF)

/// Register : K_THERM
/// Thermal compensation param, range 1 to 1.46875                                    //热补偿参数()
#define Powerstep01_1_CONF_PARAM_K_THERM_DEVICE_0 (1)

/// Register : INT_SPEED
/// Intersect speed settings for BEMF compensation in steps/s, range 0 to 3906 steps/s //反电动势补偿()
#define Powerstep01_1_CONF_PARAM_INT_SPD_DEVICE_0 (61.512)

/// Register : ST_SLP
/// BEMF start slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step //反电势补偿的反电势起始斜率设置()
#define Powerstep01_1_CONF_PARAM_ST_SLP_DEVICE_0 (0.03815)

/// Register : FN_SLP_ACC
/// BEMF final acc slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_FN_SLP_ACC_DEVICE_0 (0.06256)

/// Register : FN_SLP_DEC
/// BEMF final dec slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_FN_SLP_DEC_DEVICE_0 (0.06256)

/// Register : CONFIG - field : F_PWM_INT  电压模式用
/// PWM Frequency Integer division, enum Powerstep01_1_ConfigFPwmInt_t              //PWM分频系数
#define Powerstep01_1_CONF_PARAM_PWM_DIV_DEVICE_0 (Powerstep01_1_CONFIG_PWM_DIV_2)  //2020.2.24  Powerstep01_1_CONFIG_PWM_DIV_2

/// Register : CONFIG - field : F_PWM_DEC
/// PWM Frequency Integer Multiplier, enum Powerstep01_1_ConfigFPwmDec_t            //PWM频率倍增器
#define Powerstep01_1_CONF_PARAM_PWM_MUL_DEVICE_0 (Powerstep01_1_CONFIG_PWM_MUL_1)

/******************** Advance current control parameters  *********************/

#ifdef Powerstep01

/// Register : TVAL_ACC
/// Acceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_ACC_DEVICE_0  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_0  (3)  //0 ~ 10 A

/// Register : TVAL_DEC
/// Deceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_DEC_DEVICE_0  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_0  (3)  //0 ~ 10 A

/// Register : TVAL_RUN
/// Running torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_RUN_DEVICE_0  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_0  (3)  //0 ~ 10 A

/// Register : TVAL_HOLD
/// Holding torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_HOLD_DEVICE_0 (250)
#define Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_0  (0.5)  //0 ~ 10 A

#else    //L6472

//TVAL_ACC
#define Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_0  (3)  //0 ~ 4 A
//TVAL_DEC
#define Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_0  (3)  //0 ~ 4 A
//TVAL_RUN
#define Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_0  (3)  //0 ~ 4 A
//TVAL_HOLD
#define Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_0  (1)  //0 ~ 4 A

#endif

/******************** *********************************** *********************/



/// Register : CONFIG - field : EN_TQREG
/// External torque regulation enabling , enum Powerstep01_1_ConfigEnTqReg_t
#define Powerstep01_1_CONF_PARAM_TQ_REG_DEVICE_0 (Powerstep01_1_CONFIG_TQ_REG_TVAL_USED)

/// Register : CONFIG - field : PRED_EN
/// Predictive current enabling , enum Powerstep01_1_ConfigPredEn_t
#define Powerstep01_1_CONF_PARAM_PRED_EN_DEVICE_0 (Powerstep01_1_CONFIG_PRED_DISABLE)

///  Register : TON_MIN
///  Minimum on-time in us, range 0.5us to 64us
#define Powerstep01_1_CONF_PARAM_TON_MIN_DEVICE_0 (3.0)

/// Register : TOFF_MIN
///  Minimum off-time in us, range 0.5us to 64us
#define Powerstep01_1_CONF_PARAM_TOFF_MIN_DEVICE_0 (21.0)

/// Register : T_FAST - field: TOFF_FAST
/// Maximum fast decay time , enum Powerstep01_1_ToffFast_t

#ifdef Powerstep01

#define Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_0  (Powerstep01_1_TOFF_FAST_8us)

#else //L6472

#define Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_0  (Powerstep01_1_TOFF_FAST_5us)

#endif


/// Register : T_FAST - field: FAST_STEP
///  Maximum fall step time , enum Powerstep01_1_FastStep_t
#define Powerstep01_1_CONF_PARAM_FAST_STEP_DEVICE_0  (Powerstep01_1_FAST_STEP_12us)

/// Register : CONFIG - field : TSW
/// Switching period, enum Powerstep01_1_ConfigTsw_t
#define Powerstep01_1_CONF_PARAM_TSW_DEVICE_0 (Powerstep01_1_CONFIG_TSW_020us)  //50k

/****************************** Gate Driving **********************************/

/// Register : GATECFG1 - field : IGATE
/// Gate sink/source current via enum Powerstep01_1_Igate_t
#define Powerstep01_1_CONF_PARAM_IGATE_DEVICE_0      (Powerstep01_1_IGATE_64mA)

/// Register : CONFIG - field : VCCVAL
/// VCC Val, enum Powerstep01_1_ConfigVccVal_t
#define Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_0 (Powerstep01_1_CONFIG_VCCVAL_15V)

/// Register : CONFIG - field : UVLOVAL
/// UVLO Threshold via Powerstep01_1_ConfigUvLoVal_t
#define Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_0    (Powerstep01_1_CONFIG_UVLOVAL_LOW)

/// Register : GATECFG1 - field : TBOOST
/// Duration of the overboost phase during gate turn-off via enum Powerstep01_1_Tboost_t
#define Powerstep01_1_CONF_PARAM_TBOOST_DEVICE_0     (Powerstep01_1_TBOOST_0ns)

/// Register : GATECFG1 - field : TCC
/// Controlled current time via enum Powerstep01_1_Tcc_t
#define Powerstep01_1_CONF_PARAM_TCC_DEVICE_0        (Powerstep01_1_TCC_500ns)

/// Duration of the blanking time via enum Powerstep01_1_TBlank_t
#define Powerstep01_1_CONF_PARAM_TBLANK_DEVICE_0     (Powerstep01_1_TBLANK_375ns)

/// Register : GATECFG2 - field : TDT
/// Duration of the dead time via enum Powerstep01_1_Tdt_t
#define Powerstep01_1_CONF_PARAM_TDT_DEVICE_0        (Powerstep01_1_TDT_125ns)

/******************************* Others *************************************/

/// Register : OCD_TH
/// Overcurrent threshold settings via enum Powerstep01_1_OcdTh_t
#define Powerstep01_1_CONF_PARAM_OCD_TH_DEVICE_0 (Powerstep01_1_OCD_TH_500mV)//电流阈值281.25mv   5A

/// Register : CONFIG - field : OC_SD
/// Over current shutwdown enabling, enum Powerstep01_1_ConfigOcSd_t 
#define Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_0 (Powerstep01_1_CONFIG_OC_SD_ENABLE) //2022.8.12 Powerstep01_1_CONFIG_OC_SD_DISABLE

/// Register : STALL_TH
/// Stall threshold settings in mV, range 31.25mV to 1000mV
#define Powerstep01_1_CONF_PARAM_STALL_TH_DEVICE_0 (531.25)

/// Register : ALARM_EN
/// Alarm settings via bitmap enum Powerstep01_1_AlarmEn_t
#define Powerstep01_1_CONF_PARAM_ALARM_EN_DEVICE_0 (Powerstep01_1_ALARM_EN_OVERCURRENT | \
                                                  Powerstep01_1_ALARM_EN_THERMAL_SHUTDOWN |  \
                                                  Powerstep01_1_ALARM_EN_THERMAL_WARNING |  \
                                                  Powerstep01_1_ALARM_EN_UVLO |  \
                                                  Powerstep01_1_ALARM_EN_STALL_DETECTION |  \
                                                  Powerstep01_1_ALARM_EN_SW_TURN_ON | \
                                                  Powerstep01_1_ALARM_EN_WRONG_NPERF_CMD)

/// Register : CONFIG - field : SW_MODE
/// External switch hard stop interrupt mode, enum Powerstep01_1_ConfigSwMode_t
#define Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_0 (Powerstep01_1_CONFIG_SW_USER) //2022.4.8

/// Register : STEP_MODE - field : STEP_MODE
/// Step mode settings via enum motorStepMode_t
#define Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_0 (STEP_MODE_HALF) //2020.2.24  STEP_MODE_1_16  STEP_MODE_1_8  STEP_MODE_HALF

/// Register : STEP_MODE - field : CM_VM
/// Current mode or Voltage mode via enum Powerstep01_1_CmVm_t
#define Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_0 (Powerstep01_1_CM_VM_CURRENT)

/// Register : STEP_MODE - Field : SYNC_MODE and SYNC_EN
/// Synch. Mode settings via enum Powerstep01_1_SyncSel_t
#define Powerstep01_1_CONF_PARAM_SYNC_MODE_DEVICE_0 (Powerstep01_1_SYNC_SEL_DISABLED)

/// Register : CONFIG - field : OSC_CLK_SEL
/// Clock setting , enum Powerstep01_1_ConfigOscMgmt_t
#define Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_0 (Powerstep01_1_CONFIG_INT_16MHZ_OSCOUT_8MHZ)

/// Register : GATECFG1 - field : WD_EN
/// External clock watchdog, enum Powerstep01_1_WdEn_t
#define Powerstep01_1_CONF_PARAM_WD_EN_DEVICE_0 (Powerstep01_1_WD_EN_DISABLE)






/****************************************************************************/
/* Device 1       袜筒摆动                                                          */
/****************************************************************************/

/**************************** Speed Profile *********************************/

/// Register : ACC
/// Acceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_1_CONF_PARAM_ACC_DEVICE_1 (10000)              //大概ACC=40时加速度为582steps/s^2
#define Powerstep01_1_rmin2_Par_ACC_DEVICE_1 (2000)               // 范围 4.365(r/min/s) ~ 17881(r/min/s)
/// Register : DEC
/// Deceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_1_CONF_PARAM_DEC_DEVICE_1 (5820)
#define Powerstep01_1_rmin2_Par_DEC_DEVICE_1 (6000)                 // 范围 4.365(r/min/s) ~ 17881(r/min/s)

///Register : MAX_SPEED
/// Maximum speed in step/s, range 15.25 to 15610 steps/s
#define Powerstep01_1_CONF_PARAM_MAX_SPEED_DEVICE_1 (15600)
#define Powerstep01_1_rmin_Par_MAX_SPEED_DEVICE_1 (300)            ////范围：3(r/min) ~ 4683(r/min)

/// Register : MIN_SPEED
/// Minimum speed in step/s, range 0 to 976.3 steps/s
#define Powerstep01_1_CONF_PARAM_MIN_SPEED_DEVICE_1 (0)
#define Powerstep01_1_rmin_Par_MIN_SPEED_DEVICE_1 (60)         //    0 ~ 293 (r/min) 

/// Register : FS_SPD
/// Full step speed in step/s, range 7.63 to 15625 steps/s
#define Powerstep01_1_CONF_PARAM_FS_SPD_DEVICE_1 (4000)   //2025.6.12  242

/// Register : FS_SPD - field : BOOST_MODE
/// Boost of the amplitude square wave, enum Powerstep01_1_BoostMode_t
#define Powerstep01_1_CONF_PARAM_BOOST_MODE_DEVICE_1 (Powerstep01_1_BOOST_MODE_OFF)

/************************ Voltage mode parameters  **************************/
/// Register : KVAL_ACC
/// Acceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_ACC_DEVICE_1 (16.02)

/// Register : KVAL_DEC
/// Deceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_DEC_DEVICE_1 (16.02)

/// Register : KVAL_RUN
/// Run duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_RUN_DEVICE_1 (16.02)

/// Register : KVAL_HOLD
/// Hold duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_HOLD_DEVICE_1 (16.02)

/// Register : CONFIG - field : EN_VSCOMP
/// Motor Supply Voltage Compensation enabling , enum Powerstep01_1_ConfigEnVscomp_t
#define Powerstep01_1_CONF_PARAM_VS_COMP_DEVICE_1 (Powerstep01_1_CONFIG_VS_COMP_DISABLE)

/// Register : MIN_SPEED - field : LSPD_OPT
/// Low speed optimization bit, enum Powerstep01_1_LspdOpt_t
#define Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_1 (Powerstep01_1_LSPD_OPT_OFF)

/// Register : K_THERM
/// Thermal compensation param, range 1 to 1.46875
#define Powerstep01_1_CONF_PARAM_K_THERM_DEVICE_1 (1)

/// Register : INT_SPEED
/// Intersect speed settings for BEMF compensation in steps/s, range 0 to 3906 steps/s
#define Powerstep01_1_CONF_PARAM_INT_SPD_DEVICE_1 (61.512)

/// Register : ST_SLP
/// BEMF start slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_ST_SLP_DEVICE_1 (0.03815)

/// Register : FN_SLP_ACC
/// BEMF final acc slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_FN_SLP_ACC_DEVICE_1 (0.06256)

/// Register : FN_SLP_DEC
/// BEMF final dec slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_FN_SLP_DEC_DEVICE_1 (0.06256)

/// Register : CONFIG - field : F_PWM_INT
/// PWM Frequency Integer division, enum Powerstep01_1_ConfigFPwmInt_t
#define Powerstep01_1_CONF_PARAM_PWM_DIV_DEVICE_1 (Powerstep01_1_CONFIG_PWM_DIV_2)

/// Register : CONFIG - field : F_PWM_DEC
/// PWM Frequency Integer Multiplier, enum Powerstep01_1_ConfigFPwmDec_t
#define Powerstep01_1_CONF_PARAM_PWM_MUL_DEVICE_1 (Powerstep01_1_CONFIG_PWM_MUL_1)

/******************** Advance current control parameters  *********************/


#ifdef  Powerstep01
/// Register : TVAL_ACC
/// Acceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_ACC_DEVICE_1  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_1  (5)  //0 ~ 10 A

/// Register : TVAL_DEC
/// Deceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_DEC_DEVICE_1  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_1  (5)  //0 ~ 10 A

/// Register : TVAL_RUN
/// Running torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_RUN_DEVICE_1  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_1  (5)  //0 ~ 10 A

/// Register : TVAL_HOLD
/// Holding torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_HOLD_DEVICE_1 (250)
#define Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_1  (1)  //0 ~ 10 A

#else    //L6472

//TVAL_ACC
#define Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_1  (3)  //0 ~ 4 A
//TVAL_DEC
#define Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_1  (3)  //0 ~ 4 A
//TVAL_RUN
#define Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_1 (3)  //0 ~ 4 A
//TVAL_HOLD
#define Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_1  (0.5)  //0 ~ 4 A

#endif


/// Register : CONFIG - field : EN_TQREG
/// External torque regulation enabling , enum Powerstep01_1_ConfigEnTqReg_t
#define Powerstep01_1_CONF_PARAM_TQ_REG_DEVICE_1 (Powerstep01_1_CONFIG_TQ_REG_TVAL_USED)

/// Register : CONFIG - field : PRED_EN
/// Predictive current enabling , enum Powerstep01_1_ConfigPredEn_t
#define Powerstep01_1_CONF_PARAM_PRED_EN_DEVICE_1 (Powerstep01_1_CONFIG_PRED_DISABLE)

///  Register : TON_MIN
///  Minimum on-time in us, range 0.5us to 64us
#define Powerstep01_1_CONF_PARAM_TON_MIN_DEVICE_1 (3.0)

/// Register : TOFF_MIN
///  Minimum off-time in us, range 0.5us to 64us
#define Powerstep01_1_CONF_PARAM_TOFF_MIN_DEVICE_1 (21.0)

/// Register : T_FAST - field: TOFF_FAST
/// Maximum fast decay time , enum Powerstep01_1_ToffFast_t

#ifdef Powerstep01

#define Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_1  (Powerstep01_1_TOFF_FAST_8us)

#else //L6472

#define Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_1  (Powerstep01_1_TOFF_FAST_5us)

#endif

/// Register : T_FAST - field: FAST_STEP
///  Maximum fall step time , enum Powerstep01_1_FastStep_t
#define Powerstep01_1_CONF_PARAM_FAST_STEP_DEVICE_1  (Powerstep01_1_FAST_STEP_12us)

/// Register : CONFIG - field : TSW
/// Switching period, enum Powerstep01_1_ConfigTsw_t
#define Powerstep01_1_CONF_PARAM_TSW_DEVICE_1 (Powerstep01_1_CONFIG_TSW_020us)

/****************************** Gate Driving **********************************/

/// Register : GATECFG1 - field : IGATE
/// Gate sink/source current via enum Powerstep01_1_Igate_t
#define Powerstep01_1_CONF_PARAM_IGATE_DEVICE_1      (Powerstep01_1_IGATE_64mA)

/// Register : CONFIG - field : VCCVAL
/// VCC Val, enum Powerstep01_1_ConfigVccVal_t
#define Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_1 (Powerstep01_1_CONFIG_VCCVAL_15V)

/// Register : CONFIG - field : UVLOVAL
/// UVLO Threshold via Powerstep01_1_ConfigUvLoVal_t
#define Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_1    (Powerstep01_1_CONFIG_UVLOVAL_LOW)

/// Register : GATECFG1 - field : TBOOST
/// Duration of the overboost phase during gate turn-off via enum Powerstep01_1_Tboost_t
#define Powerstep01_1_CONF_PARAM_TBOOST_DEVICE_1     (Powerstep01_1_TBOOST_0ns)

/// Register : GATECFG1 - field : TCC
/// Controlled current time via enum Powerstep01_1_Tcc_t
#define Powerstep01_1_CONF_PARAM_TCC_DEVICE_1        (Powerstep01_1_TCC_500ns)

/// Duration of the blanking time via enum Powerstep01_1_TBlank_t
#define Powerstep01_1_CONF_PARAM_TBLANK_DEVICE_1     (Powerstep01_1_TBLANK_375ns)

/// Register : GATECFG2 - field : TDT
/// Duration of the dead time via enum Powerstep01_1_Tdt_t
#define Powerstep01_1_CONF_PARAM_TDT_DEVICE_1        (Powerstep01_1_TDT_125ns)

/******************************* Others *************************************/

/// Register : OCD_TH
/// Overcurrent threshold settings via enum Powerstep01_1_OcdTh_t
#define Powerstep01_1_CONF_PARAM_OCD_TH_DEVICE_1 (Powerstep01_1_OCD_TH_593_75mV) //6A

/// Register : CONFIG - field : OC_SD
/// Over current shutwdown enabling, enum Powerstep01_1_ConfigOcSd_t
#define Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_1 (Powerstep01_1_CONFIG_OC_SD_ENABLE)

/// Register : STALL_TH
/// Stall threshold settings in mV, range 31.25mV to 1000mV
#define Powerstep01_1_CONF_PARAM_STALL_TH_DEVICE_1 (531.25)

/// Register : ALARM_EN
/// Alarm settings via bitmap enum Powerstep01_1_AlarmEn_t
#define Powerstep01_1_CONF_PARAM_ALARM_EN_DEVICE_1 (Powerstep01_1_ALARM_EN_OVERCURRENT | \
                                                  Powerstep01_1_ALARM_EN_THERMAL_SHUTDOWN |  \
                                                  Powerstep01_1_ALARM_EN_THERMAL_WARNING |  \
                                                  Powerstep01_1_ALARM_EN_UVLO |  \
                                                  Powerstep01_1_ALARM_EN_STALL_DETECTION |  \
                                                  Powerstep01_1_ALARM_EN_SW_TURN_ON | \
                                                  Powerstep01_1_ALARM_EN_WRONG_NPERF_CMD)

/// Register : CONFIG - field : SW_MODE
/// External switch hard stop interrupt mode, enum Powerstep01_1_ConfigSwMode_t
#define Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_1 (Powerstep01_1_CONFIG_SW_USER) //2022.4.8

/// Register : STEP_MODE - field : STEP_MODE
/// Step mode settings via enum Powerstep01_1_StepSel_t
#define Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_1 (STEP_MODE_HALF)

/// Register : STEP_MODE - field : CM_VM
/// Current mode or Voltage mode via enum Powerstep01_1_CmVm_t
#define Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_1 (Powerstep01_1_CM_VM_CURRENT)

/// Register : STEP_MODE - Field : SYNC_MODE and SYNC_EN
/// Synch. Mode settings via enum Powerstep01_1_SyncSel_t
#define Powerstep01_1_CONF_PARAM_SYNC_MODE_DEVICE_1 (Powerstep01_1_SYNC_SEL_DISABLED)

/// Register : CONFIG - field : OSC_CLK_SEL
/// Clock setting , enum Powerstep01_1_ConfigOscMgmt_t
#define Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_1 (Powerstep01_1_CONFIG_INT_16MHZ_OSCOUT_8MHZ)

/// Register : GATECFG1 - field : WD_EN
/// External clock watchdog, enum Powerstep01_1_WdEn_t
#define Powerstep01_1_CONF_PARAM_WD_EN_DEVICE_1 (Powerstep01_1_WD_EN_DISABLE)

/****************************************************************************/
/* Device 2      袜筒升降 (有编码器)                                         */
/****************************************************************************/

/**************************** Speed Profile *********************************/
/// Register : ACC
/// Acceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_1_CONF_PARAM_ACC_DEVICE_2 (10000)              //大概ACC=40时加速度为582steps/s^2
#define Powerstep01_1_rmin2_Par_ACC_DEVICE_2 (2000)                // 范围 4.365(r/min/s) ~ 17881(r/min/s)
/// Register : DEC
/// Deceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_1_CONF_PARAM_DEC_DEVICE_2 (5820)
#define Powerstep01_1_rmin2_Par_DEC_DEVICE_2 (2000)                // 范围 4.365(r/min/s) ~ 17881(r/min/s)

///Register : MAX_SPEED
/// Maximum speed in step/s, range 15.25 to 15610 steps/s
#define Powerstep01_1_CONF_PARAM_MAX_SPEED_DEVICE_2 (15600)
#define Powerstep01_1_rmin_Par_MAX_SPEED_DEVICE_2 (800)            ////范围：3(r/min) ~ 4683(r/min)

/// Register : MIN_SPEED
/// Minimum speed in step/s, range 0 to 976.3 steps/s
#define Powerstep01_1_CONF_PARAM_MIN_SPEED_DEVICE_2 (0)
#define Powerstep01_1_rmin_Par_MIN_SPEED_DEVICE_2 (60)         //    0 ~ 293 (r/min)

/// Register : FS_SPD
/// Full step speed in step/s, range 7.63 to 15625 steps/s
#define Powerstep01_1_CONF_PARAM_FS_SPD_DEVICE_2 (4000)   //2025.6.12   244.16

/// Register : FS_SPD - field : BOOST_MODE
/// Boost of the amplitude square wave, enum Powerstep01_1_BoostMode_t
#define Powerstep01_1_CONF_PARAM_BOOST_MODE_DEVICE_2 (Powerstep01_1_BOOST_MODE_OFF)


/************************ Voltage mode parameters  **************************/
/// Register : KVAL_ACC
/// Acceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_ACC_DEVICE_2 (16.02)

/// Register : KVAL_DEC
/// Deceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_DEC_DEVICE_2 (16.02)

/// Register : KVAL_RUN
/// Run duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_RUN_DEVICE_2 (16.02)

/// Register : KVAL_HOLD
/// Hold duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_HOLD_DEVICE_2 (16.02)

/// Register : CONFIG - field : EN_VSCOMP
/// Motor Supply Voltage Compensation enabling , enum Powerstep01_1_ConfigEnVscomp_t
#define Powerstep01_1_CONF_PARAM_VS_COMP_DEVICE_2 (Powerstep01_1_CONFIG_VS_COMP_DISABLE)

/// Register : MIN_SPEED - field : LSPD_OPT
/// Low speed optimization bit, enum Powerstep01_1_LspdOpt_t
#define Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_2 (Powerstep01_1_LSPD_OPT_OFF)

/// Register : K_THERM
/// Thermal compensation param, range 1 to 1.46875
#define Powerstep01_1_CONF_PARAM_K_THERM_DEVICE_2 (1)

/// Register : INT_SPEED
/// Intersect speed settings for BEMF compensation in steps/s, range 0 to 3906 steps/s
#define Powerstep01_1_CONF_PARAM_INT_SPD_DEVICE_2 (61.512)

/// Register : ST_SLP
/// BEMF start slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_ST_SLP_DEVICE_2 (0.03815)

/// Register : FN_SLP_ACC
/// BEMF final acc slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_FN_SLP_ACC_DEVICE_2 (0.06256)

/// Register : FN_SLP_DEC
/// BEMF final dec slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_FN_SLP_DEC_DEVICE_2 (0.06256)

/// Register : CONFIG - field : F_PWM_INT
/// PWM Frequency Integer division, enum Powerstep01_1_ConfigFPwmInt_t
#define Powerstep01_1_CONF_PARAM_PWM_DIV_DEVICE_2 (Powerstep01_1_CONFIG_PWM_DIV_2)

/// Register : CONFIG - field : F_PWM_DEC
/// PWM Frequency Integer Multiplier, enum Powerstep01_1_ConfigFPwmDec_t
#define Powerstep01_1_CONF_PARAM_PWM_MUL_DEVICE_2 (Powerstep01_1_CONFIG_PWM_MUL_1)

/******************** Advance current control parameters  *********************/


#ifdef Powerstep01
/// Register : TVAL_ACC
/// Acceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_ACC_DEVICE_2  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_2  (5)  //0 ~ 10 A

/// Register : TVAL_DEC
/// Deceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_DEC_DEVICE_2  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_2  (5)  //0 ~ 10 A

/// Register : TVAL_RUN
/// Running torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_RUN_DEVICE_2  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_2  (5)  //0 ~ 10 A

/// Register : TVAL_HOLD
/// Holding torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_HOLD_DEVICE_2 (250)
#define Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_2  (1.5)  //0 ~ 10 A  2023.12.23  2024.3.9


#else    //L6472

//TVAL_ACC
#define Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_2  (3)  //0 ~ 4 A
//TVAL_DEC
#define Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_2  (3)  //0 ~ 4 A
//TVAL_RUN
#define Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_2 (3)  //0 ~ 4 A
//TVAL_HOLD
#define Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_2  (0.5)  //0 ~ 4 A

#endif

/// Register : CONFIG - field : EN_TQREG
/// External torque regulation enabling , enum Powerstep01_1_ConfigEnTqReg_t
#define Powerstep01_1_CONF_PARAM_TQ_REG_DEVICE_2 (Powerstep01_1_CONFIG_TQ_REG_TVAL_USED)

/// Register : CONFIG - field : PRED_EN
/// Predictive current enabling , enum Powerstep01_1_ConfigPredEn_t
#define Powerstep01_1_CONF_PARAM_PRED_EN_DEVICE_2 (Powerstep01_1_CONFIG_PRED_DISABLE)

///  Register : TON_MIN
///  Minimum on-time in us, range 0.5us to 64us
#define Powerstep01_1_CONF_PARAM_TON_MIN_DEVICE_2 (3.0)

/// Register : TOFF_MIN
///  Minimum off-time in us, range 0.5us to 64us
#define Powerstep01_1_CONF_PARAM_TOFF_MIN_DEVICE_2 (21.0)

/// Register : T_FAST - field: TOFF_FAST
/// Maximum fast decay time , enum Powerstep01_1_ToffFast_t

#ifdef Powerstep01

#define Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_2  (Powerstep01_1_TOFF_FAST_8us)

#else //L6472

#define Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_2  (Powerstep01_1_TOFF_FAST_5us)

#endif

/// Register : T_FAST - field: FAST_STEP
///  Maximum fall step time , enum Powerstep01_1_FastStep_t
#define Powerstep01_1_CONF_PARAM_FAST_STEP_DEVICE_2  (Powerstep01_1_FAST_STEP_12us)

/// Register : CONFIG - field : TSW
/// Switching period, enum Powerstep01_1_ConfigTsw_t
#define Powerstep01_1_CONF_PARAM_TSW_DEVICE_2 (Powerstep01_1_CONFIG_TSW_020us)

/****************************** Gate Driving **********************************/

/// Register : GATECFG1 - field : IGATE
/// Gate sink/source current via enum Powerstep01_1_Igate_t
#define Powerstep01_1_CONF_PARAM_IGATE_DEVICE_2      (Powerstep01_1_IGATE_64mA)

/// Register : CONFIG - field : VCCVAL
/// VCC Val, enum Powerstep01_1_ConfigVccVal_t
#define Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_2 (Powerstep01_1_CONFIG_VCCVAL_15V)

/// Register : CONFIG - field : UVLOVAL
/// UVLO Threshold via Powerstep01_1_ConfigUvLoVal_t
#define Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_2    (Powerstep01_1_CONFIG_UVLOVAL_LOW)

/// Register : GATECFG1 - field : TBOOST
/// Duration of the overboost phase during gate turn-off via enum Powerstep01_1_Tboost_t
#define Powerstep01_1_CONF_PARAM_TBOOST_DEVICE_2     (Powerstep01_1_TBOOST_0ns)

/// Register : GATECFG1 - field : TCC
/// Controlled current time via enum Powerstep01_1_Tcc_t
#define Powerstep01_1_CONF_PARAM_TCC_DEVICE_2        (Powerstep01_1_TCC_500ns)

/// Duration of the blanking time via enum Powerstep01_1_TBlank_t
#define Powerstep01_1_CONF_PARAM_TBLANK_DEVICE_2     (Powerstep01_1_TBLANK_375ns)

/// Register : GATECFG2 - field : TDT
/// Duration of the dead time via enum Powerstep01_1_Tdt_t
#define Powerstep01_1_CONF_PARAM_TDT_DEVICE_2        (Powerstep01_1_TDT_125ns)

/******************************* Others *************************************/

/// Register : OCD_TH
/// Overcurrent threshold settings via enum Powerstep01_1_OcdTh_t
#define Powerstep01_1_CONF_PARAM_OCD_TH_DEVICE_2 (Powerstep01_1_OCD_TH_593_75mV)  //6A

/// Register : CONFIG - field : OC_SD
/// Over current shutwdown enabling, enum Powerstep01_1_ConfigOcSd_t
#define Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_2 (Powerstep01_1_CONFIG_OC_SD_ENABLE)

/// Register : STALL_TH
/// Stall threshold settings in mV, range 31.25mV to 1000mV
#define Powerstep01_1_CONF_PARAM_STALL_TH_DEVICE_2 (531.25)

/// Register : ALARM_EN
/// Alarm settings via bitmap enum Powerstep01_1_AlarmEn_t
#define Powerstep01_1_CONF_PARAM_ALARM_EN_DEVICE_2 (Powerstep01_1_ALARM_EN_OVERCURRENT | \
                                                  Powerstep01_1_ALARM_EN_THERMAL_SHUTDOWN |  \
                                                  Powerstep01_1_ALARM_EN_THERMAL_WARNING |  \
                                                  Powerstep01_1_ALARM_EN_UVLO |  \
                                                  Powerstep01_1_ALARM_EN_STALL_DETECTION |  \
                                                  Powerstep01_1_ALARM_EN_SW_TURN_ON | \
                                                  Powerstep01_1_ALARM_EN_WRONG_NPERF_CMD)

/// Register : CONFIG - field : SW_MODE
/// External switch hard stop interrupt mode, enum Powerstep01_1_ConfigSwMode_t
#define Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_2 (Powerstep01_1_CONFIG_SW_USER) //2022.4.8

/// Register : STEP_MODE - field : STEP_MODE
/// Step mode settings via enum Powerstep01_1_StepSel_t
#define Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_2 (STEP_MODE_HALF)

/// Register : STEP_MODE - field : CM_VM
/// Current mode or Voltage mode via enum Powerstep01_1_CmVm_t
#define Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_2 (Powerstep01_1_CM_VM_CURRENT)

/// Register : STEP_MODE - Field : SYNC_MODE and SYNC_EN
/// Synch. Mode settings via enum Powerstep01_1_SyncSel_t
#define Powerstep01_1_CONF_PARAM_SYNC_MODE_DEVICE_2 (Powerstep01_1_SYNC_SEL_DISABLED)

/// Register : CONFIG - field : OSC_CLK_SEL
/// Clock setting , enum Powerstep01_1_ConfigOscMgmt_t
#define Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_2 (Powerstep01_1_CONFIG_INT_16MHZ_OSCOUT_8MHZ)

/// Register : GATECFG1 - field : WD_EN
/// External clock watchdog, enum Powerstep01_1_WdEn_t
#define Powerstep01_1_CONF_PARAM_WD_EN_DEVICE_2 (Powerstep01_1_WD_EN_DISABLE)

/****************************************************************************/
/* Device 3            抓手上下                                             */
/****************************************************************************/

/**************************** Speed Profile *********************************/
/// Register : ACC
/// Acceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_1_CONF_PARAM_ACC_DEVICE_3 (10000)              //大概ACC=40时加速度为582steps/s^2
#define Powerstep01_1_rmin2_Par_ACC_DEVICE_3 (2500)                // ·??§ 4.365(r/min/s) ~ 17881(r/min/s)
/// Register : DEC
/// Deceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_1_CONF_PARAM_DEC_DEVICE_3 (5820)
#define Powerstep01_1_rmin2_Par_DEC_DEVICE_3 (10000)                 // ·??§ 4.365(r/min/s) ~ 17881(r/min/s)

///Register : MAX_SPEED
/// Maximum speed in step/s, range 15.25 to 15610 steps/s
#define Powerstep01_1_CONF_PARAM_MAX_SPEED_DEVICE_3 (15600)
#define Powerstep01_1_rmin_Par_MAX_SPEED_DEVICE_3 (600)            ////范围：3(r/min) ~ 4683(r/min)

/// Register : MIN_SPEED
/// Minimum speed in step/s, range 0 to 976.3 steps/s
#define Powerstep01_1_CONF_PARAM_MIN_SPEED_DEVICE_3 (0)
#define Powerstep01_1_rmin_Par_MIN_SPEED_DEVICE_3 (60)         //    0 ~ 293 (r/min)


/// Register : FS_SPD
/// Full step speed in step/s, range 7.63 to 15625 steps/s
#define Powerstep01_1_CONF_PARAM_FS_SPD_DEVICE_3 (7500)

/// Register : FS_SPD - field : BOOST_MODE
/// Boost of the amplitude square wave, enum Powerstep01_1_BoostMode_t
#define Powerstep01_1_CONF_PARAM_BOOST_MODE_DEVICE_3 (Powerstep01_1_BOOST_MODE_OFF)


/************************ Voltage mode parameters  **************************/
/// Register : KVAL_ACC
/// Acceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_ACC_DEVICE_3 (16.02)

/// Register : KVAL_DEC
/// Deceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_DEC_DEVICE_3 (16.02)

/// Register : KVAL_RUN
/// Run duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_RUN_DEVICE_3 (16.02)

/// Register : KVAL_HOLD
/// Hold duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_1_CONF_PARAM_KVAL_HOLD_DEVICE_3 (16.02)

/// Register : CONFIG - field : EN_VSCOMP
/// Motor Supply Voltage Compensation enabling , enum Powerstep01_1_ConfigEnVscomp_t
#define Powerstep01_1_CONF_PARAM_VS_COMP_DEVICE_3 (Powerstep01_1_CONFIG_VS_COMP_DISABLE)

/// Register : MIN_SPEED - field : LSPD_OPT
/// Low speed optimization bit, enum Powerstep01_1_LspdOpt_t
#define Powerstep01_1_CONF_PARAM_LSPD_BIT_DEVICE_3 (Powerstep01_1_LSPD_OPT_OFF)

/// Register : K_THERM
/// Thermal compensation param, range 1 to 1.46875
#define Powerstep01_1_CONF_PARAM_K_THERM_DEVICE_3 (1)

/// Register : INT_SPEED
/// Intersect speed settings for BEMF compensation in steps/s, range 0 to 3906 steps/s
#define Powerstep01_1_CONF_PARAM_INT_SPD_DEVICE_3 (61.512)

/// Register : ST_SLP
/// BEMF start slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_ST_SLP_DEVICE_3 (0.03815)

/// Register : FN_SLP_ACC
/// BEMF final acc slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_FN_SLP_ACC_DEVICE_3 (0.06256)

/// Register : FN_SLP_DEC
/// BEMF final dec slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_1_CONF_PARAM_FN_SLP_DEC_DEVICE_3 (0.06256)

/// Register : CONFIG - field : F_PWM_INT
/// PWM Frequency Integer division, enum Powerstep01_1_ConfigFPwmInt_t
#define Powerstep01_1_CONF_PARAM_PWM_DIV_DEVICE_3 (Powerstep01_1_CONFIG_PWM_DIV_2)

/// Register : CONFIG - field : F_PWM_DEC
/// PWM Frequency Integer Multiplier, enum Powerstep01_1_ConfigFPwmDec_t
#define Powerstep01_1_CONF_PARAM_PWM_MUL_DEVICE_3 (Powerstep01_1_CONFIG_PWM_MUL_1)

/******************** Advance current control parameters  *********************/

#ifdef Powerstep01
/// Register : TVAL_ACC
/// Acceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_ACC_DEVICE_3  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_3  (5)  //0 ~ 10 A

/// Register : TVAL_DEC
/// Deceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_DEC_DEVICE_3  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_3  (5)  //0 ~ 10 A

/// Register : TVAL_RUN
/// Running torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_RUN_DEVICE_3  (400)
#define Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_3  (5)  //0 ~ 10 A

/// Register : TVAL_HOLD
/// Holding torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_1_CONF_PARAM_TVAL_HOLD_DEVICE_3 (250)
#define Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_3  (1)  //0 ~ 10 A   2024.3.9  0.5-1

#else    //L6472

//TVAL_ACC
#define Powerstep01_1_Current_to_PARAM_TVAL_ACC_DEVICE_3  (3)  //0 ~ 4 A
//TVAL_DEC
#define Powerstep01_1_Current_to_PARAM_TVAL_DEC_DEVICE_3  (3)  //0 ~ 4 A
//TVAL_RUN
#define Powerstep01_1_Current_to_PARAM_TVAL_RUN_DEVICE_3 (3)  //0 ~ 4 A
//TVAL_HOLD
#define Powerstep01_1_Current_to_PARAM_TVAL_HOLD_DEVICE_3  (0.5)  //0 ~ 4 A

#endif


/// Register : CONFIG - field : EN_TQREG     电阻采样调节电流
/// External torque regulation enabling , enum Powerstep01_1_ConfigEnTqReg_t
#define Powerstep01_1_CONF_PARAM_TQ_REG_DEVICE_3 (Powerstep01_1_CONFIG_TQ_REG_TVAL_USED)

/// Register : CONFIG - field : PRED_EN    预测电流
/// Predictive current enabling , enum Powerstep01_1_ConfigPredEn_t
#define Powerstep01_1_CONF_PARAM_PRED_EN_DEVICE_3 (Powerstep01_1_CONFIG_PRED_DISABLE)

///  Register : TON_MIN
///  Minimum on-time in us, range 0.5us to 64us
#define Powerstep01_1_CONF_PARAM_TON_MIN_DEVICE_3 (3.0)

/// Register : TOFF_MIN
///  Minimum off-time in us, range 0.5us to 64us
#define Powerstep01_1_CONF_PARAM_TOFF_MIN_DEVICE_3 (21.0)

/// Register : T_FAST - field: TOFF_FAST
/// Maximum fast decay time , enum Powerstep01_1_ToffFast_t
#ifdef Powerstep01

  #define Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_3  (Powerstep01_1_TOFF_FAST_8us)

#else //L6472

  #define Powerstep01_1_CONF_PARAM_TOFF_FAST_DEVICE_3  (Powerstep01_1_TOFF_FAST_5us)

#endif

/// Register : T_FAST - field: FAST_STEP
///  Maximum fall step time , enum Powerstep01_1_FastStep_t
#define Powerstep01_1_CONF_PARAM_FAST_STEP_DEVICE_3  (Powerstep01_1_FAST_STEP_12us)

/// Register : CONFIG - field : TSW
/// Switching period, enum Powerstep01_1_ConfigTsw_t
#define Powerstep01_1_CONF_PARAM_TSW_DEVICE_3 (Powerstep01_1_CONFIG_TSW_020us)

/****************************** Gate Driving **********************************/

/// Register : GATECFG1 - field : IGATE
/// Gate sink/source current via enum Powerstep01_1_Igate_t
#define Powerstep01_1_CONF_PARAM_IGATE_DEVICE_3      (Powerstep01_1_IGATE_64mA)

/// Register : CONFIG - field : VCCVAL
/// VCC Val, enum Powerstep01_1_ConfigVccVal_t
#define Powerstep01_1_CONF_PARAM_VCCVAL_DEVICE_3 (Powerstep01_1_CONFIG_VCCVAL_15V)

/// Register : CONFIG - field : UVLOVAL
/// UVLO Threshold via Powerstep01_1_ConfigUvLoVal_t
#define Powerstep01_1_CONF_PARAM_UVLOVAL_DEVICE_3    (Powerstep01_1_CONFIG_UVLOVAL_LOW)

/// Register : GATECFG1 - field : TBOOST
/// Duration of the overboost phase during gate turn-off via enum Powerstep01_1_Tboost_t
#define Powerstep01_1_CONF_PARAM_TBOOST_DEVICE_3     (Powerstep01_1_TBOOST_0ns)

/// Register : GATECFG1 - field : TCC
/// Controlled current time via enum Powerstep01_1_Tcc_t
#define Powerstep01_1_CONF_PARAM_TCC_DEVICE_3        (Powerstep01_1_TCC_500ns)

/// Duration of the blanking time via enum Powerstep01_1_TBlank_t
#define Powerstep01_1_CONF_PARAM_TBLANK_DEVICE_3     (Powerstep01_1_TBLANK_375ns)

/// Register : GATECFG2 - field : TDT
/// Duration of the dead time via enum Powerstep01_1_Tdt_t
#define Powerstep01_1_CONF_PARAM_TDT_DEVICE_3        (Powerstep01_1_TDT_125ns)

/******************************* Others *************************************/

/// Register : OCD_TH
/// Overcurrent threshold settings via enum Powerstep01_1_OcdTh_t
#define Powerstep01_1_CONF_PARAM_OCD_TH_DEVICE_3 (Powerstep01_1_OCD_TH_593_75mV)  //6A

/// Register : CONFIG - field : OC_SD
/// Over current shutwdown enabling, enum Powerstep01_1_ConfigOcSd_t
#define Powerstep01_1_CONF_PARAM_OC_SD_DEVICE_3 (Powerstep01_1_CONFIG_OC_SD_ENABLE)

/// Register : STALL_TH
/// Stall threshold settings in mV, range 31.25mV to 1000mV
#define Powerstep01_1_CONF_PARAM_STALL_TH_DEVICE_3 (531.25)

/// Register : ALARM_EN
/// Alarm settings via bitmap enum Powerstep01_1_AlarmEn_t
#define Powerstep01_1_CONF_PARAM_ALARM_EN_DEVICE_3 (Powerstep01_1_ALARM_EN_OVERCURRENT | \
                                                  Powerstep01_1_ALARM_EN_THERMAL_SHUTDOWN |  \
                                                  Powerstep01_1_ALARM_EN_THERMAL_WARNING |  \
                                                  Powerstep01_1_ALARM_EN_UVLO |  \
                                                  Powerstep01_1_ALARM_EN_STALL_DETECTION |  \
                                                  Powerstep01_1_ALARM_EN_SW_TURN_ON | \
                                                  Powerstep01_1_ALARM_EN_WRONG_NPERF_CMD)

/// Register : CONFIG - field : SW_MODE
/// External switch hard stop interrupt mode, enum Powerstep01_1_ConfigSwMode_t
#define Powerstep01_1_CONF_PARAM_SW_MODE_DEVICE_3 (Powerstep01_1_CONFIG_SW_USER) //2022.4.8 Powerstep01_1_CONFIG_SW_USER

/// Register : STEP_MODE - field : STEP_MODE
/// Step mode settings via enum Powerstep01_1_StepSel_t
#define Powerstep01_1_CONF_PARAM_STEP_MODE_DEVICE_3 (STEP_MODE_HALF)

/// Register : STEP_MODE - field : CM_VM
/// Current mode or Voltage mode via enum Powerstep01_1_CmVm_t
#define Powerstep01_1_CONF_PARAM_CM_VM_DEVICE_3 (Powerstep01_1_CM_VM_CURRENT)

/// Register : STEP_MODE - Field : SYNC_MODE and SYNC_EN
/// Synch. Mode settings via enum Powerstep01_1_SyncSel_t
#define Powerstep01_1_CONF_PARAM_SYNC_MODE_DEVICE_3 (Powerstep01_1_SYNC_SEL_DISABLED)

/// Register : CONFIG - field : OSC_CLK_SEL
/// Clock setting , enum Powerstep01_1_ConfigOscMgmt_t
#define Powerstep01_1_CONF_PARAM_CLOCK_SETTING_DEVICE_3 (Powerstep01_1_CONFIG_INT_16MHZ_OSCOUT_8MHZ) //2022.8.19

/// Register : GATECFG1 - field : WD_EN
/// External clock watchdog, enum Powerstep01_1_WdEn_t
#define Powerstep01_1_CONF_PARAM_WD_EN_DEVICE_3 (Powerstep01_1_WD_EN_DISABLE)









//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
//                                           第二路
//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<

//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

/****************************************************************************/
/*  SPI2 Device 0          摆臂左右 （有编码器）                             */
/****************************************************************************/

/**************************** Speed Profile *********************************/
/// Register : ACC
/// Acceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_2_CONF_PARAM_ACC_DEVICE_0 (10000)              //大概ACC=40时加速度为582steps/s^2
#define Powerstep01_2_rmin2_Par_ACC_DEVICE_0 (2500)                // 范围 4.365(r/min/s) ~ 17881(r/min/s)  2022.9.14  2000 改2500
/// Register : DEC
/// Deceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_2_CONF_PARAM_DEC_DEVICE_0 (5820)
#define Powerstep01_2_rmin2_Par_DEC_DEVICE_0 (2500)   //2000             // 范围 4.365(r/min/s) ~ 17881(r/min/s)

///Register : MAX_SPEED
/// Maximum speed in step/s, range 15.25 to 15610 steps/s
#define Powerstep01_2_CONF_PARAM_MAX_SPEED_DEVICE_0 (15600)
#define Powerstep01_2_rmin_Par_MAX_SPEED_DEVICE_0 (1200)            ////范围：3(r/min) ~ 4683(r/min)

/// Register : MIN_SPEED
/// Minimum speed in step/s, range 0 to 976.3 steps/s
#define Powerstep01_2_CONF_PARAM_MIN_SPEED_DEVICE_0 (0)
#define Powerstep01_2_rmin_Par_MIN_SPEED_DEVICE_0 (60)         //    0 ~ 293 (r/min)

/*******************************************************************************************/


/*******************************************************************************************/



/// Register : FS_SPD
/// Full step speed in step/s, range 7.63 to 15625 steps/s
#define Powerstep01_2_CONF_PARAM_FS_SPD_DEVICE_0 (4000)                     //全步模式速度阈值   //2025.6.12 244.16   

/// Register : FS_SPD - field : BOOST_MODE
/// Boost of the amplitude square wave, enum Powerstep01_2_BoostMode_t
#define Powerstep01_2_CONF_PARAM_BOOST_MODE_DEVICE_0 (Powerstep01_2_BOOST_MODE_OFF)  //BOOST位为0


/************************ Voltage mode parameters  **************************///电压模式下的参数设置，没有用到
/// Register : KVAL_ACC
/// Acceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_ACC_DEVICE_0 (16.02)

/// Register : KVAL_DEC
/// Deceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_DEC_DEVICE_0 (16.02)

/// Register : KVAL_RUN
/// Run duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_RUN_DEVICE_0 (16.02)

/// Register : KVAL_HOLD
/// Hold duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_HOLD_DEVICE_0 (16.02)

/************************ Voltage mode parameters  End**************************/

/// Register : CONFIG - field : EN_VSCOMP
/// Motor Supply Voltage Compensation enabling , enum Powerstep01_2_ConfigEnVscomp_t   //补偿电压是否使能()
#define Powerstep01_2_CONF_PARAM_VS_COMP_DEVICE_0 (Powerstep01_2_CONFIG_VS_COMP_DISABLE)

/// Register : MIN_SPEED - field : LSPD_OPT
/// Low speed optimization bit, enum Powerstep01_2_LspdOpt_t                          //低速优化位()
#define Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_0 (Powerstep01_2_LSPD_OPT_OFF)

/// Register : K_THERM
/// Thermal compensation param, range 1 to 1.46875                                    //热补偿参数()
#define Powerstep01_2_CONF_PARAM_K_THERM_DEVICE_0 (1)

/// Register : INT_SPEED
/// Intersect speed settings for BEMF compensation in steps/s, range 0 to 3906 steps/s //反电动势补偿()
#define Powerstep01_2_CONF_PARAM_INT_SPD_DEVICE_0 (61.512)

/// Register : ST_SLP
/// BEMF start slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step //反电势补偿的反电势起始斜率设置()
#define Powerstep01_2_CONF_PARAM_ST_SLP_DEVICE_0 (0.03815)

/// Register : FN_SLP_ACC
/// BEMF final acc slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_FN_SLP_ACC_DEVICE_0 (0.06256)

/// Register : FN_SLP_DEC
/// BEMF final dec slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_FN_SLP_DEC_DEVICE_0 (0.06256)

/// Register : CONFIG - field : F_PWM_INT
/// PWM Frequency Integer division, enum Powerstep01_2_ConfigFPwmInt_t              //PWM分频系数
#define Powerstep01_2_CONF_PARAM_PWM_DIV_DEVICE_0 (Powerstep01_2_CONFIG_PWM_DIV_2)  //2020.2.24  Powerstep01_2_CONFIG_PWM_DIV_2

/// Register : CONFIG - field : F_PWM_DEC
/// PWM Frequency Integer Multiplier, enum Powerstep01_2_ConfigFPwmDec_t            //PWM频率倍增器
#define Powerstep01_2_CONF_PARAM_PWM_MUL_DEVICE_0 (Powerstep01_2_CONFIG_PWM_MUL_1)

/******************** Advance current control parameters  *********************/

#ifdef Powerstep01
/// Register : TVAL_ACC
/// Acceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_ACC_DEVICE_0  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_0  (5.5)  //0 ~ 10 A

/// Register : TVAL_DEC
/// Deceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_DEC_DEVICE_0  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_0  (5.5)  //0 ~ 10 A

/// Register : TVAL_RUN
/// Running torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_RUN_DEVICE_0  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_0  (5.0)  //0 ~ 10 A

/// Register : TVAL_HOLD
/// Holding torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_HOLD_DEVICE_0 (250)
#define Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_0  (1)  //0 ~ 10 A  0.5

#else    //L6472

//TVAL_ACC
#define Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_0  (3)  //0 ~ 4 A
//TVAL_DEC
#define Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_0  (3)  //0 ~ 4 A
//TVAL_RUN
#define Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_0 (3)  //0 ~ 4 A
//TVAL_HOLD
#define Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_0  (0.5)  //0 ~ 4 A

#endif

/******************** *********************************** *********************/



/// Register : CONFIG - field : EN_TQREG
/// External torque regulation enabling , enum Powerstep01_2_ConfigEnTqReg_t
#define Powerstep01_2_CONF_PARAM_TQ_REG_DEVICE_0 (Powerstep01_2_CONFIG_TQ_REG_TVAL_USED)

/// Register : CONFIG - field : PRED_EN
/// Predictive current enabling , enum Powerstep01_2_ConfigPredEn_t  Powerstep01_2_CONFIG_PRED_DISABLE
#define Powerstep01_2_CONF_PARAM_PRED_EN_DEVICE_0 (Powerstep01_2_CONFIG_PRED_DISABLE) //2022.8.15  Powerstep01_2_CONFIG_PRED_ENABLE

///  Register : TON_MIN
///  Minimum on-time in us, range 0.5us to 64us
#define Powerstep01_2_CONF_PARAM_TON_MIN_DEVICE_0 (3.0)

/// Register : TOFF_MIN
///  Minimum off-time in us, range 0.5us to 64us
#define Powerstep01_2_CONF_PARAM_TOFF_MIN_DEVICE_0 (21.0)

/// Register : T_FAST - field: TOFF_FAST
/// Maximum fast decay time , enum Powerstep01_2_ToffFast_t
#ifdef Powerstep01

#define Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_0  (Powerstep01_1_TOFF_FAST_8us)

#else //L6472

#define Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_0  (Powerstep01_1_TOFF_FAST_5us)

#endif

/// Register : T_FAST - field: FAST_STEP
///  Maximum fall step time , enum Powerstep01_2_FastStep_t
#define Powerstep01_2_CONF_PARAM_FAST_STEP_DEVICE_0  (Powerstep01_2_FAST_STEP_12us)

/// Register : CONFIG - field : TSW
/// Switching period, enum Powerstep01_2_ConfigTsw_t
#define Powerstep01_2_CONF_PARAM_TSW_DEVICE_0 (Powerstep01_2_CONFIG_TSW_020us) //2022.8.30

/****************************** Gate Driving **********************************/

/// Register : GATECFG1 - field : IGATE
/// Gate sink/source current via enum Powerstep01_2_Igate_t
#define Powerstep01_2_CONF_PARAM_IGATE_DEVICE_0      (Powerstep01_2_IGATE_32mA)

/// Register : CONFIG - field : VCCVAL
/// VCC Val, enum Powerstep01_2_ConfigVccVal_t
#define Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_0 (Powerstep01_2_CONFIG_VCCVAL_15V)

/// Register : CONFIG - field : UVLOVAL
/// UVLO Threshold via Powerstep01_2_ConfigUvLoVal_t
#define Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_0    (Powerstep01_2_CONFIG_UVLOVAL_LOW)

/// Register : GATECFG1 - field : TBOOST
/// Duration of the overboost phase during gate turn-off via enum Powerstep01_2_Tboost_t
#define Powerstep01_2_CONF_PARAM_TBOOST_DEVICE_0     (Powerstep01_2_TBOOST_0ns)

/// Register : GATECFG1 - field : TCC
/// Controlled current time via enum Powerstep01_2_Tcc_t
#define Powerstep01_2_CONF_PARAM_TCC_DEVICE_0        (Powerstep01_2_TCC_875ns) //2022.8.15  Powerstep01_2_TCC_875ns

/// Duration of the blanking time via enum Powerstep01_2_TBlank_t
#define Powerstep01_2_CONF_PARAM_TBLANK_DEVICE_0     (Powerstep01_2_TBLANK_250ns) //2022.8.15   Powerstep01_2_TBLANK_250ns

/// Register : GATECFG2 - field : TDT
/// Duration of the dead time via enum Powerstep01_2_Tdt_t
#define Powerstep01_2_CONF_PARAM_TDT_DEVICE_0        (Powerstep01_2_TDT_125ns)

/******************************* Others *************************************/

/// Register : OCD_TH
/// Overcurrent threshold settings via enum Powerstep01_2_OcdTh_t
#define Powerstep01_2_CONF_PARAM_OCD_TH_DEVICE_0 (Powerstep01_1_OCD_TH_593_75mV)//电流阈值281.25mv  6A

/// Register : CONFIG - field : OC_SD
/// Over current shutwdown enabling, enum Powerstep01_2_ConfigOcSd_t
#define Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_0 (Powerstep01_2_CONFIG_OC_SD_ENABLE) //2022.8.12  Powerstep01_2_CONFIG_OC_SD_DISABLE

/// Register : STALL_TH for 电压模式
/// Stall threshold settings in mV, range 31.25mV to 1000mV
#define Powerstep01_2_CONF_PARAM_STALL_TH_DEVICE_0 (531.25)

/// Register : ALARM_EN
/// Alarm settings via bitmap enum Powerstep01_2_AlarmEn_t
#define Powerstep01_2_CONF_PARAM_ALARM_EN_DEVICE_0 (Powerstep01_2_ALARM_EN_OVERCURRENT | \
                                                  Powerstep01_2_ALARM_EN_THERMAL_SHUTDOWN |  \
                                                  Powerstep01_2_ALARM_EN_THERMAL_WARNING |  \
                                                  Powerstep01_2_ALARM_EN_UVLO |  \
                                                  Powerstep01_2_ALARM_EN_STALL_DETECTION |  \
                                                  Powerstep01_2_ALARM_EN_SW_TURN_ON | \
                                                  Powerstep01_2_ALARM_EN_WRONG_NPERF_CMD)

/// Register : CONFIG - field : SW_MODE
/// External switch hard stop interrupt mode, enum Powerstep01_2_ConfigSwMode_t
#define Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_0 (Powerstep01_2_CONFIG_SW_USER) //2022.4.8  2022.8.9  Powerstep01_2_CONFIG_SW_USER

/// Register : STEP_MODE - field : STEP_MODE
/// Step mode settings via enum motorStepMode_t
#define Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_0 (STEP_MODE_HALF) //2020.2.24  STEP_MODE_1_16

/// Register : STEP_MODE - field : CM_VM
/// Current mode or Voltage mode via enum Powerstep01_2_CmVm_t
#define Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_0 (Powerstep01_2_CM_VM_CURRENT)

/// Register : STEP_MODE - Field : SYNC_MODE and SYNC_EN
/// Synch. Mode settings via enum Powerstep01_2_SyncSel_t
#define Powerstep01_2_CONF_PARAM_SYNC_MODE_DEVICE_0 (Powerstep01_2_SYNC_SEL_DISABLED)

/// Register : CONFIG - field : OSC_CLK_SEL
/// Clock setting , enum Powerstep01_2_ConfigOscMgmt_t
#define Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_0 (Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_8MHZ)

/// Register : GATECFG1 - field : WD_EN
/// External clock watchdog, enum Powerstep01_2_WdEn_t
#define Powerstep01_2_CONF_PARAM_WD_EN_DEVICE_0 (Powerstep01_2_WD_EN_DISABLE)






/****************************************************************************/
/* Device 1      摆臂上下 （有编码器）                                       */
/****************************************************************************/

/**************************** Speed Profile *********************************/

/// Register : ACC
/// Acceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_2_CONF_PARAM_ACC_DEVICE_1 (10000)              //大概ACC=40时加速度为582steps/s^2
#define Powerstep01_2_rmin2_Par_ACC_DEVICE_1 (2000)                // ·??§ 4.365(r/min/s) ~ 17881(r/min/s)
/// Register : DEC
/// Deceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_2_CONF_PARAM_DEC_DEVICE_1 (5820)
#define Powerstep01_2_rmin2_Par_DEC_DEVICE_1 (2000)                // ·??§ 4.365(r/min/s) ~ 17881(r/min/s)

///Register : MAX_SPEED
/// Maximum speed in step/s, range 15.25 to 15610 steps/s
#define Powerstep01_2_CONF_PARAM_MAX_SPEED_DEVICE_1 (15600)
#define Powerstep01_2_rmin_Par_MAX_SPEED_DEVICE_1 (800)            ////范围：3(r/min) ~ 4683(r/min)

/// Register : MIN_SPEED
/// Minimum speed in step/s, range 0 to 976.3 steps/s
#define Powerstep01_2_CONF_PARAM_MIN_SPEED_DEVICE_1 (0)
#define Powerstep01_2_rmin_Par_MIN_SPEED_DEVICE_1 (120)         //    0 ~ 293 (r/min)

/// Register : FS_SPD
/// Full step speed in step/s, range 7.63 to 15625 steps/s
#define Powerstep01_2_CONF_PARAM_FS_SPD_DEVICE_1 (4000)      //2025.6.12  244.16

/// Register : FS_SPD - field : BOOST_MODE
/// Boost of the amplitude square wave, enum Powerstep01_2_BoostMode_t
#define Powerstep01_2_CONF_PARAM_BOOST_MODE_DEVICE_1 (Powerstep01_2_BOOST_MODE_OFF)

/************************ Voltage mode parameters  **************************/
/// Register : KVAL_ACC
/// Acceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_ACC_DEVICE_1 (16.02)

/// Register : KVAL_DEC
/// Deceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_DEC_DEVICE_1 (16.02)

/// Register : KVAL_RUN
/// Run duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_RUN_DEVICE_1 (16.02)

/// Register : KVAL_HOLD
/// Hold duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_HOLD_DEVICE_1 (16.02)

/// Register : CONFIG - field : EN_VSCOMP
/// Motor Supply Voltage Compensation enabling , enum Powerstep01_2_ConfigEnVscomp_t
#define Powerstep01_2_CONF_PARAM_VS_COMP_DEVICE_1 (Powerstep01_2_CONFIG_VS_COMP_DISABLE)

/// Register : MIN_SPEED - field : LSPD_OPT
/// Low speed optimization bit, enum Powerstep01_2_LspdOpt_t
#define Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_1 (Powerstep01_2_LSPD_OPT_OFF)

/// Register : K_THERM
/// Thermal compensation param, range 1 to 1.46875
#define Powerstep01_2_CONF_PARAM_K_THERM_DEVICE_1 (1)

/// Register : INT_SPEED
/// Intersect speed settings for BEMF compensation in steps/s, range 0 to 3906 steps/s
#define Powerstep01_2_CONF_PARAM_INT_SPD_DEVICE_1 (61.512)

/// Register : ST_SLP
/// BEMF start slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_ST_SLP_DEVICE_1 (0.03815)

/// Register : FN_SLP_ACC
/// BEMF final acc slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_FN_SLP_ACC_DEVICE_1 (0.06256)

/// Register : FN_SLP_DEC
/// BEMF final dec slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_FN_SLP_DEC_DEVICE_1 (0.06256)

/// Register : CONFIG - field : F_PWM_INT
/// PWM Frequency Integer division, enum Powerstep01_2_ConfigFPwmInt_t
#define Powerstep01_2_CONF_PARAM_PWM_DIV_DEVICE_1 (Powerstep01_2_CONFIG_PWM_DIV_2)

/// Register : CONFIG - field : F_PWM_DEC
/// PWM Frequency Integer Multiplier, enum Powerstep01_2_ConfigFPwmDec_t
#define Powerstep01_2_CONF_PARAM_PWM_MUL_DEVICE_1 (Powerstep01_2_CONFIG_PWM_MUL_1)

/******************** Advance current control parameters  *********************/

#ifdef Powerstep01
/// Register : TVAL_ACC
/// Acceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_ACC_DEVICE_1  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_1  (5)  //0 ~ 10 A

/// Register : TVAL_DEC
/// Deceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_DEC_DEVICE_1  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_1  (5)  //0 ~ 10 A

/// Register : TVAL_RUN
/// Running torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_RUN_DEVICE_1  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_1  (5)  //0 ~ 10 A

/// Register : TVAL_HOLD
/// Holding torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_HOLD_DEVICE_1 (250)
#define Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_1  (0.5)  //0 ~ 10 A

#else    //L6472

//TVAL_ACC
#define Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_1  (3)  //0 ~ 4 A
//TVAL_DEC
#define Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_1  (3)  //0 ~ 4 A
//TVAL_RUN
#define Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_1 (3)  //0 ~ 4 A
//TVAL_HOLD
#define Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_1  (0.5)  //0 ~ 4 A

#endif

/// Register : CONFIG - field : EN_TQREG
/// External torque regulation enabling , enum Powerstep01_2_ConfigEnTqReg_t
#define Powerstep01_2_CONF_PARAM_TQ_REG_DEVICE_1 (Powerstep01_2_CONFIG_TQ_REG_TVAL_USED)

/// Register : CONFIG - field : PRED_EN
/// Predictive current enabling , enum Powerstep01_2_ConfigPredEn_t
#define Powerstep01_2_CONF_PARAM_PRED_EN_DEVICE_1 (Powerstep01_2_CONFIG_PRED_DISABLE)

///  Register : TON_MIN
///  Minimum on-time in us, range 0.5us to 64us
#define Powerstep01_2_CONF_PARAM_TON_MIN_DEVICE_1 (3.0)

/// Register : TOFF_MIN
///  Minimum off-time in us, range 0.5us to 64us
#define Powerstep01_2_CONF_PARAM_TOFF_MIN_DEVICE_1 (21.0)

/// Register : T_FAST - field: TOFF_FAST
/// Maximum fast decay time , enum Powerstep01_2_ToffFast_t
#ifdef Powerstep01

#define Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_1  (Powerstep01_1_TOFF_FAST_8us)

#else //L6472

#define Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_1  (Powerstep01_1_TOFF_FAST_5us)

#endif

/// Register : T_FAST - field: FAST_STEP
///  Maximum fall step time , enum Powerstep01_2_FastStep_t
#define Powerstep01_2_CONF_PARAM_FAST_STEP_DEVICE_1  (Powerstep01_2_FAST_STEP_12us)

/// Register : CONFIG - field : TSW
/// Switching period, enum Powerstep01_2_ConfigTsw_t
#define Powerstep01_2_CONF_PARAM_TSW_DEVICE_1 (Powerstep01_2_CONFIG_TSW_020us)

/****************************** Gate Driving **********************************/

/// Register : GATECFG1 - field : IGATE
/// Gate sink/source current via enum Powerstep01_2_Igate_t
#define Powerstep01_2_CONF_PARAM_IGATE_DEVICE_1      (Powerstep01_2_IGATE_32mA)  //2024.5.28  64

/// Register : CONFIG - field : VCCVAL
/// VCC Val, enum Powerstep01_2_ConfigVccVal_t
#define Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_1 (Powerstep01_2_CONFIG_VCCVAL_15V)

/// Register : CONFIG - field : UVLOVAL
/// UVLO Threshold via Powerstep01_2_ConfigUvLoVal_t
#define Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_1    (Powerstep01_2_CONFIG_UVLOVAL_LOW)

/// Register : GATECFG1 - field : TBOOST
/// Duration of the overboost phase during gate turn-off via enum Powerstep01_2_Tboost_t
#define Powerstep01_2_CONF_PARAM_TBOOST_DEVICE_1     (Powerstep01_2_TBOOST_0ns)

/// Register : GATECFG1 - field : TCC
/// Controlled current time via enum Powerstep01_2_Tcc_t
#define Powerstep01_2_CONF_PARAM_TCC_DEVICE_1        (Powerstep01_2_TCC_875ns)  //2024.5.28  500

/// Duration of the blanking time via enum Powerstep01_2_TBlank_t
#define Powerstep01_2_CONF_PARAM_TBLANK_DEVICE_1     (Powerstep01_2_TBLANK_250ns)  //2024.5.28   375

/// Register : GATECFG2 - field : TDT
/// Duration of the dead time via enum Powerstep01_2_Tdt_t
#define Powerstep01_2_CONF_PARAM_TDT_DEVICE_1        (Powerstep01_2_TDT_125ns)

/******************************* Others *************************************/

/// Register : OCD_TH
/// Overcurrent threshold settings via enum Powerstep01_2_OcdTh_t
#define Powerstep01_2_CONF_PARAM_OCD_TH_DEVICE_1 (Powerstep01_1_OCD_TH_593_75mV)  //6A

/// Register : CONFIG - field : OC_SD
/// Over current shutwdown enabling, enum Powerstep01_2_ConfigOcSd_t
#define Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_1 (Powerstep01_2_CONFIG_OC_SD_ENABLE) //2022.8.12 Powerstep01_2_CONFIG_OC_SD_DISABLE

/// Register : STALL_TH
/// Stall threshold settings in mV, range 31.25mV to 1000mV
#define Powerstep01_2_CONF_PARAM_STALL_TH_DEVICE_1 (531.25)

/// Register : ALARM_EN
/// Alarm settings via bitmap enum Powerstep01_2_AlarmEn_t
#define Powerstep01_2_CONF_PARAM_ALARM_EN_DEVICE_1 (Powerstep01_2_ALARM_EN_OVERCURRENT | \
                                                  Powerstep01_2_ALARM_EN_THERMAL_SHUTDOWN |  \
                                                  Powerstep01_2_ALARM_EN_THERMAL_WARNING |  \
                                                  Powerstep01_2_ALARM_EN_UVLO |  \
                                                  Powerstep01_2_ALARM_EN_STALL_DETECTION |  \
                                                  Powerstep01_2_ALARM_EN_SW_TURN_ON | \
                                                  Powerstep01_2_ALARM_EN_WRONG_NPERF_CMD)

/// Register : CONFIG - field : SW_MODE
/// External switch hard stop interrupt mode, enum Powerstep01_2_ConfigSwMode_t
#define Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_1 (Powerstep01_2_CONFIG_SW_USER) //2022.4.8

/// Register : STEP_MODE - field : STEP_MODE
/// Step mode settings via enum Powerstep01_2_StepSel_t
#define Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_1 (STEP_MODE_HALF)

/// Register : STEP_MODE - field : CM_VM
/// Current mode or Voltage mode via enum Powerstep01_2_CmVm_t
#define Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_1 (Powerstep01_2_CM_VM_CURRENT)

/// Register : STEP_MODE - Field : SYNC_MODE and SYNC_EN
/// Synch. Mode settings via enum Powerstep01_2_SyncSel_t
#define Powerstep01_2_CONF_PARAM_SYNC_MODE_DEVICE_1 (Powerstep01_2_SYNC_SEL_DISABLED)

/// Register : CONFIG - field : OSC_CLK_SEL
/// Clock setting , enum Powerstep01_2_ConfigOscMgmt_t
#define Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_1 (Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_8MHZ)

/// Register : GATECFG1 - field : WD_EN
/// External clock watchdog, enum Powerstep01_2_WdEn_t
#define Powerstep01_2_CONF_PARAM_WD_EN_DEVICE_1 (Powerstep01_2_WD_EN_DISABLE)

/****************************************************************************/
/* Device 2        翻盖电机                                                 */
/****************************************************************************/

/**************************** Speed Profile *********************************/
/// Register : ACC
/// Acceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_2_CONF_PARAM_ACC_DEVICE_2 (10000)              //大概ACC=40时加速度为582steps/s^2
#define Powerstep01_2_rmin2_Par_ACC_DEVICE_2 (17000)  //2023.3.21 15000  2022.8.4 3000             // 范围 4.365(r/min/s) ~ 17881(r/min/s)
/// Register : DEC
/// Deceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_2_CONF_PARAM_DEC_DEVICE_2 (5820)
#define Powerstep01_2_rmin2_Par_DEC_DEVICE_2 (17000)   //2023.3.21              // 范围 4.365(r/min/s) ~ 17881(r/min/s)

///Register : MAX_SPEED
/// Maximum speed in step/s, range 15.25 to 15610 steps/s
#define Powerstep01_2_CONF_PARAM_MAX_SPEED_DEVICE_2 (15600)
#define Powerstep01_2_rmin_Par_MAX_SPEED_DEVICE_2 (2000)            ////范围：3(r/min) ~ 4683(r/min)

/// Register : MIN_SPEED
/// Minimum speed in step/s, range 0 to 976.3 steps/s
#define Powerstep01_2_CONF_PARAM_MIN_SPEED_DEVICE_2 (0)
#define Powerstep01_2_rmin_Par_MIN_SPEED_DEVICE_2 (120)         //    0 ~ 293 (r/min)

/// Register : FS_SPD
/// Full step speed in step/s, range 7.63 to 15625 steps/s
#define Powerstep01_2_CONF_PARAM_FS_SPD_DEVICE_2 (4000)      //2025.6.12 244.16

/// Register : FS_SPD - field : BOOST_MODE
/// Boost of the amplitude square wave, enum Powerstep01_2_BoostMode_t
#define Powerstep01_2_CONF_PARAM_BOOST_MODE_DEVICE_2 (Powerstep01_2_BOOST_MODE_OFF)


/************************ Voltage mode parameters  **************************/
/// Register : KVAL_ACC
/// Acceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_ACC_DEVICE_2 (16.02)

/// Register : KVAL_DEC
/// Deceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_DEC_DEVICE_2 (16.02)

/// Register : KVAL_RUN
/// Run duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_RUN_DEVICE_2 (16.02)

/// Register : KVAL_HOLD
/// Hold duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_HOLD_DEVICE_2 (16.02)

/// Register : CONFIG - field : EN_VSCOMP
/// Motor Supply Voltage Compensation enabling , enum Powerstep01_2_ConfigEnVscomp_t
#define Powerstep01_2_CONF_PARAM_VS_COMP_DEVICE_2 (Powerstep01_2_CONFIG_VS_COMP_DISABLE)

/// Register : MIN_SPEED - field : LSPD_OPT
/// Low speed optimization bit, enum Powerstep01_2_LspdOpt_t
#define Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_2 (Powerstep01_2_LSPD_OPT_OFF)

/// Register : K_THERM
/// Thermal compensation param, range 1 to 1.46875
#define Powerstep01_2_CONF_PARAM_K_THERM_DEVICE_2 (1)

/// Register : INT_SPEED
/// Intersect speed settings for BEMF compensation in steps/s, range 0 to 3906 steps/s
#define Powerstep01_2_CONF_PARAM_INT_SPD_DEVICE_2 (61.512)

/// Register : ST_SLP
/// BEMF start slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_ST_SLP_DEVICE_2 (0.03815)

/// Register : FN_SLP_ACC
/// BEMF final acc slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_FN_SLP_ACC_DEVICE_2 (0.06256)

/// Register : FN_SLP_DEC
/// BEMF final dec slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_FN_SLP_DEC_DEVICE_2 (0.06256)

/// Register : CONFIG - field : F_PWM_INT
/// PWM Frequency Integer division, enum Powerstep01_2_ConfigFPwmInt_t
#define Powerstep01_2_CONF_PARAM_PWM_DIV_DEVICE_2 (Powerstep01_2_CONFIG_PWM_DIV_2)

/// Register : CONFIG - field : F_PWM_DEC
/// PWM Frequency Integer Multiplier, enum Powerstep01_2_ConfigFPwmDec_t
#define Powerstep01_2_CONF_PARAM_PWM_MUL_DEVICE_2 (Powerstep01_2_CONFIG_PWM_MUL_1)

/******************** Advance current control parameters  *********************/

#ifdef Powerstep01
/// Register : TVAL_ACC
/// Acceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_ACC_DEVICE_2  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_2  (2)  //0 ~ 10 A

/// Register : TVAL_DEC
/// Deceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_DEC_DEVICE_2  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_2  (2)  //0 ~ 10 A

/// Register : TVAL_RUN
/// Running torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_RUN_DEVICE_2  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_2  (2)  //0 ~ 10 A

/// Register : TVAL_HOLD
/// Holding torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_HOLD_DEVICE_2 (250)
#define Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_2  (0.5)  //0 ~ 10 A


#else    //L6472

//TVAL_ACC
#define Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_2  (2)  //0 ~ 4 A
//TVAL_DEC
#define Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_2  (2)  //0 ~ 4 A
//TVAL_RUN
#define Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_2 (2)  //0 ~ 4 A
//TVAL_HOLD
#define Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_2  (0.5)  //0 ~ 4 A

#endif

/// Register : CONFIG - field : EN_TQREG
/// External torque regulation enabling , enum Powerstep01_2_ConfigEnTqReg_t
#define Powerstep01_2_CONF_PARAM_TQ_REG_DEVICE_2 (Powerstep01_2_CONFIG_TQ_REG_TVAL_USED)

/// Register : CONFIG - field : PRED_EN
/// Predictive current enabling , enum Powerstep01_2_ConfigPredEn_t
#define Powerstep01_2_CONF_PARAM_PRED_EN_DEVICE_2 (Powerstep01_2_CONFIG_PRED_DISABLE)

///  Register : TON_MIN
///  Minimum on-time in us, range 0.5us to 64us
#define Powerstep01_2_CONF_PARAM_TON_MIN_DEVICE_2 (3.0)

/// Register : TOFF_MIN
///  Minimum off-time in us, range 0.5us to 64us
#define Powerstep01_2_CONF_PARAM_TOFF_MIN_DEVICE_2 (21.0)

/// Register : T_FAST - field: TOFF_FAST
/// Maximum fast decay time , enum Powerstep01_2_ToffFast_t
#ifdef Powerstep01

#define Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_2  (Powerstep01_1_TOFF_FAST_8us)

#else //L6472

#define Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_2  (Powerstep01_1_TOFF_FAST_5us)

#endif

/// Register : T_FAST - field: FAST_STEP
///  Maximum fall step time , enum Powerstep01_2_FastStep_t
#define Powerstep01_2_CONF_PARAM_FAST_STEP_DEVICE_2  (Powerstep01_2_FAST_STEP_12us)

/// Register : CONFIG - field : TSW
/// Switching period, enum Powerstep01_2_ConfigTsw_t
#define Powerstep01_2_CONF_PARAM_TSW_DEVICE_2 (Powerstep01_2_CONFIG_TSW_020us)

/****************************** Gate Driving **********************************/

/// Register : GATECFG1 - field : IGATE
/// Gate sink/source current via enum Powerstep01_2_Igate_t
#define Powerstep01_2_CONF_PARAM_IGATE_DEVICE_2      (Powerstep01_2_IGATE_32mA)

/// Register : CONFIG - field : VCCVAL
/// VCC Val, enum Powerstep01_2_ConfigVccVal_t
#define Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_2 (Powerstep01_2_CONFIG_VCCVAL_15V)

/// Register : CONFIG - field : UVLOVAL
/// UVLO Threshold via Powerstep01_2_ConfigUvLoVal_t
#define Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_2    (Powerstep01_2_CONFIG_UVLOVAL_LOW)

/// Register : GATECFG1 - field : TBOOST
/// Duration of the overboost phase during gate turn-off via enum Powerstep01_2_Tboost_t
#define Powerstep01_2_CONF_PARAM_TBOOST_DEVICE_2     (Powerstep01_2_TBOOST_0ns)

/// Register : GATECFG1 - field : TCC
/// Controlled current time via enum Powerstep01_2_Tcc_t
#define Powerstep01_2_CONF_PARAM_TCC_DEVICE_2        (Powerstep01_2_TCC_875ns)

/// Duration of the blanking time via enum Powerstep01_2_TBlank_t
#define Powerstep01_2_CONF_PARAM_TBLANK_DEVICE_2     (Powerstep01_2_TBLANK_250ns)

/// Register : GATECFG2 - field : TDT
/// Duration of the dead time via enum Powerstep01_2_Tdt_t
#define Powerstep01_2_CONF_PARAM_TDT_DEVICE_2        (Powerstep01_2_TDT_125ns)

/******************************* Others *************************************/

/// Register : OCD_TH
/// Overcurrent threshold settings via enum Powerstep01_2_OcdTh_t
#define Powerstep01_2_CONF_PARAM_OCD_TH_DEVICE_2 (Powerstep01_2_OCD_TH_406_25mV)  //4A

/// Register : CONFIG - field : OC_SD
/// Over current shutwdown enabling, enum Powerstep01_2_ConfigOcSd_t
#define Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_2 (Powerstep01_2_CONFIG_OC_SD_ENABLE)

/// Register : STALL_TH
/// Stall threshold settings in mV, range 31.25mV to 1000mV
#define Powerstep01_2_CONF_PARAM_STALL_TH_DEVICE_2 (531.25)

/// Register : ALARM_EN
/// Alarm settings via bitmap enum Powerstep01_2_AlarmEn_t
#define Powerstep01_2_CONF_PARAM_ALARM_EN_DEVICE_2 (Powerstep01_2_ALARM_EN_OVERCURRENT | \
                                                  Powerstep01_2_ALARM_EN_THERMAL_SHUTDOWN |  \
                                                  Powerstep01_2_ALARM_EN_THERMAL_WARNING |  \
                                                  Powerstep01_2_ALARM_EN_UVLO |  \
                                                  Powerstep01_2_ALARM_EN_STALL_DETECTION |  \
                                                  Powerstep01_2_ALARM_EN_SW_TURN_ON | \
                                                  Powerstep01_2_ALARM_EN_WRONG_NPERF_CMD)

/// Register : CONFIG - field : SW_MODE
/// External switch hard stop interrupt mode, enum Powerstep01_2_ConfigSwMode_t
#define Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_2 (Powerstep01_2_CONFIG_SW_USER) //2022.4.8

/// Register : STEP_MODE - field : STEP_MODE
/// Step mode settings via enum Powerstep01_2_StepSel_t
#define Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_2 (STEP_MODE_HALF)

/// Register : STEP_MODE - field : CM_VM
/// Current mode or Voltage mode via enum Powerstep01_2_CmVm_t
#define Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_2 (Powerstep01_2_CM_VM_CURRENT)

/// Register : STEP_MODE - Field : SYNC_MODE and SYNC_EN
/// Synch. Mode settings via enum Powerstep01_2_SyncSel_t
#define Powerstep01_2_CONF_PARAM_SYNC_MODE_DEVICE_2 (Powerstep01_2_SYNC_SEL_DISABLED)

/// Register : CONFIG - field : OSC_CLK_SEL
/// Clock setting , enum Powerstep01_2_ConfigOscMgmt_t
#define Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_2 (Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_8MHZ)

/// Register : GATECFG1 - field : WD_EN
/// External clock watchdog, enum Powerstep01_2_WdEn_t
#define Powerstep01_2_CONF_PARAM_WD_EN_DEVICE_2 (Powerstep01_2_WD_EN_DISABLE)

/****************************************************************************/
/* Device 3       SewPlateMotor   缝齿电机                                  */
/****************************************************************************/

/**************************** Speed Profile *********************************/
/// Register : ACC
/// Acceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_2_CONF_PARAM_ACC_DEVICE_3 (10000)              //大概ACC=40时加速度为582steps/s^2
#define Powerstep01_2_rmin2_Par_ACC_DEVICE_3 (8000)                // 范围 4.365(r/min/s) ~ 17881(r/min/s)  2023.3.29
/// Register : DEC
/// Deceleration rate in step/s2, range 14.55 to 59590 steps/s^2
#define Powerstep01_2_CONF_PARAM_DEC_DEVICE_3 (5820)
#define Powerstep01_2_rmin2_Par_DEC_DEVICE_3 (8000)  //2023.3.29  2022.8.7  10000-      2022.9.14  5000 变回10000         // 范围 4.365(r/min/s) ~ 17881(r/min/s)

///Register : MAX_SPEED
/// Maximum speed in step/s, range 15.25 to 15610 steps/s
#define Powerstep01_2_CONF_PARAM_MAX_SPEED_DEVICE_3 (15600)
#define Powerstep01_2_rmin_Par_MAX_SPEED_DEVICE_3 (1000)            ////范围：3(r/min) ~ 4683(r/min) 2023.3.29 1200    2023.3.29  1500

/// Register : MIN_SPEED
/// Minimum speed in step/s, range 0 to 976.3 steps/s
#define Powerstep01_2_CONF_PARAM_MIN_SPEED_DEVICE_3 (0)
#define Powerstep01_2_rmin_Par_MIN_SPEED_DEVICE_3 (100)           //    0 ~ 293 (r/min)


/// Register : FS_SPD
/// Full step speed in step/s, range 7.63 to 15625 steps/s
#define Powerstep01_2_CONF_PARAM_FS_SPD_DEVICE_3 (595.09)    // 595.09  244.16   

/// Register : FS_SPD - field : BOOST_MODE
/// Boost of the amplitude square wave, enum Powerstep01_2_BoostMode_t
#define Powerstep01_2_CONF_PARAM_BOOST_MODE_DEVICE_3 (Powerstep01_2_BOOST_MODE_OFF)


/************************ Voltage mode parameters  **************************/
/// Register : KVAL_ACC
/// Acceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_ACC_DEVICE_3 (16.02)

/// Register : KVAL_DEC
/// Deceleration duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_DEC_DEVICE_3 (16.02)

/// Register : KVAL_RUN
/// Run duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_RUN_DEVICE_3 (16.02)

/// Register : KVAL_HOLD
/// Hold duty cycle (torque) in %, range 0 to 99.6%
#define Powerstep01_2_CONF_PARAM_KVAL_HOLD_DEVICE_3 (16.02)

/// Register : CONFIG - field : EN_VSCOMP
/// Motor Supply Voltage Compensation enabling , enum Powerstep01_2_ConfigEnVscomp_t
#define Powerstep01_2_CONF_PARAM_VS_COMP_DEVICE_3 (Powerstep01_2_CONFIG_VS_COMP_DISABLE)

/// Register : MIN_SPEED - field : LSPD_OPT
/// Low speed optimization bit, enum Powerstep01_2_LspdOpt_t
#define Powerstep01_2_CONF_PARAM_LSPD_BIT_DEVICE_3 (Powerstep01_2_LSPD_OPT_OFF)

/// Register : K_THERM
/// Thermal compensation param, range 1 to 1.46875
#define Powerstep01_2_CONF_PARAM_K_THERM_DEVICE_3 (1)

/// Register : INT_SPEED
/// Intersect speed settings for BEMF compensation in steps/s, range 0 to 3906 steps/s
#define Powerstep01_2_CONF_PARAM_INT_SPD_DEVICE_3 (61.512)

/// Register : ST_SLP
/// BEMF start slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_ST_SLP_DEVICE_3 (0.03815)

/// Register : FN_SLP_ACC
/// BEMF final acc slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_FN_SLP_ACC_DEVICE_3 (0.06256)

/// Register : FN_SLP_DEC
/// BEMF final dec slope settings for BEMF compensation in % step/s, range 0 to 0.4% s/step
#define Powerstep01_2_CONF_PARAM_FN_SLP_DEC_DEVICE_3 (0.06256)

/// Register : CONFIG - field : F_PWM_INT
/// PWM Frequency Integer division, enum Powerstep01_2_ConfigFPwmInt_t
#define Powerstep01_2_CONF_PARAM_PWM_DIV_DEVICE_3 (Powerstep01_2_CONFIG_PWM_DIV_2)

/// Register : CONFIG - field : F_PWM_DEC
/// PWM Frequency Integer Multiplier, enum Powerstep01_2_ConfigFPwmDec_t
#define Powerstep01_2_CONF_PARAM_PWM_MUL_DEVICE_3 (Powerstep01_2_CONFIG_PWM_MUL_1)

/******************** Advance current control parameters  *********************/

#ifdef Powerstep01
/// Register : TVAL_ACC
/// Acceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_ACC_DEVICE_3  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_3  (3.5)  //0 ~ 10 A 3.5

/// Register : TVAL_DEC
/// Deceleration torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_DEC_DEVICE_3  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_3  (3.5)  //0 ~ 10 A

/// Register : TVAL_RUN
/// Running torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_RUN_DEVICE_3  (400)
#define Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_3  (3)  //0 ~ 10 A   2023.3.17  3

/// Register : TVAL_HOLD
/// Holding torque in mV, range from 7.8mV to 1000 mV
#define Powerstep01_2_CONF_PARAM_TVAL_HOLD_DEVICE_3 (250)
#define Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_3  (1.5)  //0 ~ 10 A  //f  2023.6.24


#else    //L6472

//TVAL_ACC
#define Powerstep01_2_Current_to_PARAM_TVAL_ACC_DEVICE_3  (2)  //0 ~ 4 A
//TVAL_DEC
#define Powerstep01_2_Current_to_PARAM_TVAL_DEC_DEVICE_3  (2)  //0 ~ 4 A
//TVAL_RUN
#define Powerstep01_2_Current_to_PARAM_TVAL_RUN_DEVICE_3 (2)  //0 ~ 4 A
//TVAL_HOLD
#define Powerstep01_2_Current_to_PARAM_TVAL_HOLD_DEVICE_3  (1)  //0 ~ 4 A

#endif


/// Register : CONFIG - field : EN_TQREG  
/// External torque regulation enabling , enum Powerstep01_2_ConfigEnTqReg_t
#define Powerstep01_2_CONF_PARAM_TQ_REG_DEVICE_3 (Powerstep01_2_CONFIG_TQ_REG_TVAL_USED)

/// Register : CONFIG - field : PRED_EN
/// Predictive current enabling , enum Powerstep01_2_ConfigPredEn_t
#define Powerstep01_2_CONF_PARAM_PRED_EN_DEVICE_3 (Powerstep01_2_CONFIG_PRED_DISABLE)//2022.8.28 Powerstep01_2_CONFIG_PRED_DISABLE  //f

///  Register : TON_MIN
///  Minimum on-time in us, range 0.5us to 64us
#define Powerstep01_2_CONF_PARAM_TON_MIN_DEVICE_3 (3.0)   //f  3

/// Register : TOFF_MIN
///  Minimum off-time in us, range 0.5us to 64us
#define Powerstep01_2_CONF_PARAM_TOFF_MIN_DEVICE_3 (21.0)

/// Register : T_FAST - field: TOFF_FAST
/// Maximum fast decay time , enum Powerstep01_2_ToffFast_t
#ifdef Powerstep01

#define Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_3  (Powerstep01_1_TOFF_FAST_8us)  //2022.9.13 测试  

#else //L6472

#define Powerstep01_2_CONF_PARAM_TOFF_FAST_DEVICE_3  (Powerstep01_1_TOFF_FAST_5us)

#endif

/// Register : T_FAST - field: FAST_STEP
///  Maximum fall step time , enum Powerstep01_2_FastStep_t
#define Powerstep01_2_CONF_PARAM_FAST_STEP_DEVICE_3  (Powerstep01_2_FAST_STEP_12us)

/// Register : CONFIG - field : TSW
/// Switching period, enum Powerstep01_2_ConfigTsw_t
#define Powerstep01_2_CONF_PARAM_TSW_DEVICE_3 (Powerstep01_2_CONFIG_TSW_048us)  //2023.3.17 频率降低50K 变20K Powerstep01_2_CONFIG_TSW_048us-20k 2022.8.30  Powerstep01_2_CONFIG_TSW_020us-50k

/****************************** Gate Driving **********************************/

/// Register : GATECFG1 - field : IGATE
/// Gate sink/source current via enum Powerstep01_2_Igate_t
#define Powerstep01_2_CONF_PARAM_IGATE_DEVICE_3      (Powerstep01_2_IGATE_32mA)  //Powerstep01_2_IGATE_64mA    2022.9.14   32 改为 64  Powerstep01_2_IGATE_32mA

/// Register : CONFIG - field : VCCVAL
/// VCC Val, enum Powerstep01_2_ConfigVccVal_t
#define Powerstep01_2_CONF_PARAM_VCCVAL_DEVICE_3 (Powerstep01_2_CONFIG_VCCVAL_15V)

/// Register : CONFIG - field : UVLOVAL
/// UVLO Threshold via Powerstep01_2_ConfigUvLoVal_t
#define Powerstep01_2_CONF_PARAM_UVLOVAL_DEVICE_3    (Powerstep01_2_CONFIG_UVLOVAL_LOW)

/// Register : GATECFG1 - field : TBOOST
/// Duration of the overboost phase during gate turn-off via enum Powerstep01_2_Tboost_t
#define Powerstep01_2_CONF_PARAM_TBOOST_DEVICE_3     (Powerstep01_2_TBOOST_0ns)

/// Register : GATECFG1 - field : TCC
/// Controlled current time via enum Powerstep01_2_Tcc_t
#define Powerstep01_2_CONF_PARAM_TCC_DEVICE_3        (Powerstep01_2_TCC_875ns)   //  Powerstep01_2_TCC_875ns

/// Duration of the blanking time via enum Powerstep01_2_TBlank_t
#define Powerstep01_2_CONF_PARAM_TBLANK_DEVICE_3     (Powerstep01_2_TBLANK_250ns)// Powerstep01_2_TBLANK_250ns

/// Register : GATECFG2 - field : TDT
/// Duration of the dead time via enum Powerstep01_2_Tdt_t
#define Powerstep01_2_CONF_PARAM_TDT_DEVICE_3        (Powerstep01_2_TDT_125ns)  //Powerstep01_2_TDT_125ns

/******************************* Others *************************************/

/// Register : OCD_TH
/// Overcurrent threshold settings via enum Powerstep01_2_OcdTh_t
#define Powerstep01_2_CONF_PARAM_OCD_TH_DEVICE_3 (Powerstep01_2_OCD_TH_468_75mV)  //4.6A

/// Register : CONFIG - field : OC_SD
/// Over current shutwdown enabling, enum Powerstep01_2_ConfigOcSd_t
#define Powerstep01_2_CONF_PARAM_OC_SD_DEVICE_3 (Powerstep01_2_CONFIG_OC_SD_ENABLE) 

/// Register : STALL_TH
/// Stall threshold settings in mV, range 31.25mV to 1000mV
#define Powerstep01_2_CONF_PARAM_STALL_TH_DEVICE_3 (531.25)

/// Register : ALARM_EN
/// Alarm settings via bitmap enum Powerstep01_2_AlarmEn_t
#define Powerstep01_2_CONF_PARAM_ALARM_EN_DEVICE_3 (Powerstep01_2_ALARM_EN_OVERCURRENT | \
                                                  Powerstep01_2_ALARM_EN_THERMAL_SHUTDOWN |  \
                                                  Powerstep01_2_ALARM_EN_THERMAL_WARNING |  \
                                                  Powerstep01_2_ALARM_EN_UVLO |  \
                                                  Powerstep01_2_ALARM_EN_STALL_DETECTION |  \
                                                  Powerstep01_2_ALARM_EN_SW_TURN_ON | \
                                                  Powerstep01_2_ALARM_EN_WRONG_NPERF_CMD)

/// Register : CONFIG - field : SW_MODE
/// External switch hard stop interrupt mode, enum Powerstep01_2_ConfigSwMode_t  //2022.8.7  Powerstep01_2_CONFIG_SW_HARD_STOP
#define Powerstep01_2_CONF_PARAM_SW_MODE_DEVICE_3 (Powerstep01_2_CONFIG_SW_USER) //2022.4.8 Powerstep01_2_CONFIG_SW_USER  Powerstep01_2_CONFIG_SW_HARD_STOP

/// Register : STEP_MODE - field : STEP_MODE
/// Step mode settings via enum Powerstep01_2_StepSel_t
#define Powerstep01_2_CONF_PARAM_STEP_MODE_DEVICE_3 (STEP_MODE_HALF)

/// Register : STEP_MODE - field : CM_VM
/// Current mode or Voltage mode via enum Powerstep01_2_CmVm_t
#define Powerstep01_2_CONF_PARAM_CM_VM_DEVICE_3 (Powerstep01_2_CM_VM_CURRENT)

/// Register : STEP_MODE - Field : SYNC_MODE and SYNC_EN
/// Synch. Mode settings via enum Powerstep01_2_SyncSel_t
#define Powerstep01_2_CONF_PARAM_SYNC_MODE_DEVICE_3 (Powerstep01_2_SYNC_SEL_DISABLED)

/// Register : CONFIG - field : OSC_CLK_SEL
/// Clock setting , enum Powerstep01_2_ConfigOscMgmt_t
#define Powerstep01_2_CONF_PARAM_CLOCK_SETTING_DEVICE_3 (Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_8MHZ)  //  Powerstep01_2_CONFIG_INT_16MHZ_OSCOUT_8MHZ

/// Register : GATECFG1 - field : WD_EN
/// External clock watchdog, enum Powerstep01_2_WdEn_t
#define Powerstep01_2_CONF_PARAM_WD_EN_DEVICE_3 (Powerstep01_2_WD_EN_DISABLE)







#endif /* __Powerstep01_1_TARGET_CONFIG_H */
