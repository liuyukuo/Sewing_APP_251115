#ifndef __SPI3_H
#define __SPI3_H
#include "stm32f10x.h"



//SPI对应的各个单片机引脚
#define  SPI_Sim_CS    GPIO_Pin_0
#define  SPI_Sim_SCK   GPIO_Pin_1
#define  SPI_Sim_MOSI  GPIO_Pin_3
#define  SPI_Sim_MISO  GPIO_Pin_2
//芯片8860的是能引脚
#define  SPI_8860_ENABLE  GPIO_Pin_0  //2022.05.12 
//用于SPI通信的设备数量
#define  SPIDevNum      4

typedef union
{
	struct Val
	{
		unsigned int v0: 1;
		unsigned int v1: 1;
		unsigned int v2: 1;
		unsigned int v3: 1;
		unsigned int v4: 1;
		unsigned int v5: 1;
		unsigned int v6: 1;
		unsigned int v7: 1;
		
		unsigned int v8: 1;
		unsigned int v9: 1;
		unsigned int v10: 1;
		unsigned int v11: 1;
		unsigned int v12: 1;
		unsigned int v13: 1;
		unsigned int v14: 1;
		unsigned int v15: 1;
		
		unsigned int v16: 1;
		unsigned int v17: 1;
		unsigned int v18: 1;
		unsigned int v19: 1;
		unsigned int v20: 1;
		unsigned int v21: 1;
		unsigned int v22: 1;
		unsigned int v23: 1;
	} StructVal;
	
	unsigned long longVal;
	unsigned char cVal[4];	
}VALVEUNION;
extern VALVEUNION ValveUnion;


//气阀状态枚举
typedef enum
{
    ValveIn       = 0x01,
    ValveOut      = 0x00
} ValveInOut;

//SPI发送状态枚举
typedef enum
{
    SPI_OK       = 0x00,
    SPI_ERROR    = 0x01,
    SPI_BUSY     = 0x02,
    SPI_TIMEOUT  = 0x03
} StatusDef;

//电磁阀状态信息
extern uint8_t s_ValveData[8];   //2025.11.14
//缝头气阀SPI通信数据接受数组
extern uint8_t Receive[4];


//测试用的存储器用于存储上次测试数据
//
extern uint8_t s_ValveDataPre[4];

extern u8 InitValvaStatus[4] ; //定义初始化状态
extern u8 LastStatus[4] ;     //接收到的状态



void SPI_Sim_Write(u8 sta);




//spi3模拟引脚初始化
void SPI3_GPIO_Init(void);
//单字节读写
StatusDef  SPI_Sim_WriteRead(uint8_t txData, uint8_t *RxBuf,unsigned char Dir);
//通过SPI发送数据 ---1亮 进，0灭 退
uint8_t DataWrite(uint8_t *pToTransmitByte, uint8_t *pReceivedByte, uint8_t nbDevices);
//读错误寄存器
uint8_t CmdGetFaultReg(uint16_t *pReceivedByte, uint8_t nbDevices);
//复位错误寄存器
void CmdResFaultReg(void);
//读控制寄存器
void CmdReadCtrReg(uint8_t *pReceivedByte, uint8_t nbDevices);
//读数据寄存器
void CmdReadDataReg(uint8_t *pReceivedByte, uint8_t nbDevices);


//数据转换--头尾次序改变
u8 Convert_Byte_uint8(u8 Data);
u16 Convert_Byte_uint16(u16 Data);


//互锁检查
u8 InterlockCheck(uint8_t *pToTransmitByte);

//void SetValveData(uint32_t pToTransmitByte);
//通过传入位号改变电磁阀状态
void ChangeValveByBit(u8 ValveID, ValveInOut Inout);
//通过传入数据改变电磁阀状态
void ChangeValveByData(uint8_t *pToTransmitByte, uint8_t nbDevices);

//void ChangeValByData(VALVEUNION NewState);

#endif
