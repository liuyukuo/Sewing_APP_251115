/*****************************************************************************
* Copyright 2020 ??
* All right reserved
*
*????????BoardCtrl.h
*
*????????
*?    ???spi?????
*
*
*????·Ú??1.0
*??   ???Liu
*??   ???2020-10-17
*????????E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*????????
******************************************************************************/

#include "motorcontrol.h"
#include "ToeTechnology.h"

static motorDrv_t1   *motorDrvHandle1;
static motorDrv_t1   *motorDrvHandle2;
static uint16_t     MotorControlBoardId1 = 1;
static uint16_t     MotorControlBoardId2 = 2;

#define MOTOR_CONTROL_ERROR_0            (0x8000)

#define MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(errorNb)   (BSP_MotorControl1_ErrorHandler(MOTOR_CONTROL_ERROR_0|(errorNb)))
#define MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(errorNb)   (BSP_MotorControl2_ErrorHandler(MOTOR_CONTROL_ERROR_0|(errorNb)))

void BSP_MotorControl1_Init(uint8_t id, uint8_t nbDevices) //??SPI1????????????
{


    if (id == BSP_MOTOR_CONTROL_BOARD_ID_POWERSTEP01)
    {
        motorDrvHandle1 = Powerstep01_1_GetMotorHandle();   /*???????*/
    }
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->Init != 0))
    {
        motorDrvHandle1->Init(nbDevices);
    }
}

void BSP_MotorControl1_CmdResetPos(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdResetPos != 0))
    {
        motorDrvHandle1->CmdResetPos(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(49);
    }
}


/**********************************************************/
void BSP_MotorControl1_AttachErrorHandler(void (*callback)(uint16_t))
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->AttachErrorHandler != 0))
    {
        motorDrvHandle1->AttachErrorHandler(callback);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(1);
    }
}

/******************************************************//**
 * @brief  Attaches a user callback to the Flag interrupt Handler.
 * The call back will be then called each time the library
 * detects a FLAG signal falling edge.
 * @param[in] callback Name of the callback to attach
 * to the Flag interrupt Hanlder
 * @retval None
 **********************************************************/
void BSP_MotorControl1_AttachFlagInterrupt(void (*callback)(void))
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->AttachFlagInterrupt != 0))
    {
        motorDrvHandle1->AttachFlagInterrupt(callback);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(2);
    }
}

/******************************************************//**
 * @brief  Attaches a user callback to the Busy interrupt Handler.
 * The call back will be then called each time the library
 * detects a BUSY signal falling edge.
 * @param[in] callback Name of the callback to attach
 * to the Busy interrupt Hanlder
 * @retval None
 **********************************************************/
void BSP_MotorControl1_AttachBusyInterrupt(void (*callback)(void))
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->AttachBusyInterrupt != 0))
    {
        motorDrvHandle1->AttachBusyInterrupt(callback);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(3);
    }
}

/******************************************************//**
 * @brief Motor control error handler
 * @param[in] error number of the error
 * @retval None
 **********************************************************/
void BSP_MotorControl1_ErrorHandler(uint16_t error)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->ErrorHandler != 0))
    {
        motorDrvHandle1->ErrorHandler(error);
    }
    else
    {
        while (1)
        {
            /* Infinite loop as Error handler must be defined*/
//          if()
//          {
// //           break; //2022.7.10 ??????
//           }  
        }
    }
}
/******************************************************//**
 * @brief Initialises the motor driver
 * @param[in] id Component Id (L6474, Powerstep01,...)
 * @param[in] nbDevices Number of motor devices to use (from 1 to MAX_NUMBER1_OF_DEVICES)
 * @retval None
 **********************************************************/

/**********************************************************
 * @brief  Handlers of the flag interrupt which calls the user callback (if defined)
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl1_FlagInterruptHandler(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->FlagInterruptHandler != 0))
    {
        motorDrvHandle1->FlagInterruptHandler();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(5);
    }
}
/******************************************************//**
 * @brief Returns the acceleration of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval Acceleration in pps^2
 **********************************************************/
uint16_t BSP_MotorControl1_GetAcceleration(uint8_t deviceId)
{
    uint16_t acceleration1 = 0;

    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetAcceleration != 0))
    {
        acceleration1 = motorDrvHandle1->GetAcceleration(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(6);
    }
    return(acceleration1);
}

/******************************************************//**
 * @brief Get board Id  the motor driver
 * @param None
 * @retval Motor control board Id
 **********************************************************/
uint16_t BSP_MotorControl1_GetBoardId(void)
{
    return (MotorControlBoardId1);
}
/******************************************************//**
 * @brief Returns the current speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval Speed in pps
 **********************************************************/
uint16_t BSP_MotorControl1_GetCurrentSpeed(uint8_t deviceId)
{
    uint16_t currentSpeed1 = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetCurrentSpeed != 0))
    {
        currentSpeed1 = motorDrvHandle1->GetCurrentSpeed(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(7);
    }
    return(currentSpeed1);
}

/******************************************************//**
 * @brief Returns the deceleration of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval Deceleration in pps^2
 **********************************************************/
uint16_t BSP_MotorControl1_GetDeceleration(uint8_t deviceId)
{
    uint16_t deceleration1 = 0;

    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetDeceleration != 0))
    {
        deceleration1 = motorDrvHandle1->GetDeceleration(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(8);
    }
    return(deceleration1);
}

/******************************************************//**
 * @brief Returns the device state
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval State (ACCELERATING, DECELERATING, STEADY or INACTIVE)
 **********************************************************/
motorState_t BSP_MotorControl1_GetDeviceState(uint8_t deviceId)
{
    motorState_t state1 = INACTIVE;

    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetDeviceState != 0))
    {
        state1 = motorDrvHandle1->GetDeviceState(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(9);
    }
    return(state1);
}

/******************************************************//**
 * @brief Returns the FW version of the library
 * @param None
 * @retval BSP_MotorControl1_FW_VERSION
 **********************************************************/
uint8_t BSP_MotorControl1_GetFwVersion(void)
{
    uint8_t version1 = 0;

    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetFwVersion != 0))
    {
        version1 = motorDrvHandle1->GetFwVersion();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(10);
    }
    return(version1);
}

/******************************************************//**
 * @brief  Returns the mark position  of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval Mark register value converted in a 32b signed integer
 **********************************************************/
