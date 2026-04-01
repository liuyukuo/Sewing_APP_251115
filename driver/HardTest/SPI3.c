#include "SPI3.h"
#include "stm32f10x.h"
#include "Public.h"
#include "main.h"
#include "string.h"

//气阀状态联合体（方便操作）
VALVEUNION ValveUnion;
//电磁阀状态信息
u8 s_ValveData[8] = {0}; //2022.8.25      2025.11.14
//缝头气阀SPI通信数据接受数组
u8 Receive[4];

//测试用的存储器用于存储上次测试数据
u8 s_ValveDataPre[4] = {0}; //2022.8.25 上次送的数据

#define SPI_CS_1   GPIO_SetBits(GPIOA,SPI_Sim_CS)    //片选拉高 GPIO_SetBits(GPIOC,SPI_Sim_CS)
#define SPI_CS_0   GPIO_ResetBits(GPIOA,SPI_Sim_CS)  //片选拉低 GPIO_ResetBits(GPIOC,SPI_Sim_CS)

#define SPI_SCK_1  GPIO_SetBits(GPIOC,SPI_Sim_SCK)   //时钟高
#define SPI_SCK_0  GPIO_ResetBits(GPIOC,SPI_Sim_SCK) //时钟低

#define SPI_MOSI_1   GPIO_SetBits(GPIOC,SPI_Sim_MOSI)   //数据输出高
#define SPI_MOSI_0   GPIO_ResetBits(GPIOC,SPI_Sim_MOSI) //数据输出低

#define SPI_MISO_READ  GPIO_ReadInputDataBit(GPIOC, SPI_Sim_MISO)  //读取的数据

u8 InitValvaStatus[4] = {0x00, 0x00, 0x00, 0x00}; //{0x8A, 0x94, 0x00}; //定义气阀初始化状态
u8 LastStatus[4] = {0};     //接收到的状态

void SPI3_GPIO_Init()
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = SPI_Sim_SCK | SPI_Sim_MOSI | SPI_Sim_MISO;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = SPI_Sim_MISO;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

	GPIO_Init(GPIOC, &GPIO_InitStructure);
	SPI_SCK_0;
	SPI_CS_1;

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = SPI_8860_ENABLE;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

	GPIO_Init(GPIOC, &GPIO_InitStructure); // 原本是GPIOA

	GPIO_ResetBits(GPIOC, SPI_8860_ENABLE);  // 原本是GPIOA
	Delayms(500);
	GPIO_SetBits(GPIOC, SPI_8860_ENABLE);  // 原本是GPIOA

	DataWrite(InitValvaStatus, LastStatus, 4);
	s_ValveData[0] = InitValvaStatus[0];
	s_ValveData[1] = InitValvaStatus[1];
	s_ValveData[2] = InitValvaStatus[2];
	s_ValveData[3] = InitValvaStatus[3];
	memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25

}

StatusDef  SPI_Sim_WriteRead(uint8_t txData, uint8_t *RxBuf, unsigned char Dir)
{
	uint8_t i;
	uint8_t rxData = 0;


	for (i = 0; i < 8; i++)
	{
		//----数据发送
		if (Dir == 0)
		{
			if (txData & 0x80) //2022.4.2    高低位互换
			{
				SPI_MOSI_1;
			}
			else
			{
				SPI_MOSI_0;
			}
			txData <<= 1;

			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			SPI_SCK_1;
			Delayms(2);

			rxData <<= 1;

			if (SPI_MISO_READ)
			{
				rxData |= 0x01;
			}
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			SPI_SCK_0;
			Delayms(2);


		}
		else
		{
			if (txData & 0x01)

			{
				SPI_MOSI_1;
			}
			else
			{
				SPI_MOSI_0;
			}
			txData >>= 1;
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			SPI_SCK_1;
			Delayms(2);

			rxData >>= 1;
			if (SPI_MISO_READ)
			{
				rxData |= 0x01;
			}
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			SPI_SCK_0;
			Delayms(2);
		}
	}
	*RxBuf = rxData;
	return  SPI_OK;
}

