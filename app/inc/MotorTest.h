#ifndef __MOTORTEST_H
#define __MOTORTEST_H
#include "stm32f10x.h"
#include "ToeTechnology.h"


#define MotorNmb  (9) //电机数量9个


//正转
extern void MotorFwdMov(u8 MotorId, u16 AbsPos);
//反转
extern void MotorBkwdMov(u8 MotorId, u16 AbsPos);
//归零
extern void MotorGoHome(u8 MotorId);
//往复
extern void MotorRcpMov(u8 MotorId);

//停止
extern void MotorStop(u8 MotorId);
//设置零位
extern void MotorHomeSet(u8 MotorId);
//判断是否超过量程
extern u8 MotorLimJug(u8 MtrID, int32_t AbsPos);
//检查控制是否改变 返回值：0没变化 1改变
extern u8 CheckCmdChange(void);

//电机使能失能
extern void EnaDisable(u8 MotorId);
//电机启动
extern void MotorStart(u8 MotorId, int16_t Position);

extern void MotorGoHome(u8 MotorId);
//正向点动
extern void ForwPiont(u8 MotorId);
//反向点动
extern void BackPiont(u8 MotorId);

//将传入的数据写补码形式，再存入寄存器 :原码 -> 补码
extern int32_t ComplementEX(int16_t PosParam);
//将从寄存器得到的值转成与输入值相同的格式
extern int32_t OriCodeEX(u32 PosParam);

//extern void MotorAction(u8 MotorId);

//备份
extern void MotorWorkParSave(void);
//电机测试参数设置 ******测试时参数与工作不同，进入测试时调用该函数
extern void MotorTestParSet(void);
//电机测试参数释放 ******测试结束时，重新载入工作参数，退出测试时调用
extern void MotorTestParRelease(void);
//电机ID处理
extern void MotorIDCharge(u8 MotorId);
//等待测试电机停止
extern void Test_WaitMotorStop(u8 MotorId, uint32_t AbsPos);


//////////////////////////////////电机复位/////////////////////////////

extern void TubeLRMotorReset(void);

extern void TubeUDMotorReset(void);

extern void PlateUDMotorReset(void);

extern void PlateLRMotorReset(void);

extern void PlateArmMotorReset(void);

extern void SewPlateMotorReset(void);

extern void TongsMotorReset(void);

extern short MotorParameter(short value); //电机参数位置数据读取

/////////////////////////////////////////////////////////////////////////

//简单的工艺测试
void TecMotorTest(u8 DIR);
//缝头回转
void ArmMotor(u8 DIR);
//电机点动
void MotorPoint(u8 ID, u8 Dir);
//单步测试、翻袜管挂起来
void TubeTest(u8 MotorId );
//编码器读取测试
void SewDelayTest(u8 ID);

//风门电机位置控制
void WindPosCtrl(int16_t Position);
//风门电机寻找0位
void WindSetHome(void);


#endif