int32_t BSP_MotorControl1_GetMark(uint8_t deviceId)
{
    int32_t mark1 = 0;

    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetMark != 0))
    {
        mark1 = motorDrvHandle1->GetMark(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(11);
    }
    return(mark1);
}

/******************************************************//**
 * @brief  Returns the max speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval maxSpeed in pps
 **********************************************************/
uint16_t BSP_MotorControl1_GetMaxSpeed(uint8_t deviceId)
{
    uint16_t maxSpeed1 = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetMaxSpeed != 0))
    {
        maxSpeed1 = motorDrvHandle1->GetMaxSpeed(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(12);
    }
    return(maxSpeed1);
}

/******************************************************//**
 * @brief  Returns the min speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval minSpeed in pps
 **********************************************************/
uint16_t BSP_MotorControl1_GetMinSpeed(uint8_t deviceId)
{
    uint16_t minSpeed1 = 0;

    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetMinSpeed != 0))
    {
        minSpeed1 = motorDrvHandle1->GetMinSpeed(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(13);
    }
    return(minSpeed1);
}

/******************************************************//**
 * @brief  Returns the ABS_POSITION of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval ABS_POSITION register value converted in a 32b signed integer
 **********************************************************/
int32_t BSP_MotorControl1_GetPosition(uint8_t deviceId)
{
    int32_t pos1 = 0;
//BSP_MotorControl1_GetPosition
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetPosition != 0))
    {
        pos1 = motorDrvHandle1->GetPosition(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(14);
    }
    return(pos1);
}

/******************************************************//**
 * @brief  Requests the motor to move to the home position (ABS_POSITION = 0)
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_GoHome(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GoHome != 0))
    {
        motorDrvHandle1->GoHome(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(15);
    }
}

/******************************************************//**
 * @brief  Requests the motor to move to the mark position
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_GoMark(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GoMark != 0))
    {
        motorDrvHandle1->GoMark(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(16);
    }
}

/******************************************************//**
 * @brief  Requests the motor to move to the specified position
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] targetPosition absolute position in steps
 * @retval None
 **********************************************************/
void BSP_MotorControl1_GoTo(uint8_t deviceId, int32_t targetPosition)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GoTo != 0))
    {
        motorDrvHandle1->GoTo(deviceId, targetPosition);           /* ?????????*GOTO??????????0??-6400??*/
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(17);
    }
}

/******************************************************//**
 * @brief  Immediatly stops the motor.
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_HardStop(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->HardStop != 0))
    {
        motorDrvHandle1->HardStop(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(18);
    }
}

/******************************************************//**
 * @brief  Moves the motor of the specified number of steps
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] direction FORWARD or BACKWARD
 * @param[in] stepCount Number of steps to perform
 * @retval None
 **********************************************************/
void BSP_MotorControl1_Move(uint8_t deviceId, motorDir_t direction, uint32_t stepCount)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->Move != 0))
    {
        motorDrvHandle1->Move(deviceId, direction, stepCount);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(19);
    }
}

/******************************************************//**
 * @brief Resets all motor driver devices
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl1_ResetAllDevices(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->ResetAllDevices != 0))
    {
        motorDrvHandle1->ResetAllDevices();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(20);
    }
}

/******************************************************//**
 * @brief  Runs the motor. It will accelerate from the min
 * speed up to the max speed by using the device acceleration.
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] direction FORWARD or BACKWARD
 * @retval None
 **********************************************************/
void BSP_MotorControl1_Run(uint8_t deviceId, motorDir_t direction)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->Run != 0))
    {
        motorDrvHandle1->Run(deviceId, direction);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(21);
    }
}
/******************************************************//**
 * @brief  Changes the acceleration of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] newAcc New acceleration to apply in pps^2
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is executing
 * a MOVE or GOTO command (but it can be used during a RUN command)
 **********************************************************/
bool BSP_MotorControl1_SetAcceleration(uint8_t deviceId, uint16_t newAcc)
{
    bool status = FALSE;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SetAcceleration != 0))
    {
        status = motorDrvHandle1->SetAcceleration(deviceId, newAcc);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(22);
    }
    return (status);
}

/******************************************************//**
 * @brief  Changes the deceleration of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] newDec New deceleration to apply in pps^2
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is executing
 * a MOVE or GOTO command (but it can be used during a RUN command)
 **********************************************************/
bool BSP_MotorControl1_SetDeceleration(uint8_t deviceId, uint16_t newDec)
{
    bool status = FALSE;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SetDeceleration != 0))
    {
        status = motorDrvHandle1->SetDeceleration(deviceId, newDec);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(23);
    }
    return (status);
}

/******************************************************//**
 * @brief  Set current position to be the Home position (ABS pos set to 0)
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_SetHome(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SetHome != 0))
    {
        motorDrvHandle1->SetHome(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(24);
    }
}

/******************************************************//**
 * @brief  Sets current position to be the Mark position
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_SetMark(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SetMark != 0))
    {
        motorDrvHandle1->SetMark(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(25);
    }
}

/******************************************************//**
 * @brief  Changes the max speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] newMaxSpeed New max speed  to apply in pps
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is executing
 * a MOVE or GOTO command (but it can be used during a RUN command).
 **********************************************************/
bool BSP_MotorControl1_SetMaxSpeed(uint8_t deviceId, uint16_t newMaxSpeed)
{
    bool status = FALSE;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SetMaxSpeed != 0))
    {
        status = motorDrvHandle1->SetMaxSpeed(deviceId, newMaxSpeed);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(26);
    }
    return (status);
}

/******************************************************//**
 * @brief  Changes the min speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] newMinSpeed New min speed  to apply in pps
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is executing
 * a MOVE or GOTO command (but it can be used during a RUN command).
 **********************************************************/
bool BSP_MotorControl1_SetMinSpeed(uint8_t deviceId, uint16_t newMinSpeed)
{
    bool status = FALSE;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SetMinSpeed != 0))
    {
        status = motorDrvHandle1->SetMinSpeed(deviceId, newMinSpeed);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(27);
    }

    return (status);
}

/******************************************************//**
 * @brief  Stops the motor by using the device deceleration
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is in INACTIVE state.
 **********************************************************/
