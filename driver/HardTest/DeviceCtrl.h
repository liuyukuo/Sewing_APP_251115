#ifndef  __DEVICE_CTRL_H
#define  __DEVICE_CTRL_H

#include "stdint.h"
#include "motor.h"
//声明全局函数指针变量
typedef struct
{
	//错误处理
	void (*BSP_MotorControl_AttachErrorHandler)(void (*callback)(uint16_t));
	//FLAG中断处理
	void (*BSP_MotorControl_AttachFlagInterrupt)(void (*callback)(void));
	//FLAG中断处理
	void (*BSP_MotorControl_AttachBusyInterrupt)(void (*callback)(void));

	//电机回零位
	void (*BSP_MotorControl_CmdGoHome)(uint8_t);
	//运行到MARK点
	void (*BSP_MotorControl_CmdGoMark)(uint8_t);
	//运行到目标位置
	void (*BSP_MotorControl_CmdGoTo)(uint8_t , int32_t);
	//按步数在某方向运行
	void (*BSP_MotorControl_CmdMove)(uint8_t , motorDir_t , uint32_t);
	//按某个方向走到目标位置
	void (*BSP_MotorControl_CmdGoToDir)(uint8_t , motorDir_t , int32_t);
	//运行直到信号接入
	void (*BSP_MotorControl_CmdGoUntil)(uint8_t , motorAction_t , motorDir_t , uint32_t );
        //运行直到信号释放
        void (*BSP_MotorControl_CmdReleaseSw)(uint8_t , motorAction_t , motorDir_t);
	//按某速度在某方向一直转
	void (*BSP_MotorControl_CmdRun)(uint8_t , motorDir_t , uint32_t );
	//步进时钟模式开启
	void (*BSP_MotorControl_CmdStepClock)(uint8_t , motorDir_t );
	//步进时钟模式下按照某频率运行
	void (*BSP_MotorControl_StartStepClock)(uint16_t);
	//步进时钟模式结束
	void (*BSP_MotorControl_StopStepClock)(void);

	//获取寄存器数据
	uint32_t (*BSP_MotorControl_GetParam)(uint8_t, uint32_t);
	//获取当前速度
	uint16_t (*BSP_MotorControl_GetCurrentSpeed)(uint8_t);
	//获取当前减速度
	uint16_t (*BSP_MotorControl_GetDeceleration)(uint8_t);
	//获取MARK点的位置
	int32_t (*BSP_MotorControl_GetMark)(uint8_t);
	//获取最大速度
	uint16_t (*BSP_MotorControl_GetMaxSpeed)(uint8_t);
	//获取最小速度
	uint16_t (*BSP_MotorControl_GetMinSpeed)(uint8_t);
	//获取当前位置
	int32_t (*BSP_MotorControl_GetPosition)(uint8_t);
	//获取设备运行状态--加速/减速/匀速/停止
	motorState_t (*BSP_MotorControl_GetDeviceState)(uint8_t);
	//获取设备状态--是否异常等
	uint16_t (*BSP_MotorControl_GetStatus)(uint8_t );

	//电机慢停止
	void (*BSP_MotorControl_CmdSoftStop)(uint8_t);
	//电机硬停止
	void (*BSP_MotorControl_CmdHardStop)(uint8_t );
	//电机软失能
	void (*BSP_MotorControl_CmdSoftHiZ)(uint8_t );
	//电机硬失能
	void (*BSP_MotorControl_CmdHardHiZ)(uint8_t );
	//设备复位
	void (*BSP_MotorControl_CmdResetDevice)(uint8_t );

	//设置当前位置为零位
	void (*BSP_MotorControl_SetHome)(uint8_t);
	//设置当前位置为MARK点
	void (*BSP_MotorControl_SetMark)(uint8_t );
	//写数据到寄存器
	void (*BSP_MotorControl_SetParam)(uint8_t, uint32_t, uint32_t);

	//等待电机停转
	void (*BSP_MotorControl_WaitWhileActive)(uint8_t);
	//选择微步模式
	void (*BSP_MotorControl_SelectStepMode)(uint8_t ,  motorStepMode_t );
    //查询忙状态
    bool (*BSP_MotorControl_IsDeviceBusy)(uint8_t deviceId);

} MOTORCMD;
extern MOTORCMD *MotorCmd;//MotorCmd是一个函数指针接口结构体，将这个结构体分别与MotorCtrl1和MotorCtrl2结构体成员绑定，真正实现电机驱动的底层函数在MotorCtrl1和MotorCtrl2这两个结构体成员中
//c存放电机驱动函数的结构体分为了两路一路是MotorCtrl1另一路是MotorCtrl2，MotorCtrl1和MotorCtrl2结构体中的成员又被重新命名，如：
//原来是void (*BSP_MotorControl_AttachErrorHandler)(void (*callback)(uint16_t));后被其中一路定义为BSP_MotorControl1_AttachErrorHandler
extern MOTORCMD MotorCtrl1;
extern MOTORCMD MotorCtrl2;


