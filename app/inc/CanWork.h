/*********************************************************************************************************
CanWork.c head files
Develop by winsme
*********************************************************************************************************/
#ifndef __CANWORK_H_
#define __CANWORK_H_
#include "main.h"

//文件大小
extern u32 s_Size;
//当前文件包ID
extern u32 s_DataPkgID;
//CRC16
extern u16 s_CRC16;
//数据异常标记
extern u8 s_DataExceptionFlag;
//设备版本号
extern u8 s_DevAppVer[3];

//电机测试中的电机初始ID
extern u8 s_RevMotorID;

//缝头步序
extern u8 s_SewingStep;
//回复主机时的大步号
extern u8 s_SewBigStep;
//步序循环当前步号
extern u8 s_CycleCurStep;
//缝头复位ID号  1是基本复位  2是缝头复位01  依次类推...
extern u8 s_ResetID;

//缝头工艺停止标志位
extern u8 s_StopFlag;

//CAN接收数据处理
extern void CAN_Recv_Process(CANRECVINFO CanRecvDataInfo);

//处理接收到的报文
extern void TreatRecvBuf(u8 cCmdData);

//接收报文处理
extern void RecvMassageHand(void);

//CAN通信主处理
extern void ScanCanWork(void);

//CAN通信处理工艺
extern void SewTecWork(void);

//缝头复位工艺应答
extern int SewResetTechAck(void);

//缝头工艺应答
extern int SewTechAck(void);

//缝头控制指令动作
extern void SewCtrlWork(void);

//缝头校准动作控制
extern void SewCheckCtrlWork(void);

//自动发送应答
extern void AutoSendAck(void);

//设备发送心跳请求
extern void DevHeartBeat_Send(void);

//设备心跳请求接收
extern u8 DevHeartBeat_Recv(void);

//设备注册请求发送
extern void DevRegistert_Send(void);

//设备注册请求接收 C->S 设备地址+设备指令   		返回状态(1B)+设备序列号(6B)+设备状态(2B)+预留(1B)
extern u8 DevRegistert_Recv(void);

//设备控制指令请求发送
extern void DevControlCmd_Send(void);

//缝头复位指令回复
extern void SewResetAck_Send(u8 cMode);

//缝头工艺指令回复
extern void SewTechAsk_Send(u8 cMode);


//11 C->S 设备地址+设备指令			返回状态(1B)+文件类型(1B)+版本号(3B)+预留(5B)
extern void DevSendFileStart_Send(void);

//12 C->S 设备地址+设备指令   		返回状态(1B)+文件类型(1B)+当前包数(3B)+预留(5B)
extern void DevSendFileData_Send(u8 cState, int iDataPkgID);

//13 C->S 设备地址+设备指令 	返回状态(1B)+文件类型(1B)+版本号(3B)+预留(5B)
extern void DevSendFileEnd_Send(u8 cResult);

//CAN 发送数据
extern int CAN_SendData(u8 *bSendBuf, u8 cLen);


//------------------缝头报警发送(C-> S主动)--------------------

//  C->S  设备信号错误报警
extern void SignAlarmCmd_Send(u8 AlaNum,u8 *Array);


//------------------查询指令回馈--------------------
//  C->S  发送电机位置数据
extern void SewMotorPosAsk_Send(u8 MotorID);

//  C->S  当前步骤信息发送
extern void SewStepInfoAsk_Send(void);

// C->S 当前模式等信息回复
extern void SewModeAsk_Send(void);

// C->S   信号报警号答复
extern void SewSigAlarmAsk_Send(void);

// C->S   气阀报警号答复
extern void SewValAlarmAsk_Send(void);

// C->S   气阀信息回复
extern void SewAirValAsk_Send(void);

// C->S   缝头风门位置回复 8
extern void  SewWindPosAsk_Send(int iMotorPos);

//C->S 主动控制袜机气阀 9
extern void  SewSockAsk_Send(u8 cID, u8 cStatus);




#endif