bool BSP_MotorControl1_SoftStop(uint8_t deviceId)
{
    bool status = FALSE;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SoftStop != 0))
    {
        status = motorDrvHandle1->SoftStop(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(28);
    }
    return (status);
}

/******************************************************//**
 * @brief  Handles the device state machine at each ste
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 * @note Must only be called by the timer ISR
 **********************************************************/
void BSP_MotorControl1_StepClockHandler(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->StepClockHandler != 0))
    {
        motorDrvHandle1->StepClockHandler(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(29);
    }
}
/******************************************************//**
 * @brief  Locks until the device state becomes Inactive
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_WaitWhileActive(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->WaitWhileActive != 0))
    {
        motorDrvHandle1->WaitWhileActive(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(30);
    }
}

/**
  * @}
  */

/** @defgroup BSP_MotorControl1_Control_Functions
  * @{
  */

/******************************************************//**
 * @brief  Issue the Disable command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdDisable(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdDisable != 0))
    {
        motorDrvHandle1->CmdDisable(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(31);
    }
}

/******************************************************//**
 * @brief  Issues the Enable command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdEnable(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdEnable != 0))
    {
        motorDrvHandle1->CmdEnable(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(32);
    }
}

/******************************************************//**
 * @brief  Issues the GetParam command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] param Register adress (BSP_MotorControl1_ABS_POS, BSP_MotorControl1_MARK,...)
 * @retval Register value
 **********************************************************/
uint32_t BSP_MotorControl1_CmdGetParam(uint8_t deviceId,
                                       uint32_t param)
{
    uint32_t value = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdGetParam != 0))
    {
        value = motorDrvHandle1->CmdGetParam(deviceId, param);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(33);
    }
    return (value);
}

/******************************************************//**
 * @brief  Issues the GetStatus command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval Status Register value
 * @note Once the GetStatus command is performed, the flags of the status register
 * are reset. This is not the case when the status register is read with the
 * GetParam command (via the functions ReadStatusRegister or CmdGetParam).
 **********************************************************/
uint16_t BSP_MotorControl1_CmdGetStatus(uint8_t deviceId)
{
    uint16_t status = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdGetStatus != 0))
    {
        status = motorDrvHandle1->CmdGetStatus(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(34);
    }
    return (status);
}

/******************************************************//**
 * @brief  Issues the Nop command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdNop(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdNop != 0))
    {
        motorDrvHandle1->CmdNop(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(35);
    }
}

/******************************************************//**
 * @brief  Issues the SetParam command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] param Register adress (BSP_MotorControl1_ABS_POS, BSP_MotorControl1_MARK,...)
 * @param[in] value Value to set in the register
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdSetParam(uint8_t deviceId,
                                   uint32_t param,
                                   uint32_t value)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdSetParam != 0))
    {
        motorDrvHandle1->CmdSetParam(deviceId, param, value);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(36);
    }
}

/******************************************************//**
 * @brief  Reads the Status Register value
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @retval Status register valued
 * @note The status register flags are not cleared
 * at the difference with CmdGetStatus()
 **********************************************************/
uint16_t BSP_MotorControl1_ReadStatusRegister(uint8_t deviceId)
{
    uint16_t status = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->ReadStatusRegister != 0))
    {
        status = motorDrvHandle1->ReadStatusRegister(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(37);
    }
    return (status);
}

/******************************************************//**
 * @brief  Releases the motor driver (pin set to High) of all devices
 * @param  None
 * @retval None
 **********************************************************/
void BSP_MotorControl1_ReleaseReset(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->ReleaseReset != 0))
    {
        motorDrvHandle1->ReleaseReset();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(38);
    }
}

/******************************************************//**
 * @brief  Resets the motor driver (reset pin set to low) of all devices
 * @param  None
 * @retval None
 **********************************************************/
void BSP_MotorControl1_Reset(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->Reset != 0))
    {
        motorDrvHandle1->Reset();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(39);
    }
}

/******************************************************//**
 * @brief  Set the stepping mode
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] stepMod from full step to 1/16 microstep as specified in enum BSP_MotorControl1_STEP_SEL_t
 * @retval None
 **********************************************************/
void BSP_MotorControl1_SelectStepMode(uint8_t deviceId, motorStepMode_t stepMod)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SelectStepMode != 0))
    {
        motorDrvHandle1->SelectStepMode(deviceId, stepMod);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(40);
    }
}

/******************************************************//**
 * @brief  Specifies the direction
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES - 1)
 * @param[in] dir FORWARD or BACKWARD
 * @note The direction change is only applied if the device
 * is in INACTIVE state
 * @retval None
 **********************************************************/
void BSP_MotorControl1_SetDirection(uint8_t deviceId, motorDir_t dir)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SetDirection != 0))
    {
        motorDrvHandle1->SetDirection(deviceId, dir);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(41);
    }
}

/******************************************************//**
 * @brief Issues Go To Dir command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] dir movement direction
 * @param[in] abs_pos absolute position where requested to move
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdGoToDir(uint8_t deviceId, motorDir_t dir, int32_t abs_pos)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdGoToDir != 0))
    {
        motorDrvHandle1->CmdGoToDir(deviceId, dir, abs_pos);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(42);
    }
}

/******************************************************//**
 * @brief Checks if at least one device is busy by checking
 * busy pin position.
 * The busy pin is shared between all devices.
 * @param None
 * @retval One if at least one device is busy, otherwise zero
 **********************************************************/
uint8_t BSP_MotorControl1_CheckBusyHw(void)
{
    uint8_t value = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CheckBusyHw != 0))
    {
        value = motorDrvHandle1->CheckBusyHw();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(43);
    }
    return (value);
}

/******************************************************//**
 * @brief Checks if at least one device has an alarm flag set
 * by reading flag pin position.
 * The flag pin is shared between all devices.
 * @param None
 * @retval One if at least one device has an alarm flag set ,
 * otherwise zero
 **********************************************************/
uint8_t BSP_MotorControl1_CheckStatusHw(void)
{
    uint8_t value = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CheckStatusHw != 0))
    {
        value = motorDrvHandle1->CheckStatusHw();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(44);
    }
    return (value);
}

