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
*日   期：2020-11-01
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/
#ifndef  __FSMC_H
#define  __FSMC_H
#include "sys.h"

#define FSMC_Addr_PinD      (GPIO_Pin_11|GPIO_Pin_12|GPIO_Pin_13)  // 2022.05.11 最新修改
#define FSMC_Addr_PinE      (GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6)  // 2022.05.11 最新修改

#define FSMC_Data_PinE   (GPIO_Pin_7|GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_10)
#define FSMC_Data_PinD   (GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_14|GPIO_Pin_15)
#define FSMC_NE_Pin      GPIO_Pin_7
#define FSMC_NWE_Pin     GPIO_Pin_5
#define FSMC_NOE_Pin     GPIO_Pin_4
#define FSMC_MCO_Pin     GPIO_Pin_8

#define Bank1_SRAM1_ADDR    ((u32)0x60000000)
#define Bank1_SRAM2_ADDR    ((u32)0x64000000)
#define Bank1_SRAM3_ADDR    ((u32)0x68000000)
#define Bank1_SRAM4_ADDR    ((u32)0x6c000000)

/*****************************>FSMC存储地址的宏定义****************************/
#define Test_Addr               ((u32)0x00000000)   //读写测试、临时使用的地址

#define ExSgnAddrA              ((u32)0X010000)   //外部信号1
#define ExSgnAddrB              ((u32)0x020000)   //外部信号2
#define ExSgnAddrC              ((u32)0x030000)   //外部信号3
#define ExSgnAddrD              ((u32)0x040000)   //外部信号4
#define ExSgnAddrE              ((u32)0x050000)   //外部信号5
#define ExSgnAddrF              ((u32)0x060000)   //外部信号6


#define EncRstAddr              ((u32)0x070000)   //编码器复位地址
#define LedLevelAddr            ((u32)0x080000)   //背景灯LED亮度调节

//袜筒升降
#define TubeUDAddrFH              ((u32)0x100000)   //袜筒升降编码器信号正转高位
#define TubeUDAddrFL              ((u32)0x110000)   //袜筒升降编码器信号正转低位
#define TubeUDAddrZH              ((u32)0x120000)   //袜筒升降编码器信号反转高位
#define TubeUDAddrZL              ((u32)0x130000)   //袜筒升降编码器信号反转低位
//摆臂左右
#define PlateLRAddrFH              ((u32)0x140000)   //摆臂左右编码器信号正转高位
#define PlateLRAddrFL              ((u32)0x150000)   //摆臂左右编码器信号正转低位
#define PlateLRAddrZH              ((u32)0x160000)   //摆臂左右编码器信号反转高位
#define PlateLRAddrZL              ((u32)0x170000)   //摆臂左右编码器信号反转低位 
//摆臂上下
#define PlateUDAddrFH              ((u32)0x180000)   //摆臂上下编码器信号正转高位  0x180000
#define PlateUDAddrFL              ((u32)0x190000)   //摆臂上下编码器信号正转低位  0x190000
#define PlateUDAddrZH              ((u32)0x1A0000)   //摆臂上下编码器信号反转高位
#define PlateUDAddrZL              ((u32)0x1B0000)   //摆臂上下编码器信号反转低位 
//缝齿电机
#define SewPlateAddrFH              ((u32)0x1C0000)   //缝齿电机编码器信号正转高位
#define SewPlateAddrFL              ((u32)0x1D0000)   //缝齿电机编码器信号正转低位
#define SewPlateAddrZH              ((u32)0x1E0000)   //缝齿电机编码器信号反转高位
#define SewPlateAddrZL              ((u32)0x1F0000)   //缝齿电机编码器信号反转低位 

//风门电机
#define WindDirFAddr                 ((u32)0x200000)   //风门电机的正转地址
#define WindDirBAddr                 ((u32)0x210000)   //风门电机的反转地址
#define WindEnaAddr                  ((u32)0x220000)   //风门电机的使能地址
#define WindDisAddr                  ((u32)0x230000)   //风门电机的失能地址

//2023.7.13  逻辑版本信息
#define VERAddr                  ((u32)0x280000)

/**************************************************************************************/
typedef enum {
MOTORDIS = 0,
MOTORENA = 1
}MotorEnableState;


