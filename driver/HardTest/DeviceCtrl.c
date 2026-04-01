#include "DeviceCtrl.h"
#include "motor.h"
#include "MotorTest.h"
#include "Public.h"
#include "CanWork.h"
#include "powerstep.h"
#include "motorcontrol.h"
#include "ToeTechnology.h"
#include "DeviceCtrl.h"
#include "MotorTest.h"

#define  Octave    1  //脉冲备数 400*4=1600  8倍频    400*2=800 4倍频 
//定义函数指针
MOTORCMD *MotorCmd;

//定义两路spi函数列表    函数文件在  motorcontrol.c里 定义的函数指针在DeviceCtrl.h文件里
MOTORCMD  MotorCtrl1 =
{
	BSP_MotorControl1_AttachErrorHandler,	//错误处理
	BSP_MotorControl1_AttachFlagInterrupt,	//FLAG中断
	BSP_MotorControl1_AttachBusyInterrupt,	//FLAG中断处理

	BSP_MotorControl1_GoHome,            //电机回零位   
	BSP_MotorControl1_GoMark,	    //运行到MARK点
	BSP_MotorControl1_GoTo,              //运行到目标位置
	BSP_MotorControl1_Move,        //按步数在某方向运行
	BSP_MotorControl1_CmdGoToDir,	//按某个方向走到目标位置
	BSP_MotorControl1_CmdGoUntil,	//运行直到信号接入
	BSP_MotorControl1_CmdReleaseSw,
	BSP_MotorControl1_CmdRun,	//按某速度在某方向一直转
	BSP_MotorControl1_CmdStepClock,		//步进时钟模式开启
	BSP_MotorControl1_StartStepClock,//步进时钟模式下按照某频率运行
	BSP_MotorControl1_StopStepClock,	//步进时钟模式结束

	BSP_MotorControl1_CmdGetParam,       //获取寄存器数据
	BSP_MotorControl1_GetCurrentSpeed,    //获取当前速度
	BSP_MotorControl1_GetDeceleration,        //获取当前减速度
	BSP_MotorControl1_GetMark,	//获取MARK点的位置
	BSP_MotorControl1_GetMaxSpeed,	//获取最大速度
	BSP_MotorControl1_GetMinSpeed,	//获取最小速度
	BSP_MotorControl1_GetPosition,	//获取当前位置
	BSP_MotorControl1_GetDeviceState,	//获取设备运行状态--加速/减速/匀速/停止
	BSP_MotorControl1_CmdGetStatus,	  //获取设备状态--是否异常等

	BSP_MotorControl1_CmdSoftStop,        //电机慢停止
	BSP_MotorControl1_HardStop,           //硬停止
	BSP_MotorControl1_CmdSoftHiZ,         //软失能
	BSP_MotorControl1_CmdHardHiZ,         //硬失能
	BSP_MotorControl1_CmdResetDevice,	//设备复位

	BSP_MotorControl1_SetHome,            //设置当前位置为零位
	BSP_MotorControl1_SetMark,	//设置当前位置为MARK点
	BSP_MotorControl1_CmdSetParam,        //写数据到寄存器

	BSP_MotorControl1_WaitWhileActive,    //等待电机停转
	BSP_MotorControl1_SelectStepMode,  //选择微步模式

	BSP_MotorControl1_IsDeviceBusy    //查询状态忙不忙
};