/******************************************************//**
 * @brief Issues Go Until command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] action ACTION_RESET or ACTION_COPY
 * @param[in] dir movement direction
 * @param[in] speed
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdGoUntil(uint8_t deviceId, motorAction_t action, motorDir_t dir, uint32_t speed)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdGoUntil != 0))
    {
        motorDrvHandle1->CmdGoUntil(deviceId, action, dir, speed);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(45);
    }
}

/******************************************************//**
 * @brief Immediately stops the motor and disable the power bridge.
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdHardHiZ(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdHardHiZ != 0))
    {
        motorDrvHandle1->CmdHardHiZ(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(46);
    }
}

/******************************************************//**
 * @brief Issues Release SW command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] action
 * @param[in] dir movement direction
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdReleaseSw(uint8_t deviceId, motorAction_t action, motorDir_t dir)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdReleaseSw != 0))
    {
        motorDrvHandle1->CmdReleaseSw(deviceId, action, dir);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(47);
    }
}

/******************************************************//**
 * @brief Issues Reset Device command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdResetDevice(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdResetDevice != 0))
    {
        motorDrvHandle1->CmdResetDevice(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(48);
    }
}

/******************************************************//**
 * @brief Issues Reset Pos command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 **********************************************************/


/******************************************************//**
 * @brief Issues Run command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] dir Movement direction (FORWARD, BACKWARD)
 * @param[in] speed in steps/s
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdRun(uint8_t deviceId, motorDir_t dir, uint32_t speed)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdRun != 0))
    {
        motorDrvHandle1->CmdRun(deviceId, dir, speed);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(50);
    }
}

/******************************************************//**
 * @brief Issues Soft HiZ command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdSoftHiZ(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdSoftHiZ != 0))
    {
        motorDrvHandle1->CmdSoftHiZ(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(51);
    }
}

/******************************************************//**
 * @brief Issues Step Clock command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] dir Movement direction (FORWARD, BACKWARD)
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdStepClock(uint8_t deviceId, motorDir_t dir)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdStepClock != 0))
    {
        motorDrvHandle1->CmdStepClock(deviceId, dir);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(52);
    }
}

/******************************************************//**
 * @brief Fetch and clear status flags of all devices
 * by issuing a GET_STATUS command simultaneously
 * to all devices.
 * Then, the fetched status of each device can be retrieved
 * by using the BSP_MotorControl1_GetFetchedStatus function
 * provided there is no other calls to functions which
 * use the SPI in between.
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl1_FetchAndClearAllStatus(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->FetchAndClearAllStatus != 0))
    {
        motorDrvHandle1->FetchAndClearAllStatus();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(53);
    }
}

/******************************************************//**
 * @brief Get the value of the STATUS register which was
 * fetched by using BSP_MotorControl1_FetchAndClearAllStatus.
 * The fetched values are available as long as there is
 * no other calls to functions which use the SPI.
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval Last fetched value of the STATUS register
 **********************************************************/
uint16_t BSP_MotorControl1_GetFetchedStatus(uint8_t deviceId)
{
    uint16_t value = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetFetchedStatus != 0))
    {
        value = motorDrvHandle1->GetFetchedStatus(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(54);
    }
    return (value);
}

/******************************************************//**
 * @brief Return the number of devices in the daisy chain
 * @param None
 * @retval number of devices from 1 to MAX_NUMBER1_OF_DEVICES
 **********************************************************/
uint8_t BSP_MotorControl1_GetNbDevices(void)
{
    uint8_t value = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->GetNbDevices != 0))
    {
        value = motorDrvHandle1->GetNbDevices();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(55);
    }
    return (value);
}

/******************************************************//**
 * @brief Checks if the specified device is busy
 * by reading the Busy bit of its status Register
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval true if device is busy, else false
 **********************************************************/
bool BSP_MotorControl1_IsDeviceBusy(uint8_t deviceId)
{
    bool value = 0;
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->IsDeviceBusy != 0))
    {
        value = motorDrvHandle1->IsDeviceBusy(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(56);
    }
    return (value);
}

/******************************************************//**
 * @brief Sends commands stored in the queue by previously
 * BSP_MotorControl1_QueueCommands
 * @param None
 * @retval None
 *********************************************************/
void BSP_MotorControl1_SendQueuedCommands(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->SendQueuedCommands != 0))
    {
        motorDrvHandle1->SendQueuedCommands();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(57);
    }
}

/******************************************************//**
 * @brief Put commands in queue before synchronous sending
 * done by calling BSP_MotorControl1_SendQueuedCommands.
 * Any call to functions that use the SPI between the calls of
 * BSP_MotorControl1_QueueCommands and BSP_MotorControl1_SendQueuedCommands
 * will corrupt the queue.
 * A command for each device of the daisy chain must be
 * specified before calling BSP_MotorControl1_SendQueuedCommands.
 * @param[in] deviceId deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @param[in] param Command to queue (all BSP_MotorControl commmands
 * except SET_PARAM, GET_PARAM, GET_STATUS)
 * @param[in] value argument of the command to queue
 * @retval None
 *********************************************************/
void BSP_MotorControl1_QueueCommands(uint8_t deviceId, uint8_t param, int32_t value)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->QueueCommands != 0))
    {
        motorDrvHandle1->QueueCommands(deviceId, param, value);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(58);
    }
}

/******************************************************//**
 * @brief  Locks until all devices become not busy
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl1_WaitForAllDevicesNotBusy(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->WaitForAllDevicesNotBusy != 0))
    {
        motorDrvHandle1->WaitForAllDevicesNotBusy();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(59);
    }
}

/******************************************************//**
 * @brief Handler of the busy interrupt which calls the user callback (if defined)
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl1_BusyInterruptHandler(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->BusyInterruptHandler != 0))
    {
        motorDrvHandle1->BusyInterruptHandler();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(60);
    }
}

/******************************************************//**
 * @brief Issues Soft Stop command
 * @param[in] deviceId (from 0 to MAX_NUMBER1_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void BSP_MotorControl1_CmdSoftStop(uint8_t deviceId)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->CmdSoftStop != 0))
    {
        motorDrvHandle1->CmdSoftStop(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(61);
    }
}

/******************************************************//**
 * @brief  Start the step clock by using the given frequency
 * @param[in] newFreq in Hz of the step clock
 * @retval None
 * @note The frequency is directly the current speed of the device
 **********************************************************/
void BSP_MotorControl1_StartStepClock(uint16_t newFreq)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->StartStepClock != 0))
    {
        motorDrvHandle1->StartStepClock(newFreq);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(62);
    }
}