uint8_t DataWrite(uint8_t *pToTransmitByte, uint8_t *pReceivedByte, uint8_t nbDevices)
{
  
	u8 i;
	u8  status;

	SPI_SCK_0;
	Delayms(2);
	SPI_CS_0;
	Delayms(2);

	for (i = 0; i < nbDevices; i++)
	{
		// if(i==0)  // 修改2021.12.10
		//{
		//     status = SPI_Sim_WriteRead(*pToTransmitByte&0xe0, pReceivedByte);
		// }
		//  else
		// {
		//    if(i==0) //2022.4.2  改方向和明德兼容
		//   {
		//方向送
		status = SPI_Sim_WriteRead(*pToTransmitByte, pReceivedByte, 1);
		//     }
		//        else
		//        {
		//           status = SPI_Sim_WriteRead(*pToTransmitByte, pReceivedByte,0);
		//
		//         }
		// }
		pReceivedByte++;
		pToTransmitByte++;

	}
	SPI_CS_1;
	Delayms(2);
	SPI_SCK_1;
	Delayms(2);

	return status;
}

//指令：读错误寄存器
uint8_t CmdGetFaultReg(uint16_t *pReceivedByte, uint8_t nbDevices)
{
	u8 i, j;
	u16 temp = 0;
	u8  status = 0;

	SPI_SCK_0;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_CS_1;
	Delayms(10)  ;

	SPI_SCK_0;
	Delayms(5);
	//  SPI_SCK_1;
	//       Delayms(5);
	//
	for (i = 0; i < nbDevices; i++)
	{
		for (j = 0; j < 16; j++)
		{
			SPI_SCK_1;
			Delayms(5);

			if (SPI_MISO_READ)
			{
				temp |= 0x01;
			}
			temp <<= 1;
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			SPI_SCK_0;
			Delayms(5);
		}
		*pReceivedByte = temp;
		pReceivedByte++;
	}
	SPI_CS_1;
	return status;
}

//特殊指令：重置错误寄存器
void CmdResFaultReg(void)
{
	SPI_CS_1;
	SPI_SCK_1;
	Delayms(100);

	SPI_SCK_0;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);

	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);

	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);

	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);

	SPI_CS_1;
	Delayms(5);
}

//特殊指令：读控制寄存器
void CmdReadCtrReg(uint8_t *pReceivedByte, uint8_t nbDevices)
{
	uint8_t i, j;
	uint8_t temp = 0;
	SPI_SCK_0;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);  //CLK一个脉冲

	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);  //CS一个脉冲

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);  //CLK四个脉冲

	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);  //CS一个脉冲

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);  //CLK两个脉冲

	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);  //CS一个脉冲

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);  //CLK三个脉冲

	SPI_CS_1;
	Delayms(5);  //cs拉高

	for (i = 0; i < nbDevices; i++)
	{
		for (j = 0; j < 8; j++)
		{
			SPI_SCK_1;
			Delayms(5);

			temp <<= 1;
			if (SPI_MISO_READ)
			{
				temp |= 0x01;
			}
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			SPI_SCK_0;
			Delayms(5);
		}
		*pReceivedByte = temp;
		pReceivedByte++;
	}
}

//特殊指令：读数据寄存器
void CmdReadDataReg(uint8_t *pReceivedByte, uint8_t nbDevices)
{
	uint8_t i, j;
	uint8_t temp = 0;
	SPI_SCK_0;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);  //CLK一个脉冲

	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);  //CS一个脉冲

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);  //CLK四个脉冲


	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);  //CS一个脉冲

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);  //CLK两个脉冲

	SPI_CS_1;
	Delayms(5);
	SPI_CS_0;
	Delayms(5);  //CS一个脉冲

	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);
	SPI_SCK_1;
	Delayms(5);
	SPI_SCK_0;
	Delayms(5);  //CLK三个脉冲

	SPI_CS_1;
	Delayms(5);  //cs拉高

	for (i = 0; i < nbDevices; i++)
	{
		for (j = 0; j < 8; j++)
		{
			SPI_SCK_1;
			Delayms(5);

			temp <<= 1;
			if (SPI_MISO_READ)
			{
				temp |= 0x01;
			}
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			asm("nop");
			SPI_SCK_0;
			Delayms(5);
		}
		*pReceivedByte = temp;
		pReceivedByte++;
	}
}