MOTORCMD  MotorCtrl2 =
{
	BSP_MotorControl2_AttachErrorHandler,   //错误处理
	BSP_MotorControl2_AttachFlagInterrupt,	//FLAG中断
	BSP_MotorControl2_AttachBusyInterrupt,  //FLAG中断处理

	BSP_MotorControl2_GoHome,            //电机回零位
	BSP_MotorControl2_GoMark,       //运行到MARK点
	BSP_MotorControl2_GoTo,              //运行到目标位置
	BSP_MotorControl2_Move,    //按步数在某方向运行
	BSP_MotorControl2_CmdGoToDir,  //按某个方向走到目标位置
	BSP_MotorControl2_CmdGoUntil,	//运行直到信号接入
	BSP_MotorControl2_CmdReleaseSw,  //运行直到信号释放
	BSP_MotorControl2_CmdRun,	//按某速度在某方向一直转
	BSP_MotorControl2_CmdStepClock,	//步进时钟模式开启
	BSP_MotorControl2_StartStepClock,//步进时钟模式下按照某频率运行
	BSP_MotorControl2_StopStepClock,//步进时钟模式下按照某频率运行

	BSP_MotorControl2_CmdGetParam,       //获取寄存器数据
	BSP_MotorControl2_GetCurrentSpeed,    //获取当前速度
	BSP_MotorControl2_GetDeceleration,       //获取当前减速度
	BSP_MotorControl2_GetMark,	//获取MARK点的位置
	BSP_MotorControl2_GetMaxSpeed,	//获取最大速度
	BSP_MotorControl2_GetMinSpeed,	//获取最小速度
	BSP_MotorControl2_GetPosition,	//获取当前位置
	BSP_MotorControl2_GetDeviceState,	//获取设备运行状态--加速/减速/匀速/停止
	BSP_MotorControl2_CmdGetStatus,	  //获取设备状态--是否异常等

	BSP_MotorControl2_CmdSoftStop,       //电机慢停止
	BSP_MotorControl2_HardStop,      //硬停止
	BSP_MotorControl2_CmdSoftHiZ,    //软失能
	BSP_MotorControl2_CmdHardHiZ,    //硬失能
	BSP_MotorControl2_CmdResetDevice, //设备复位

	BSP_MotorControl2_SetHome,           //设置当前位置为零位
	BSP_MotorControl2_SetMark,	     //设置当前位置为MARK点
	BSP_MotorControl2_CmdSetParam,       //写数据到寄存器

	BSP_MotorControl2_WaitWhileActive,   //等待电机停转
	BSP_MotorControl2_SelectStepMode,  //选择微步模式
	BSP_MotorControl2_IsDeviceBusy    //查询状态忙不忙
};




//错误处理
void MotorControl_AttachErrorHandler(void (*callback)(uint16_t))
{
	MotorCmd->BSP_MotorControl_AttachErrorHandler(callback);
}
//FLAG中断处理
void MotorControl_AttachFlagInterrupt(void (*callback)(void))
{
	MotorCmd->BSP_MotorControl_AttachFlagInterrupt(callback);
}
//BUSY中断处理
void MotorControl_AttachBusyInterrupt(void (*callback)(void))
{
	MotorCmd->BSP_MotorControl_AttachBusyInterrupt(callback);
}



//归零
void MotorControl_CmdGoHome(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_CmdGoHome(s_MtrIDBkp);
}

//运行到MARK点
void MotorControl_CmdGoMark(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_CmdGoMark(s_MtrIDBkp);
}

unsigned int  JudgeStepDir(uint8_t MotorId)
{
    //2022.8.4  (MotorId == TubeLRMotor) ||   倾斜马达变正转
	if ( (MotorId == PlateUDMotor) || (MotorId == PlateArmMotor) || (MotorId == SewPlateMotor)) 
	{
		return 1;
	}
	else
	{
		return 0;
	}

}

//电机移动到指定位置
void MotorControl_CmdGoTo(uint8_t MotorId, int32_t AbsPos)
{
	MotorIDCharge(MotorId);
	if (JudgeStepDir(MotorId) == 1)
	{
		MotorCmd->BSP_MotorControl_CmdGoTo(s_MtrIDBkp, -(AbsPos*Octave));
	}
	else
	{
		MotorCmd->BSP_MotorControl_CmdGoTo(s_MtrIDBkp, AbsPos*Octave);
	}
}