/******************************************************//**
 * @brief  Stops the PWM uses for the step clock
 * @param  None
 * @retval None
 **********************************************************/
void BSP_MotorControl1_StopStepClock(void)
{
    if ((motorDrvHandle1 != 0) && (motorDrvHandle1->StopStepClock != 0))
    {
        motorDrvHandle1->StopStepClock();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION1(63);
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
void BSP_MotorControl2_Init(uint8_t id, uint8_t nbDevices) //??SPI1????????????
{


    if (id == BSP_MOTOR_CONTROL_BOARD_ID_POWERSTEP01)
    {
        motorDrvHandle2 = Powerstep01_2_GetMotorHandle();   /*???????*/
    }
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->Init != 0))
    {
        motorDrvHandle2->Init(nbDevices);
    }
}

void BSP_MotorControl2_CmdResetPos(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdResetPos != 0))
    {
        motorDrvHandle2->CmdResetPos(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(49);
    }
}


/**********************************************************/
void BSP_MotorControl2_AttachErrorHandler(void (*callback)(uint16_t))
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->AttachErrorHandler != 0))
    {
        motorDrvHandle2->AttachErrorHandler(callback);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(1);
    }
}

/******************************************************//**
 * @brief  Attaches a user callback to the Flag interrupt Handler.
 * The call back will be then called each time the library
 * detects a FLAG signal falling edge.
 * @param[in] callback Name of the callback to attach
 * to the Flag interrupt Hanlder
 * @retval None
 **********************************************************/
void BSP_MotorControl2_AttachFlagInterrupt(void (*callback)(void))
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->AttachFlagInterrupt != 0))
    {
        motorDrvHandle2->AttachFlagInterrupt(callback);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(2);
    }
}

/******************************************************//**
 * @brief  Attaches a user callback to the Busy interrupt Handler.
 * The call back will be then called each time the library
 * detects a BUSY signal falling edge.
 * @param[in] callback Name of the callback to attach
 * to the Busy interrupt Hanlder
 * @retval None
 **********************************************************/
void BSP_MotorControl2_AttachBusyInterrupt(void (*callback)(void))
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->AttachBusyInterrupt != 0))
    {
        motorDrvHandle2->AttachBusyInterrupt(callback);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(3);
    }
}

/******************************************************//**
 * @brief Motor control error handler
 * @param[in] error number of the error
 * @retval None
 **********************************************************/
void BSP_MotorControl2_ErrorHandler(uint16_t error)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->ErrorHandler != 0))
    {
        motorDrvHandle2->ErrorHandler(error);
    }
    else
    {
        while (1)
        {
            /* Infinite loop as Error handler must be defined*/
        }
    }
}
/******************************************************//**
 * @brief Initialises the motor driver
 * @param[in] id Component Id (L6474, Powerstep01,...)
 * @param[in] nbDevices Number of motor devices to use (from 1 to MAX_NUMBER2_OF_DEVICES)
 * @retval None
 **********************************************************/

/**********************************************************
 * @brief  Handlers of the flag interrupt which calls the user callback (if defined)
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl2_FlagInterruptHandler(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->FlagInterruptHandler != 0))
    {
        motorDrvHandle2->FlagInterruptHandler();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(5);
    }
}
/******************************************************//**
 * @brief Returns the acceleration of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval Acceleration in pps^2
 **********************************************************/
uint16_t BSP_MotorControl2_GetAcceleration(uint8_t deviceId)
{
    uint16_t acceleration2 = 0;

    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetAcceleration != 0))
    {
        acceleration2 = motorDrvHandle2->GetAcceleration(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(6);
    }
    return(acceleration2);
}

/******************************************************//**
 * @brief Get board Id  the motor driver
 * @param None
 * @retval Motor control board Id
 **********************************************************/
uint16_t BSP_MotorControl2_GetBoardId(void)
{
    return (MotorControlBoardId2);
}
/******************************************************//**
 * @brief Returns the current speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval Speed in pps
 **********************************************************/
uint16_t BSP_MotorControl2_GetCurrentSpeed(uint8_t deviceId)
{
    uint16_t currentSpeed2 = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetCurrentSpeed != 0))
    {
        currentSpeed2 = motorDrvHandle2->GetCurrentSpeed(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(7);
    }
    return(currentSpeed2);
}

/******************************************************//**
 * @brief Returns the deceleration of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval Deceleration in pps^2
 **********************************************************/
uint16_t BSP_MotorControl2_GetDeceleration(uint8_t deviceId)
{
    uint16_t deceleration2 = 0;

    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetDeceleration != 0))
    {
        deceleration2 = motorDrvHandle2->GetDeceleration(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(8);
    }
    return(deceleration2);
}

/******************************************************//**
 * @brief Returns the device state
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval State (ACCELERATING, DECELERATING, STEADY or INACTIVE)
 **********************************************************/
motorState_t BSP_MotorControl2_GetDeviceState(uint8_t deviceId)
{
    motorState_t state2 = INACTIVE;

    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetDeviceState != 0))
    {
        state2 = motorDrvHandle2->GetDeviceState(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(9);
    }
    return(state2);
}

/******************************************************//**
 * @brief Returns the FW version of the library
 * @param None
 * @retval BSP_MotorControl2_FW_VERSION
 **********************************************************/
uint8_t BSP_MotorControl2_GetFwVersion(void)
{
    uint8_t version2 = 0;

    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetFwVersion != 0))
    {
        version2 = motorDrvHandle2->GetFwVersion();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(10);
    }
    return(version2);
}

/******************************************************//**
 * @brief  Returns the mark position  of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval Mark register value converted in a 32b signed integer
 **********************************************************/
int32_t BSP_MotorControl2_GetMark(uint8_t deviceId)
{
    int32_t mark2 = 0;

    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetMark != 0))
    {
        mark2 = motorDrvHandle2->GetMark(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(11);
    }
    return(mark2);
}

/******************************************************//**
 * @brief  Returns the max speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval maxSpeed in pps
 **********************************************************/
uint16_t BSP_MotorControl2_GetMaxSpeed(uint8_t deviceId)
{
    uint16_t maxSpeed2 = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetMaxSpeed != 0))
    {
        maxSpeed2 = motorDrvHandle2->GetMaxSpeed(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(12);
    }
    return(maxSpeed2);
}