/*气阀ID与名称
【1】套盘齿盘转臂销子
【2】套盘齿盘锁头
【3】压环
【4】翻袜套筒上 ----
【5】翻袜套筒下 ----
【6】抓臂
【7】反袜管套筒销锁紧    ----
【8】反袜管套筒销释放    ----

【9】转移顶盘下
【10】袜子进入吸风筒保护
【11】转移盘压盘
【12】转移盘勾收紧 ----
【13】转移盘勾放开 ----
【14】缝头机退     ----
【15】缝头机进  ----
【16】缝头机剪刀

【22】转移盘压盘半级
【23】反袜筒固定销
【24】转移顶盘上

*/


/*
//设置电磁阀状态 -- 低8位对应电磁阀0-7以此类推
void SetValveData(uint32_t pToTransmitByte)
{
	//	s_ValveData[0] -----电磁阀1-8
	//	s_ValveData[1] -----电磁阀9-16
	//	s_ValveData[2] -----电磁阀17-24

	s_ValveData[3] = (uint8_t) (pToTransmitByte & 0x000000FF);
	s_ValveData[2] = (uint8_t)( (pToTransmitByte & 0x0000FF00) >> 8 );
	s_ValveData[1] = (uint8_t)( (pToTransmitByte & 0x0000FF00) >> 16 );
	s_ValveData[0] = (uint8_t)( (pToTransmitByte & 0x00FF0000) >> 24 );


	s_EVAction = 1;
	DataWrite(s_ValveData, Receive, SPIDevNum);
            SewSewEV_Send(s_ValveData,4); //2023.2.26
            //2024.4.27  延时2MS 在发一次
            DelayMS(2);
            SewSewEV_Send(s_ValveData,4); //2024.4.27     
            
	memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
	if (s_EVCanAction == 1)
	{
		DataWrite(s_ValveData, Receive, SPIDevNum);
        SewSewEV_Send(s_ValveData,4); //2023.2.26
		memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
		s_EVCanAction = 0;
	}
	s_EVAction = 0;
}

*/
//改变一个状态位时
void ChangeValveByBit(u8 ValveID, ValveInOut Inout)
{
	//	s_ValveData[0] -----电磁阀1-8
	//	s_ValveData[1] -----电磁阀9-16
	//	s_ValveData[2] -----电磁阀17-24
	u32 Bits = 0,  interBits = 0, i;
	u8 cArray[4] = {0}, interArray[4] = {0};

	Bits = 0x00000001 << ( ValveID - 1);

	// 5对互锁 4,5 翻袜管 上，下
	//  1,2 上翻袜桶锁出，锁退
	// 10,11 缝头机  进，退
	//  12,13 转移盘钩 收紧，放开
	// 16,17   下顶盘  下，上
	/* 2022.4.2
	if ((ValveID == 4) || (ValveID == 1) || (ValveID == 10) || (ValveID == 12) || (ValveID == 16))  //如果是互锁的四对之一
	{
		interBits = Bits << 1;
	}
	if ((ValveID == 5) || (ValveID == 2) || (ValveID == 11) || (ValveID == 13) || (ValveID == 17))
	{
		interBits = Bits >> 1;
	}
	*/
	cArray[0] = (uint8_t)  (Bits & 0x000000FF);
	cArray[1] = (uint8_t)( (Bits & 0x0000FF00) >> 8 );
	cArray[2] = (uint8_t)( (Bits & 0x00FF0000) >> 16 );
	cArray[3] = (uint8_t)( (Bits & 0xFF000000) >> 24 );
	interArray[0] = (uint8_t)  (interBits & 0x000000FF);
	interArray[1] = (uint8_t)( (interBits & 0x0000FF00) >> 8 );
	interArray[2] = (uint8_t)( (interBits & 0x00FF0000) >> 16 );
	interArray[3] = (uint8_t)( (interBits & 0xFF000000) >> 24 );
	//读取信息 2021.12.10
	//CmdReadDataReg(s_ValveData, SPIDevNum);

	//如果要求电磁阀进
	if (Inout == ValveIn)
	{
		//重新改变写入值
		for ( i = 0; i < 4; i++)
		{
			s_ValveData[i]  |= cArray[i];
			s_ValveData[i]  &= (~interArray[i]);
		}
	}
	else
	{
		for ( i = 0; i < 4; i++)
		{
			s_ValveData[i]  &= (~cArray[i]);
			s_ValveData[i]  |= interArray[i];
		}

	}
	s_EVAction = 1;
	DataWrite(s_ValveData, Receive, SPIDevNum);
            SewSewEV_Send(s_ValveData,4); //2023.2.26
            //2024.4.27  延时2MS 在发一次
            DelayMS(2);
            SewSewEV_Send(s_ValveData,4); //2024.4.27              
	memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
	if (s_EVCanAction == 1)
	{
		DataWrite(s_ValveData, Receive, SPIDevNum);
                SewSewEV_Send(s_ValveData,4); //2023.2.26
		memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
		s_EVCanAction = 0;
	}
	s_EVAction = 0;
}