//按步数在某方向运行
void MotorControl_CmdMove(uint8_t MotorId, motorDir_t direction, uint32_t stepCount)
{
	MotorIDCharge(MotorId);//检查是否通过SPI1总线控制.真正决定是第一路还是第二路是通过是由MotorCmd = &MotorCtrl1还是&MotorCtrl1决定的
	if (JudgeStepDir(MotorId) == 1)
	{
		MotorCmd->BSP_MotorControl_CmdMove(s_MtrIDBkp, !direction, stepCount*Octave);
	}
	else
	{
		MotorCmd->BSP_MotorControl_CmdMove(s_MtrIDBkp, direction, stepCount*Octave);
	}
}

//按某个方向走到目标位置
void MotorControl_CmdGoToDir(uint8_t MotorId, motorDir_t dir, int32_t abs_pos)
{
	MotorIDCharge(MotorId);
	if (JudgeStepDir(MotorId) == 1)
	{
		MotorCmd->BSP_MotorControl_CmdGoToDir(s_MtrIDBkp, !dir, abs_pos*Octave);
	}
	else
	{
		MotorCmd->BSP_MotorControl_CmdGoToDir(s_MtrIDBkp, dir, abs_pos*Octave);
	}
}

//运行直到信号接入
void MotorControl_CmdGoUntil(uint8_t MotorId, motorAction_t action, motorDir_t dir, uint32_t speed)
{
	MotorIDCharge(MotorId);
	if (JudgeStepDir(MotorId) == 1)
	{
		MotorCmd->BSP_MotorControl_CmdGoUntil(s_MtrIDBkp, action, !dir, speed);
	}
	else
	{
		MotorCmd->BSP_MotorControl_CmdGoUntil(s_MtrIDBkp, action, dir, speed);
	}
}

//运行直到信号释放
void MotorControl_CmdReleaseSw(uint8_t MotorId, motorAction_t action, motorDir_t dir)
{
	MotorIDCharge(MotorId);
	MotorIDCharge(MotorId);
	if (JudgeStepDir(MotorId) == 1)
	{
		MotorCmd->BSP_MotorControl_CmdReleaseSw(s_MtrIDBkp, action, !dir);
	}
	else
	{
		MotorCmd->BSP_MotorControl_CmdReleaseSw(s_MtrIDBkp, action, dir);
	}
}

//按某速度在某方向一直转
void MotorControl_CmdRun(uint8_t MotorId, motorDir_t dir, uint32_t speed)
{
	MotorIDCharge(MotorId);
	if (JudgeStepDir(MotorId) == 1)
	{
		MotorCmd->BSP_MotorControl_CmdRun(s_MtrIDBkp, !dir, speed);
	}
	else
	{
		MotorCmd->BSP_MotorControl_CmdRun(s_MtrIDBkp, dir, speed);
	}
}

//步进时钟模式开始
void MotorControl_CmdStepClock(uint8_t MotorId, motorDir_t dir)
{
	MotorIDCharge(MotorId);
	if (JudgeStepDir(MotorId) == 1)
	{
		MotorCmd->BSP_MotorControl_CmdStepClock(s_MtrIDBkp , !dir);
	}
	else
	{
		MotorCmd->BSP_MotorControl_CmdStepClock(s_MtrIDBkp , dir);
	}
}

//步进时钟模式下按照某频率运行
void  MotorControl_StartStepClock(uint16_t newFreq)
{
	MotorCmd->BSP_MotorControl_StartStepClock(newFreq);
}

//步进时钟模式结束
void  MotorControl_StopStepClock(void)
{
	MotorCmd->BSP_MotorControl_StopStepClock();
}


//获取寄存器的数据
uint32_t MotorControl_GetParam(uint8_t MotorId, uint32_t Param)
{
	uint32_t value = 0 ;
	MotorIDCharge(MotorId);
	value = MotorCmd->BSP_MotorControl_GetParam(s_MtrIDBkp, Param);
	return value;
}

//获取当前速度
uint16_t MotorControl_GetCurrentSpeed(uint8_t MotorId)
{
	uint16_t value = 0 ;
	MotorIDCharge(MotorId);
	value = MotorCmd->BSP_MotorControl_GetCurrentSpeed(s_MtrIDBkp);
	return(value);
}