/******************************************************//**
 * @brief  Returns the min speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval minSpeed in pps
 **********************************************************/
uint16_t BSP_MotorControl2_GetMinSpeed(uint8_t deviceId)
{
    uint16_t minSpeed2 = 0;

    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetMinSpeed != 0))
    {
        minSpeed2 = motorDrvHandle2->GetMinSpeed(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(13);
    }
    return(minSpeed2);
}

/******************************************************//**
 * @brief  Returns the ABS_POSITION of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval ABS_POSITION register value converted in a 32b signed integer
 **********************************************************/
int32_t BSP_MotorControl2_GetPosition(uint8_t deviceId)
{
    int32_t pos2 = 0;

    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetPosition != 0))
    {
        pos2 = motorDrvHandle2->GetPosition(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(14);
    }
    return(pos2);
}

/******************************************************//**
 * @brief  Requests the motor to move to the home position (ABS_POSITION = 0)
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_GoHome(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GoHome != 0))
    {
        motorDrvHandle2->GoHome(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(15);
    }
}

/******************************************************//**
 * @brief  Requests the motor to move to the mark position
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_GoMark(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GoMark != 0))
    {
        motorDrvHandle2->GoMark(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(16);
    }
}

/******************************************************//**
 * @brief  Requests the motor to move to the specified position
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] targetPosition absolute position in steps
 * @retval None
 **********************************************************/
void BSP_MotorControl2_GoTo(uint8_t deviceId, int32_t targetPosition)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GoTo != 0))
    {
        motorDrvHandle2->GoTo(deviceId, targetPosition);           /* ?????????*GOTO??????????0??-6400??*/
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(17);
    }
}

/******************************************************//**
 * @brief  Immediatly stops the motor.
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_HardStop(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->HardStop != 0))
    {
        motorDrvHandle2->HardStop(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(18);
    }
}

/******************************************************//**
 * @brief  Moves the motor of the specified number of steps
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] direction FORWARD or BACKWARD
 * @param[in] stepCount Number of steps to perform
 * @retval None
 **********************************************************/
void BSP_MotorControl2_Move(uint8_t deviceId, motorDir_t direction, uint32_t stepCount)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->Move != 0))
    {
        motorDrvHandle2->Move(deviceId, direction, stepCount);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(19);
    }
}

/******************************************************//**
 * @brief Resets all motor driver devices
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl2_ResetAllDevices(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->ResetAllDevices != 0))
    {
        motorDrvHandle2->ResetAllDevices();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(20);
    }
}

/******************************************************//**
 * @brief  Runs the motor. It will accelerate from the min
 * speed up to the max speed by using the device acceleration.
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] direction FORWARD or BACKWARD
 * @retval None
 **********************************************************/
void BSP_MotorControl2_Run(uint8_t deviceId, motorDir_t direction)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->Run != 0))
    {
        motorDrvHandle2->Run(deviceId, direction);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(21);
    }
}
/******************************************************//**
 * @brief  Changes the acceleration of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] newAcc New acceleration to apply in pps^2
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is executing
 * a MOVE or GOTO command (but it can be used during a RUN command)
 **********************************************************/
bool BSP_MotorControl2_SetAcceleration(uint8_t deviceId, uint16_t newAcc)
{
    bool status = FALSE;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SetAcceleration != 0))
    {
        status = motorDrvHandle2->SetAcceleration(deviceId, newAcc);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(22);
    }
    return (status);
}

/******************************************************//**
 * @brief  Changes the deceleration of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] newDec New deceleration to apply in pps^2
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is executing
 * a MOVE or GOTO command (but it can be used during a RUN command)
 **********************************************************/
bool BSP_MotorControl2_SetDeceleration(uint8_t deviceId, uint16_t newDec)
{
    bool status = FALSE;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SetDeceleration != 0))
    {
        status = motorDrvHandle2->SetDeceleration(deviceId, newDec);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(23);
    }
    return (status);
}

/******************************************************//**
 * @brief  Set current position to be the Home position (ABS pos set to 0)
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_SetHome(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SetHome != 0))
    {
        motorDrvHandle2->SetHome(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(24);
    }
}

/******************************************************//**
 * @brief  Sets current position to be the Mark position
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_SetMark(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SetMark != 0))
    {
        motorDrvHandle2->SetMark(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(25);
    }
}

/******************************************************//**
 * @brief  Changes the max speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] newMaxSpeed New max speed  to apply in pps
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is executing
 * a MOVE or GOTO command (but it can be used during a RUN command).
 **********************************************************/
bool BSP_MotorControl2_SetMaxSpeed(uint8_t deviceId, uint16_t newMaxSpeed)
{
    bool status = FALSE;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SetMaxSpeed != 0))
    {
        status = motorDrvHandle2->SetMaxSpeed(deviceId, newMaxSpeed);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(26);
    }
    return (status);
}

/******************************************************//**
 * @brief  Changes the min speed of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] newMinSpeed New min speed  to apply in pps
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is executing
 * a MOVE or GOTO command (but it can be used during a RUN command).
 **********************************************************/
bool BSP_MotorControl2_SetMinSpeed(uint8_t deviceId, uint16_t newMinSpeed)
{
    bool status = FALSE;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SetMinSpeed != 0))
    {
        status = motorDrvHandle2->SetMinSpeed(deviceId, newMinSpeed);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(27);
    }

    return (status);
}

/******************************************************//**
 * @brief  Stops the motor by using the device deceleration
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval true if the command is successfully executed, else false
 * @note The command is not performed is the device is in INACTIVE state.
 **********************************************************/
bool BSP_MotorControl2_SoftStop(uint8_t deviceId)
{
    bool status = FALSE;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SoftStop != 0))
    {
        status = motorDrvHandle2->SoftStop(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(28);
    }
    return (status);
}

/******************************************************//**
 * @brief  Handles the device state machine at each ste
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 * @note Must only be called by the timer ISR
 **********************************************************/
void BSP_MotorControl2_StepClockHandler(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->StepClockHandler != 0))
    {
        motorDrvHandle2->StepClockHandler(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(29);
    }
}
/******************************************************//**
 * @brief  Locks until the device state becomes Inactive
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_WaitWhileActive(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->WaitWhileActive != 0))
    {
        motorDrvHandle2->WaitWhileActive(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(30);
    }
}

/**
  * @}
  */