//传入数组  动一位就送1次，晕
void ChangeValveByData(uint8_t *pToTransmitByte, uint8_t nbDevices)
{
	u8 i, j;
	u8 cBit, cID;
	ValveInOut cIO;
	u8 cTempArray[4];
	u8 cDateChange = 0;

	//	if ((pToTransmitByte[0] == 0) && (pToTransmitByte[1] == 0) && (pToTransmitByte[2] == 0))
	//	{
	//		cIO = ValveOut;
	//	}
	//	else
	//	{
	//		cIO = ValveIn;
	//	}
	for (i = 0; i < 4; i++)
	{
		cTempArray[i] = pToTransmitByte[i] ^ s_ValveDataPre[i] ;    //按位异或
	}
	for (i = 0 ; i < 4 ; i++)
	{
		for (j = 0; j < 8 ; j++)
		{
			cBit = ((cTempArray[i] >> j) & 0x01) ;
			cID = i * 8 + (j + 1);

			//Bit=1时，说明此位有变动，再去检查该位是如何变化(0 -> 1  或者 1 -> 0)
			if (cBit == 1 )
			{
				if ((pToTransmitByte[i] >> j) & 0x01 == 0x01 )
				{
					cIO = ValveIn;
				}
				else
				{
					cIO = ValveOut;
				}
				cDateChange = 1;
				//2022.8.25				ChangeValveByBit(cID, cIO);

			}
		}
	}
	//2022.8.25
	if (cDateChange == 1)
	{
		s_EVAction = 1;
		memcpy(s_ValveData, pToTransmitByte, 4);

		DataWrite(s_ValveData, Receive, SPIDevNum);
        
        SewSewEV_Send(s_ValveData,4); //2023.2.26
            //2024.4.27  延时2MS 在发一次
            DelayMS(2);
            SewSewEV_Send(s_ValveData,4); //2024.4.27          
		memcpy(s_ValveDataPre, pToTransmitByte, 4); //2022.8.25

		if (s_EVCanAction == 1)
		{
			DataWrite(s_ValveData, Receive, SPIDevNum);
            SewSewEV_Send(s_ValveData,4); //2023.2.26

            
			memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
            
			s_EVCanAction = 0;
		}

		s_EVAction = 0;
	}
}
/*
void ChangeValByData(VALVEUNION NewState)
{
	u8 cTempID; //ID对应电磁阀，1-24
	u32 longTemp;
	//VALVEUNION TempArray;
	u8 i, cBitx, cBity;

	//CmdReadDataReg(&ValveUnion.cVal[0], 3); 2021.12.11 //读取数据寄存器，存入联合体
	ValveUnion.cVal[0] = s_ValveData[0];
	ValveUnion.cVal[1] = s_ValveData[1];
	ValveUnion.cVal[2] = s_ValveData[2];
	ValveUnion.cVal[3] = s_ValveData[3];
	longTemp = NewState.longVal ^ ValveUnion.longVal ;   //异或--检查目标状态与现在状态有哪些差异，气阀ID差异和状态差异

	for (i = 0; i < 24; i++)
	{
		cBitx = ((longTemp >> i ) & 0x01 );   //用于检查某位有无变化
		cBity = ((NewState.longVal >> i) & 0x01);  //用于检查变化后的状态
		cTempID = i + 1 ;


	}
	s_EVAction = 1;
	DataWrite(ValveUnion.cVal, Receive, 4);
            SewSewEV_Send(s_ValveData,4); //2023.2.26
            //2024.4.27  延时2MS 在发一次
            DelayMS(2);
            SewSewEV_Send(s_ValveData,4); //2024.4.27  
            
	s_ValveData[0] = ValveUnion.cVal[0];
	s_ValveData[1] = ValveUnion.cVal[1];
	s_ValveData[2] = ValveUnion.cVal[2];
	s_ValveData[3] = ValveUnion.cVal[3];

	memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
	if (s_EVCanAction == 1)
	{
		DataWrite(s_ValveData, Receive, SPIDevNum);
                SewSewEV_Send(s_ValveData,4); //2023.2.26
		memcpy(s_ValveDataPre, s_ValveData, 4); //2022.8.25
		s_EVCanAction = 0;
	}
	s_EVAction = 0;
}
*/
//检查某些气阀是否互锁
u8 InterlockCheck(uint8_t *pToTransmitByte)
{
	u8 SleeveUp = 0, SleeveDwon = 0; //套筒升降
	u8 DowelLock = 0, DowelFree = 0; //反袜管套筒销锁紧、释放
	u8 HookLock = 0, HookOpen = 0 ; //转移盘勾锁紧、放开
	u8 MotorIN = 0 , MotorOUT = 0 ; //缝头机进、退
	u8 temp = 0;

	SleeveUp = (pToTransmitByte[0] & 0x08 ) >> 3 ;
	SleeveDwon = (pToTransmitByte[0] & 0x10) >> 4 ;

	DowelLock = (pToTransmitByte[0] & 0x40 ) >> 6 ;
	DowelFree = (pToTransmitByte[0] & 0x80 ) >> 7 ;

	HookLock = (pToTransmitByte[1] & 0x08 ) >> 3 ;
	HookOpen = (pToTransmitByte[1] & 0x10) >> 4 ;

	MotorOUT = (pToTransmitByte[1] & 0x20 ) >> 5 ;
	MotorIN = (pToTransmitByte[1] & 0x40) >> 6 ;

	//如果相等报错
	if (SleeveUp == SleeveDwon)
	{
		temp |= 0x01;
	}

	if (DowelLock == DowelFree)
	{
		temp |= 0x02;
	}

	if (HookLock == HookOpen)
	{
		temp |= 0x04;
	}

	if (MotorOUT == MotorIN)
	{
		temp |= 0x08;
	}

	return temp;
}


//字符反转函数
u8 Convert_Byte_uint8(u8 Data)
{
	char i;
	unsigned char Data1;
	Data1 = Data;
	Data = 0x00;

	for (i = 0 ; i < 4 ; i++)
	{
		Data = Data | (Data1 & (0X80 >> i)) >> (7 - i * 2);
		Data = Data | (Data1 & (0X01 << i)) << (7 - i * 2);
	}
	return Data;
}

u16 Convert_Byte_uint16(u16 Data)
{
	char i;
	u16 Data1;
	Data1 = Data;
	Data = 0x00;

	for (i = 0 ; i < 8 ; i++)
	{
		Data = Data | (Data1 & (0X8000 >> i)) >> (15 - i * 2);
		Data = Data | (Data1 & (0X0001 << i)) << (15 - i * 2);
	}

	return Data;
}