//获取当前减速度
uint16_t MotorControl_GetDeceleration(uint8_t MotorId)
{
	uint16_t value = 0 ;
	MotorIDCharge(MotorId);
	value = MotorCmd->BSP_MotorControl_GetCurrentSpeed(s_MtrIDBkp);
	return(value);
}

//获取MARK点的位置
int32_t MotorControl_GetMark(uint8_t MotorId)
{
	int32_t value = 0 ;
	MotorIDCharge(MotorId);
	value = MotorCmd->BSP_MotorControl_GetMark(s_MtrIDBkp);
	return(value);
}
//获取最大速度
extern uint16_t MotorControl_GetMaxSpeed(uint8_t MotorId)
{
	uint16_t value = 0 ;
	MotorIDCharge(MotorId);
	value = MotorCmd->BSP_MotorControl_GetMaxSpeed(s_MtrIDBkp);
	return(value);
}
//获取最小速度
extern uint16_t MotorControl_GetMinSpeed(uint8_t MotorId)
{
	uint16_t value = 0 ;
	MotorIDCharge(MotorId);
	value = MotorCmd->BSP_MotorControl_GetMinSpeed(s_MtrIDBkp);
	return(value);
}
//获取当前位置
extern int32_t MotorControl_GetPosition(uint8_t MotorId)
{
	int32_t value = 0 ;
	MotorIDCharge(MotorId);
	value =MotorCmd->BSP_MotorControl_GetPosition(s_MtrIDBkp);  //s_MtrIDBkp  2022.8.1
    
	if (JudgeStepDir(MotorId) == 1)
	{
		return(-(value/Octave));
	}
	else
	{
		return(value/Octave);
	}
}

//获取设备运行状态--加速/减速/匀速/停止
motorState_t MotorControl_GetDeviceState(uint8_t MotorId)
{
	motorState_t state = INACTIVE;
	MotorIDCharge(MotorId);
	state = MotorCmd->BSP_MotorControl_GetDeviceState(s_MtrIDBkp);
	return(state);
}

//获取设备状态--是否异常等
uint16_t MotorControl_GetStatus(uint8_t MotorId)
{
	uint16_t value = 0 ;
	MotorIDCharge(MotorId);
	value = MotorCmd->BSP_MotorControl_GetStatus(s_MtrIDBkp);
	return(value);
}


//电机软停止
void MotorControl_CmdSoftStop(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_CmdSoftStop(s_MtrIDBkp);
}
//硬停止
void MotorControl_CmdHardStop(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_CmdHardStop(s_MtrIDBkp);
}
//软失能
void MotorControl_CmdSoftHiZ(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_CmdSoftHiZ(s_MtrIDBkp);
}
//硬失能
void MotorControl_CmdHardHiZ(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_CmdHardHiZ(s_MtrIDBkp);
}
//设备复位
void MotorControl_CmdResetDevice(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_CmdResetDevice(s_MtrIDBkp);
}



//电机置零
void MotorControl_SetHome(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_SetHome(s_MtrIDBkp);
}

//设置当前位置为MARK点
void  MotorControl_SetMark(uint8_t MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_SetMark(s_MtrIDBkp);
}

//设置电机某寄存器的值
void MotorControl_SetParam(uint8_t MotorId, uint32_t Param, uint32_t Value)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_SetParam(s_MtrIDBkp, Param, Value);
}
//等待电机停止
void MotorControl_WaitWhileActive(u8 MotorId)
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_WaitWhileActive(s_MtrIDBkp);
}
//选择微步模式
void MotorControl_SelectStepMode(uint8_t MotorId,  motorStepMode_t stepMod )
{
	MotorIDCharge(MotorId);
	MotorCmd->BSP_MotorControl_SelectStepMode(s_MtrIDBkp, stepMod);
}

//查询状态忙不忙
bool MotorControl_IsDeviceBusy(uint8_t MotorId)
{
	// True(1) 为忙
	bool value;
	MotorIDCharge(MotorId);
	value = MotorCmd->BSP_MotorControl_IsDeviceBusy(s_MtrIDBkp);
	return value;
}