/** @defgroup BSP_MotorControl2_Control_Functions
  * @{
  */

/******************************************************//**
 * @brief  Issue the Disable command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdDisable(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdDisable != 0))
    {
        motorDrvHandle2->CmdDisable(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(31);
    }
}

/******************************************************//**
 * @brief  Issues the Enable command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdEnable(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdEnable != 0))
    {
        motorDrvHandle2->CmdEnable(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(32);
    }
}

/******************************************************//**
 * @brief  Issues the GetParam command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] param Register adress (BSP_MotorControl2_ABS_POS, BSP_MotorControl2_MARK,...)
 * @retval Register value
 **********************************************************/
uint32_t BSP_MotorControl2_CmdGetParam(uint8_t deviceId,
                                       uint32_t param)
{
    uint32_t value = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdGetParam != 0))
    {
        value = motorDrvHandle2->CmdGetParam(deviceId, param);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(33);
    }
    return (value);
}

/******************************************************//**
 * @brief  Issues the GetStatus command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval Status Register value
 * @note Once the GetStatus command is performed, the flags of the status register
 * are reset. This is not the case when the status register is read with the
 * GetParam command (via the functions ReadStatusRegister or CmdGetParam).
 **********************************************************/
uint16_t BSP_MotorControl2_CmdGetStatus(uint8_t deviceId)
{
    uint16_t status = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdGetStatus != 0))
    {
        status = motorDrvHandle2->CmdGetStatus(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(34);
    }
    return (status);
}

/******************************************************//**
 * @brief  Issues the Nop command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdNop(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdNop != 0))
    {
        motorDrvHandle2->CmdNop(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(35);
    }
}

/******************************************************//**
 * @brief  Issues the SetParam command to the motor driver of the specified device
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] param Register adress (BSP_MotorControl2_ABS_POS, BSP_MotorControl2_MARK,...)
 * @param[in] value Value to set in the register
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdSetParam(uint8_t deviceId,
                                   uint32_t param,
                                   uint32_t value)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdSetParam != 0))
    {
        motorDrvHandle2->CmdSetParam(deviceId, param, value);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(36);
    }
}

/******************************************************//**
 * @brief  Reads the Status Register value
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @retval Status register valued
 * @note The status register flags are not cleared
 * at the difference with CmdGetStatus()
 **********************************************************/
uint16_t BSP_MotorControl2_ReadStatusRegister(uint8_t deviceId)
{
    uint16_t status = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->ReadStatusRegister != 0))
    {
        status = motorDrvHandle2->ReadStatusRegister(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(37);
    }
    return (status);
}

/******************************************************//**
 * @brief  Releases the motor driver (pin set to High) of all devices
 * @param  None
 * @retval None
 **********************************************************/
void BSP_MotorControl2_ReleaseReset(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->ReleaseReset != 0))
    {
        motorDrvHandle2->ReleaseReset();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(38);
    }
}

/******************************************************//**
 * @brief  Resets the motor driver (reset pin set to low) of all devices
 * @param  None
 * @retval None
 **********************************************************/
void BSP_MotorControl2_Reset(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->Reset != 0))
    {
        motorDrvHandle2->Reset();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(39);
    }
}

/******************************************************//**
 * @brief  Set the stepping mode
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] stepMod from full step to 1/16 microstep as specified in enum BSP_MotorControl2_STEP_SEL_t
 * @retval None
 **********************************************************/
void BSP_MotorControl2_SelectStepMode(uint8_t deviceId, motorStepMode_t stepMod)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SelectStepMode != 0))
    {
        motorDrvHandle2->SelectStepMode(deviceId, stepMod);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(40);
    }
}

/******************************************************//**
 * @brief  Specifies the direction
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES - 1)
 * @param[in] dir FORWARD or BACKWARD
 * @note The direction change is only applied if the device
 * is in INACTIVE state
 * @retval None
 **********************************************************/
void BSP_MotorControl2_SetDirection(uint8_t deviceId, motorDir_t dir)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SetDirection != 0))
    {
        motorDrvHandle2->SetDirection(deviceId, dir);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(41);
    }
}

/******************************************************//**
 * @brief Issues Go To Dir command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] dir movement direction
 * @param[in] abs_pos absolute position where requested to move
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdGoToDir(uint8_t deviceId, motorDir_t dir, int32_t abs_pos)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdGoToDir != 0))
    {
        motorDrvHandle2->CmdGoToDir(deviceId, dir, abs_pos);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(42);
    }
}

/******************************************************//**
 * @brief Checks if at least one device is busy by checking
 * busy pin position.
 * The busy pin is shared between all devices.
 * @param None
 * @retval One if at least one device is busy, otherwise zero
 **********************************************************/
uint8_t BSP_MotorControl2_CheckBusyHw(void)
{
    uint8_t value = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CheckBusyHw != 0))
    {
        value = motorDrvHandle2->CheckBusyHw();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(43);
    }
    return (value);
}

/******************************************************//**
 * @brief Checks if at least one device has an alarm flag set
 * by reading flag pin position.
 * The flag pin is shared between all devices.
 * @param None
 * @retval One if at least one device has an alarm flag set ,
 * otherwise zero
 **********************************************************/
uint8_t BSP_MotorControl2_CheckStatusHw(void)
{
    uint8_t value = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CheckStatusHw != 0))
    {
        value = motorDrvHandle2->CheckStatusHw();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(44);
    }
    return (value);
}

/******************************************************//**
 * @brief Issues Go Until command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] action ACTION_RESET or ACTION_COPY
 * @param[in] dir movement direction
 * @param[in] speed
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdGoUntil(uint8_t deviceId, motorAction_t action, motorDir_t dir, uint32_t speed)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdGoUntil != 0))
    {
        motorDrvHandle2->CmdGoUntil(deviceId, action, dir, speed);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(45);
    }
}

/******************************************************//**
 * @brief Immediately stops the motor and disable the power bridge.
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdHardHiZ(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdHardHiZ != 0))
    {
        motorDrvHandle2->CmdHardHiZ(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(46);
    }
}

/******************************************************//**
 * @brief Issues Release SW command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] action
 * @param[in] dir movement direction
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdReleaseSw(uint8_t deviceId, motorAction_t action, motorDir_t dir)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdReleaseSw != 0))
    {
        motorDrvHandle2->CmdReleaseSw(deviceId, action, dir);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(47);
    }
}

/******************************************************//**
 * @brief Issues Reset Device command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdResetDevice(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdResetDevice != 0))
    {
        motorDrvHandle2->CmdResetDevice(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(48);
    }
}

/******************************************************//**
 * @brief Issues Reset Pos command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 **********************************************************/