typedef enum{
SIGNAL1     =    ((long long)0x000000000001),   //翻袜管摆动销子
SIGNAL2     =    ((long long)0x000000000002),   //压盘下降上
SIGNAL3     =    ((long long)0x000000000004),   //压盘下降下
SIGNAL4     =    ((long long)0x000000000008),   //缝头剪刀
SIGNAL5     =    ((long long)0x000000000010),   //缝头线张力
SIGNAL6     =    ((long long)0x000000000020),   //套刺压环
SIGNAL7     =    ((long long)0x000000000040),   //翻袜管上升锁退
SIGNAL8     =    ((long long)0x000000000080),   //翻袜管上升锁进
SIGNAL9     =    ((long long)0x000000000100),   //抓手门感应
SIGNAL10    =    ((long long)0x000000000200),   //摆臂左右电机限位
SIGNAL11    =    ((long long)0x000000000400),   //缝头机零位
SIGNAL12    =    ((long long)0x000000000800),   //摆臂保护
SIGNAL13    =    ((long long)0x000000001000),   //翻转电机限位
SIGNAL14    =    ((long long)0x000000002000),   //翻转电机零位
SIGNAL15    =    ((long long)0x000000004000),   //抓臂抓紧下
SIGNAL16    =    ((long long)0x000000008000),   //抓臂抓紧上
SIGNAL17    =    ((long long)0x000000010000),   //摆臂升降电机零位
SIGNAL18    =    ((long long)0x000000020000),   //摆臂左右电机零位
SIGNAL19    =    ((long long)0x000000040000),   //倾斜电机零位
SIGNAL20    =    ((long long)0x000000080000),   //压盘半位
SIGNAL21    =    ((long long)0x000000100000),   //缝盘电机零位
SIGNAL22    =    ((long long)0x000000200000),   //备用
SIGNAL23    =    ((long long)0x000000400000),   //备用
SIGNAL24    =    ((long long)0x000000800000),   //缝头点动按钮
SIGNAL25    =    ((long long)0x000001000000),   //缝头停止按钮
SIGNAL26    =    ((long long)0x000002000000),   //缝头落袜报警
SIGNAL27    =    ((long long)0x000004000000),   //翻袜管电机零位
SIGNAL28    =    ((long long)0x000008000000),   //翻袜管感应
SIGNAL29    =    ((long long)0x000010000000),   //翻袜筒压板下降
SIGNAL30    =    ((long long)0x000020000000),   //翻袜筒压板上升
SIGNAL31    =    ((long long)0x000040000000),   //探袜感应上
SIGNAL32    =    ((long long)0x000080000000),   //探袜感应下
SIGNAL33    =    ((long long)0x000100000000),   //挂刺放松
SIGNAL34    =    ((long long)0x000200000000),   //挂刺收紧
SIGNAL35    =    ((long long)0x000400000000),   //缝头机后退
SIGNAL36    =    ((long long)0x000800000000),   //缝头机前进
SIGNAL37    =    ((long long)0x001000000000),   //套刺感应
SIGNAL38    =    ((long long)0x002000000000),   //抓柄上限为  抓炳下限位
SIGNAL39    =    ((long long)0x004000000000),   //抓柄上限为零位 2022.8.19
SIGNAL40    =    ((long long)0x008000000000),   //上接翻袜管升
SIGNAL41    =    ((long long)0x010000000000),   //上接翻袜管降
SIGNAL42    =    ((long long)0x020000000000),   //套刺翻转销子
SIGNAL43    =    ((long long)0x040000000000),   // 备用
SIGNAL46    =    ((long long)0x080000000000),   // 备用 （风门电机零位） 上位机44
SIGNAL45    =    ((long long)0x100000000000),   // 备用
SIGNAL44    =    ((long long)0x200000000000),   // 备用
}Exit_Siganl;//外部信号


typedef enum{ 
Serve_Forward            =    0,
Serve_Backward           =    1
}Serve_Dir;


void  FSMC_SRAM_GPIO_Init(void);
void  FSMC_SRAM_Init(void);
void  FSMC_SRAM_WriteBuffer(u8* pTBuffer, u32 WriteAddr, u32 WriteByteSize);
void  FSMC_SRAM_ReadBuffer(u8* pRBuffer, u32 ReadAddr, u32 ReadByteSize);


void  fsmc_sram_test_write(u8 data,u32 WriteAddr);
u8   fsmc_sram_test_read(u32 ReadAddr);
void Speed_Dir_Send(int real_speed,Serve_Dir d);//伺服电机写速度

//获取外部信号 共6组
void Get_ExitSignal(u8* pRBuffer);
//读取电机0位信号
uint16_t Get_MotorZore(void);

//获取编码器数据---总值
u16 Get_Encoder(u8 MotorId);  
//相对于上一步的值
u16 Get_Encoder_Single(u8 MotorId);  
//编码器值处理
u16 Encoder_Handler(u8 MotorId,int16_t Pos);

//编码器值处理
int8_t Encoder_CHeck(u8 MotorId, int16_t Pos); //2022.9.4 

//编码器复位
void EncoderRst(u8 MotorId);
// 编码器复位相关IO初始化
void EncRst_GPIO_Init(void); 

//检查信号互锁
void SigInterlock(u8 State,u8 SigID);


//风门电机使能
void FSMC_MotorEna(MotorEnableState state);
//风门电机的方向发送
void FSMC_MotorDir(u8 MotorDir);

#endif