//双路电机整合

//错误处理
extern void MotorControl_AttachErrorHandler(void (*callback)(uint16_t));
//FLAG中断处理
extern void MotorControl_AttachFlagInterrupt(void (*callback)(void));
//BUSY中断处理
extern void MotorControl_AttachBusyInterrupt(void (*callback)(void));

//归零
extern void MotorControl_CmdGoHome(uint8_t MotorId);
//运行到MARK点
extern void MotorControl_CmdGoMark(uint8_t MotorId);
//运行到某位置
extern void MotorControl_CmdGoTo(uint8_t MotorId, int32_t AbsPos);
//按步数在某方向运行
extern void MotorControl_CmdMove(uint8_t MotorId, motorDir_t direction, uint32_t stepCount);
//按某个方向走到目标位置
extern void MotorControl_CmdGoToDir(uint8_t MotorId, motorDir_t dir, int32_t abs_pos);
//运行直到信号接入
extern void MotorControl_CmdGoUntil(uint8_t MotorId, motorAction_t action, motorDir_t dir, uint32_t speed);
//运行直到信号释放
extern void MotorControl_CmdReleaseSw(uint8_t MotorId, motorAction_t action, motorDir_t dir);
//按某速度在某方向一直转
extern void MotorControl_CmdRun(uint8_t MotorId, motorDir_t dir, uint32_t speed);
//步进时钟模式开启
extern void MotorControl_CmdStepClock(uint8_t MotorId, motorDir_t dir);
//步进时钟模式下按照某频率运行
extern void  MotorControl_StartStepClock(uint16_t newFreq);
//步进时钟模式结束
extern void  MotorControl_StopStepClock(void);



//获取某寄存器的值
extern uint32_t MotorControl_GetParam(uint8_t MotorId, uint32_t Param);
//获取当前速度
extern uint16_t MotorControl_GetCurrentSpeed(uint8_t MotorId);
//获取当前减速度
extern uint16_t MotorControl_GetDeceleration(uint8_t MotorId);
//获取MARK点的位置
extern int32_t MotorControl_GetMark(uint8_t MotorId);
//获取最大速度
extern uint16_t MotorControl_GetMaxSpeed(uint8_t MotorId);
//获取最小速度
extern uint16_t MotorControl_GetMinSpeed(uint8_t MotorId);
//获取当前位置
extern int32_t MotorControl_GetPosition(uint8_t MotorId);
//获取设备运行状态--加速/减速/匀速/停止
extern motorState_t MotorControl_GetDeviceState(uint8_t MotorId);
//获取设备状态--是否异常等
extern uint16_t MotorControl_GetStatus(uint8_t MotorId);
//查询状态忙不忙
extern bool MotorControl_IsDeviceBusy(uint8_t MotorId);

//软停止
extern void MotorControl_CmdSoftStop(uint8_t MotorId);
//硬停止
extern void MotorControl_CmdHardStop(uint8_t MotorId);
//软失能
extern void MotorControl_CmdSoftHiZ(uint8_t MotorId);
//硬失能
extern void MotorControl_CmdHardHiZ(uint8_t MotorId);
//设备复位
extern void MotorControl_CmdResetDevice(uint8_t MotorId);



//设置当前位置为零点
extern void MotorControl_SetHome(uint8_t MotorId);
//设置当前位置为MARK点
extern void MotorControl_SetMark(uint8_t MotorId);
//写入寄存器值
extern void MotorControl_SetParam(uint8_t MotorId, uint32_t Param, uint32_t Value);

//等待电机停止
extern void MotorControl_WaitWhileActive(uint8_t MotorId);
//选择微步模式
extern void MotorControl_SelectStepMode(uint8_t MotorId,  motorStepMode_t stepMod );






#endif