/******************************************************//**
 * @brief Issues Run command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] dir Movement direction (FORWARD, BACKWARD)
 * @param[in] speed in steps/s
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdRun(uint8_t deviceId, motorDir_t dir, uint32_t speed)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdRun != 0))
    {
        motorDrvHandle2->CmdRun(deviceId, dir, speed);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(50);
    }
}

/******************************************************//**
 * @brief Issues Soft HiZ command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdSoftHiZ(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdSoftHiZ != 0))
    {
        motorDrvHandle2->CmdSoftHiZ(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(51);
    }
}

/******************************************************//**
 * @brief Issues Step Clock command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] dir Movement direction (FORWARD, BACKWARD)
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdStepClock(uint8_t deviceId, motorDir_t dir)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdStepClock != 0))
    {
        motorDrvHandle2->CmdStepClock(deviceId, dir);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(52);
    }
}

/******************************************************//**
 * @brief Fetch and clear status flags of all devices
 * by issuing a GET_STATUS command simultaneously
 * to all devices.
 * Then, the fetched status of each device can be retrieved
 * by using the BSP_MotorControl2_GetFetchedStatus function
 * provided there is no other calls to functions which
 * use the SPI in between.
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl2_FetchAndClearAllStatus(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->FetchAndClearAllStatus != 0))
    {
        motorDrvHandle2->FetchAndClearAllStatus();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(53);
    }
}

/******************************************************//**
 * @brief Get the value of the STATUS register which was
 * fetched by using BSP_MotorControl2_FetchAndClearAllStatus.
 * The fetched values are available as long as there is
 * no other calls to functions which use the SPI.
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval Last fetched value of the STATUS register
 **********************************************************/
uint16_t BSP_MotorControl2_GetFetchedStatus(uint8_t deviceId)
{
    uint16_t value = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetFetchedStatus != 0))
    {
        value = motorDrvHandle2->GetFetchedStatus(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(54);
    }
    return (value);
}

/******************************************************//**
 * @brief Return the number of devices in the daisy chain
 * @param None
 * @retval number of devices from 1 to MAX_NUMBER2_OF_DEVICES
 **********************************************************/
uint8_t BSP_MotorControl2_GetNbDevices(void)
{
    uint8_t value = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->GetNbDevices != 0))
    {
        value = motorDrvHandle2->GetNbDevices();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(55);
    }
    return (value);
}

/******************************************************//**
 * @brief Checks if the specified device is busy
 * by reading the Busy bit of its status Register
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval true if device is busy, else false
 **********************************************************/
bool BSP_MotorControl2_IsDeviceBusy(uint8_t deviceId)
{
    bool value = 0;
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->IsDeviceBusy != 0))
    {
        value = motorDrvHandle2->IsDeviceBusy(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(56);
    }
    return (value);
}

/******************************************************//**
 * @brief Sends commands stored in the queue by previously
 * BSP_MotorControl2_QueueCommands
 * @param None
 * @retval None
 *********************************************************/
void BSP_MotorControl2_SendQueuedCommands(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->SendQueuedCommands != 0))
    {
        motorDrvHandle2->SendQueuedCommands();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(57);
    }
}

/******************************************************//**
 * @brief Put commands in queue before synchronous sending
 * done by calling BSP_MotorControl2_SendQueuedCommands.
 * Any call to functions that use the SPI between the calls of
 * BSP_MotorControl2_QueueCommands and BSP_MotorControl2_SendQueuedCommands
 * will corrupt the queue.
 * A command for each device of the daisy chain must be
 * specified before calling BSP_MotorControl2_SendQueuedCommands.
 * @param[in] deviceId deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @param[in] param Command to queue (all BSP_MotorControl commmands
 * except SET_PARAM, GET_PARAM, GET_STATUS)
 * @param[in] value argument of the command to queue
 * @retval None
 *********************************************************/
void BSP_MotorControl2_QueueCommands(uint8_t deviceId, uint8_t param, int32_t value)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->QueueCommands != 0))
    {
        motorDrvHandle2->QueueCommands(deviceId, param, value);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(58);
    }
}

/******************************************************//**
 * @brief  Locks until all devices become not busy
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl2_WaitForAllDevicesNotBusy(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->WaitForAllDevicesNotBusy != 0))
    {
        motorDrvHandle2->WaitForAllDevicesNotBusy();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(59);
    }
}

/******************************************************//**
 * @brief Handler of the busy interrupt which calls the user callback (if defined)
 * @param None
 * @retval None
 **********************************************************/
void BSP_MotorControl2_BusyInterruptHandler(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->BusyInterruptHandler != 0))
    {
        motorDrvHandle2->BusyInterruptHandler();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(60);
    }
}

/******************************************************//**
 * @brief Issues Soft Stop command
 * @param[in] deviceId (from 0 to MAX_NUMBER2_OF_DEVICES-1 )
 * @retval None
 **********************************************************/
void BSP_MotorControl2_CmdSoftStop(uint8_t deviceId)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->CmdSoftStop != 0))
    {
        motorDrvHandle2->CmdSoftStop(deviceId);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(61);
    }
}

/******************************************************//**
 * @brief  Start the step clock by using the given frequency
 * @param[in] newFreq in Hz of the step clock
 * @retval None
 * @note The frequency is directly the current speed of the device
 **********************************************************/
void BSP_MotorControl2_StartStepClock(uint16_t newFreq)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->StartStepClock != 0))
    {
        motorDrvHandle2->StartStepClock(newFreq);
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(62);
    }
}

/******************************************************//**
 * @brief  Stops the PWM uses for the step clock
 * @param  None
 * @retval None
 **********************************************************/
void BSP_MotorControl2_StopStepClock(void)
{
    if ((motorDrvHandle2 != 0) && (motorDrvHandle2->StopStepClock != 0))
    {
        motorDrvHandle2->StopStepClock();
    }
    else
    {
        MOTOR_CONTROL_ERROR_UNDEFINED_FUNCTION2(63);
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
