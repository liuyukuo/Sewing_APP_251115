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
*日   期：2020-10-17
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/
#include "stm32f10x_spi.h"
#include "motor.h"
#include "motorcontrol.h"
#include "stm32f10x.h"
#include "stm32f10x_spi.h"
#include "SPI1.h"
#include "SPI3.h"
#include "stm32f10x_gpio.h"

// 两路SPI所用的数据
static SPI_InitTypeDef  SPI1_InitStructure;
static SPI_InitTypeDef  spi2_InitStructure;

uint8_t *RxBuffer1 ;
uint8_t *TxBuffer1 ;
uint16_t RxCounter1 ;
uint16_t TxCounter1 ;

uint8_t *RxBuffer2 ;
uint8_t *TxBuffer2 ;
uint16_t RxCounter2 ;
uint16_t TxCounter2 ;

/*********************************函数定义*************************************
*函数名称：void Controler_Spi1_Init(void)
*输入参数：空
*输出参数：空
*功能：SPI初始化
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
void Controler_Spi1_Init(void)
{
	Controler_Spi1_GPIO_Init();

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1 | RCC_APB2Periph_GPIOA, ENABLE);

	SPI1_InitStructure.SPI_BaudRatePrescaler         = SPI_BaudRatePrescaler_32;
	SPI1_InitStructure.SPI_CPHA                      = SPI_CPHA_2Edge;
	SPI1_InitStructure.SPI_CPOL                      = SPI_CPOL_High;
	SPI1_InitStructure.SPI_CRCPolynomial             = 7;
	SPI1_InitStructure.SPI_DataSize                  = SPI_DataSize_8b;
	SPI1_InitStructure.SPI_Direction                 = SPI_Direction_2Lines_FullDuplex;
	SPI1_InitStructure.SPI_FirstBit                  = SPI_FirstBit_MSB;
	SPI1_InitStructure.SPI_Mode                      = SPI_Mode_Master;
	SPI1_InitStructure.SPI_NSS                       = SPI_NSS_Soft;
	SPI_Init(SPI1, &SPI1_InitStructure);
        
	SPI_Cmd(SPI1, ENABLE); //使能SPI1
}

/*********************************函数定义*************************************
*函数名称：void Controler_Spi2_Init(void)
*输入参数：空
*输出参数：空
*功能：SPI初始化
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
void Controler_Spi2_Init(void)
{
	Controler_Spi2_GPIO_Init();

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	spi2_InitStructure.SPI_BaudRatePrescaler         = SPI_BaudRatePrescaler_32;
	spi2_InitStructure.SPI_CPHA                      = SPI_CPHA_2Edge;
	spi2_InitStructure.SPI_CPOL                      = SPI_CPOL_High;
	spi2_InitStructure.SPI_CRCPolynomial             = 7;
	spi2_InitStructure.SPI_DataSize                  = SPI_DataSize_8b;
	spi2_InitStructure.SPI_Direction                 = SPI_Direction_2Lines_FullDuplex;
	spi2_InitStructure.SPI_FirstBit                  = SPI_FirstBit_MSB;
	spi2_InitStructure.SPI_Mode                      = SPI_Mode_Master;
	spi2_InitStructure.SPI_NSS                       = SPI_NSS_Soft;
	SPI_Init(SPI2, &spi2_InitStructure);

	SPI_Cmd(SPI2, ENABLE); //使能SPI2
}
/*********************************函数定义*************************************
*函数名称：void Controler_Spi1_GPIO_Init(void)
*输入参数：空
*输出参数：空
*功能：SPI相关IO配置
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
void Controler_Spi1_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	GPIO_InitStruct.GPIO_Mode    =  GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin     =  SPI1_SCK_PIN;
	GPIO_InitStruct.GPIO_Speed   =  GPIO_Speed_10MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Mode	 =	GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin	 =	SPI1_CS_PIN;
	GPIO_InitStruct.GPIO_Speed	 =	GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Mode	 =	GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin	 =      SPI1_MOSI_PIN;
	GPIO_InitStruct.GPIO_Speed	 =	GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Mode	 =	GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin	 =      SPI1_MISO_PIN;
	GPIO_InitStruct.GPIO_Speed	 =	GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Mode	 =	GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin	 =      Powerstep01_1_Reset_PIN;
	GPIO_InitStruct.GPIO_Speed	 =	GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStruct);
}
/*********************************函数定义*************************************
*函数名称：void Controler_Spi2_GPIO_Init(void)
*输入参数：空
*输出参数：空
*功能：SPI相关IO配置
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
void Controler_Spi2_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF, ENABLE);

	GPIO_InitStruct.GPIO_Mode    =  GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin     =  SPI2_SCK_PIN;
	GPIO_InitStruct.GPIO_Speed   =  GPIO_Speed_10MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Mode	 =	GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin	 =	SPI2_CS_PIN;
	GPIO_InitStruct.GPIO_Speed	 =	GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);


	GPIO_InitStruct.GPIO_Mode	 =	GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin	 =      SPI2_MOSI_PIN;
	GPIO_InitStruct.GPIO_Speed	 =	GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Mode	 =	GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin	 =      SPI2_MISO_PIN;
	GPIO_InitStruct.GPIO_Speed	 =	GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Mode	 =	GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin	 =      Powerstep01_2_Reset_PIN;
	GPIO_InitStruct.GPIO_Speed	 =	GPIO_Speed_50MHz;
	GPIO_Init(GPIOD, &GPIO_InitStruct);
}

/*********************************函数定义*************************************
*函数名称：u8 SPI2_ReadWriteByte(u8 TxData)
*输入参数：u8 TxData
*输出参数：u8
*功能：SPI读写字节
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
/*
u8 SPI2_ReadWriteByte(u8 TxData)
{
	u8 retry=0;
	while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET) //??2????g??SPI????????????d?:d????o¤?????????
		{
		retry++;
		if(retry>200)return 0;
		}
	SPI_I2S_SendData(SPI2, TxData); //?g1y?a??SPIxd????????y?Y
	retry=0;
	while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET) //??2????g??SPI????????????d?:?????o¤?d?????????
		{
		retry++;
		if(retry>200)return 0;
		}
	return SPI_I2S_ReceiveData(SPI2); //d????g1ySPIx???????????y?Y
}
*/                                                                    //?????ì?∥??
/*********************************函数定义*************************************
*函数名称：uint8_t BSP_MotorControlBoard1_SpiWriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices)
*输入参数：uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices
*输出参数：uint8_t
*功能：SPI写字节
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
uint8_t BSP_MotorControlBoard1_SpiWriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices)
{
	Spi1_StatusTypeDef  status1;
	uint32_t i;
	GPIO_ResetBits(GPIOA, SPI1_CS_PIN );//片选引脚拉低
	for (i = 0; i < nbDevices; i++)
	{
		status1 = SPI_TransmitReceive1(SPI1, pByteToTransmit, pReceivedByte, 1);
		if (status1 != SPI1_OK)
		{
			break;
		}
		pByteToTransmit++;
		pReceivedByte++;
	}
	GPIO_SetBits(GPIOA, SPI1_CS_PIN);//片选引脚拉高

	return (uint8_t) status1;
}
/*********************************函数定义*************************************
*函数名称：Spi_StatusTypeDef  SPI_TransmitReceive1(SPI_TypeDef *SPIx, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size)
*输入参数：SPI_TypeDef *SPIx, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size
*输出参数：Spi_StatusTypeDef
*功能：SPI具体的读写寄存器操作
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
Spi1_StatusTypeDef  SPI_TransmitReceive1(SPI_TypeDef *SPIx, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size)
{
	u32 tmpstate1 = 0;
	u32 tmpstate2 = 0;

	tmpstate1 = SPI_I2S_GetFlagStatus(SPIx, SPI_I2S_FLAG_TXE);
	tmpstate2 = SPI_I2S_GetFlagStatus(SPIx, SPI_I2S_FLAG_RXNE);
	if ( (tmpstate2 == Receive_Buffer_Empty1  ) || (tmpstate1 == Transmit_Buffer_Empty1))
	{
		/*检查参数*/
		assert_param(IS_SPI_DIRECTION_MODE(SPI1_InitStructure.SPI_Direction));

		TxCounter1 = Size;
		RxBuffer1  = pRxData;
		RxCounter1 = Size;
		TxBuffer1  = pTxData;

		/* 失能CRC校验 */
		if ((SPIx->CR1  &  CR1_CRCEN_Set1) == CR1_CRCEN_Set1 )
		{
			SPIx->CR1  &= CR1_CRCEN_Reset1;
		}
		/* 检查SPI是否使能 */
		if ((SPIx->CR1 & SPI_CR1_SPE) != SPI_CR1_SPE)
		{
			/*使能SPI*/
			SPI_Cmd(SPIx, ENABLE);
		}

		/* 8字节的数据格式 */
		if (SPI1_InitStructure.SPI_DataSize == SPI_DataSize_8b)
		{
			if ((SPI1_InitStructure.SPI_Mode == SPI_Mode_Master) && (TxCounter1 == 0x01))
			{
				SPI_I2S_SendData(SPI1, (uint16_t)*TxBuffer1);	 /*发送8bits*/
				TxBuffer1++;
				TxCounter1--;
			}
			if (TxCounter1 == 0)		/*发送完成*/
			{
				/* Wait until RXNE flag is set *///等待接收完成
				while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET)
				{
                                                                     // MotorControl_CmdHardStop(5);

				}
				*RxBuffer1 = SPI_I2S_ReceiveData(SPI1);     /*将接受的值地址放入RxBuffer1*/

				RxBuffer1++ ;
				RxCounter1-- ;
			}
		}
		return SPI1_OK;
	}
	else
	{
		return SPI1_BUSY;
	}
}



void spi1_Init(void)
{
	Controler_Spi1_GPIO_Init();
	Controler_Spi1_Init();
}

/*********************************函数定义*************************************
*函数名称：uint8_t BSP_MotorControlBoard2_SpiWriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices)
*输入参数：uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices
*输出参数：uint8_t
*功能：SPI写字节
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
uint8_t BSP_MotorControlBoard2_SpiWriteBytes(uint8_t *pByteToTransmit, uint8_t *pReceivedByte, uint8_t nbDevices)
{
	Spi2_StatusTypeDef  status2;
	uint32_t i;
	GPIO_ResetBits(GPIOB, SPI2_CS_PIN );
	for (i = 0; i < nbDevices; i++)
	{
		status2 = SPI_TransmitReceive2(SPI2, pByteToTransmit, pReceivedByte, 1);
		if (status2 != SPI2_OK)
		{
			break;
		}
		pByteToTransmit++;
		pReceivedByte++;
	}
	GPIO_SetBits(GPIOB, SPI2_CS_PIN);

	return (uint8_t) status2;
}
/*********************************函数定义*************************************
*函数名称：Spi_StatusTypeDef  SPI_TransmitReceive1(SPI_TypeDef *SPIx, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size)
*输入参数：SPI_TypeDef *SPIx, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size
*输出参数：Spi_StatusTypeDef
*功能：SPI具体的读写寄存器操作
*作者：By Liu
*日期：2020-10-17
******************************************************************************/
Spi2_StatusTypeDef  SPI_TransmitReceive2(SPI_TypeDef *SPIx, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size)
{
	u32 tmpstate1 = 0;
	u32 tmpstate2 = 0;

	tmpstate1 = SPI_I2S_GetFlagStatus(SPIx, SPI_I2S_FLAG_TXE);
	tmpstate2 = SPI_I2S_GetFlagStatus(SPIx, SPI_I2S_FLAG_RXNE);
	if ( (tmpstate2 == Receive_Buffer_Empty2  ) || (tmpstate1 == Transmit_Buffer_Empty2))
	{
		/*检查参数*/
		assert_param(IS_SPI_DIRECTION_MODE(spi2_InitStructure.SPI_Direction));

		TxCounter2 = Size;
		RxBuffer2  = pRxData;
		RxCounter2 = Size;
		TxBuffer2  = pTxData;

		/* 失能CRC校验 */
		if ((SPIx->CR1  &  CR1_CRCEN_Set2) == CR1_CRCEN_Set2 )
		{
			SPIx->CR1  &= CR1_CRCEN_Reset2;
		}
		/* 检查SPI是否使能 */
		if ((SPIx->CR1 & SPI_CR1_SPE) != SPI_CR1_SPE)
		{
			/*使能SPI*/
			SPI_Cmd(SPIx, ENABLE);
		}

		/* 8字节的数据格式 */
		if (spi2_InitStructure.SPI_DataSize == SPI_DataSize_8b)
		{
			if ((spi2_InitStructure.SPI_Mode == SPI_Mode_Master) && (TxCounter2 == 0x01))
			{
				SPI_I2S_SendData(SPI2, (uint16_t)*TxBuffer2);	 /*发送8bits*/
				TxBuffer2++;
				TxCounter2--;
			}
			if (TxCounter2 == 0)		/*发送完成*/
			{
				/* Wait until RXNE flag is set *///等待接收完成
				while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET)
				{
				}
				*RxBuffer2 = SPI_I2S_ReceiveData(SPI2);     /*将接受的值地址放入RxBuffer2*/

				RxBuffer2++ ;
				RxCounter2-- ;
			}
		}
		return SPI2_OK;
	}
	else
	{
		return SPI2_BUSY;
	}
}

void spi2_Init(void)
{
	Controler_Spi2_GPIO_Init();
	Controler_Spi2_Init();
}


/*气阀的初始状态：
【1】反袜管套筒销释放                      OUT    0
【2】反袜管套筒销锁紧                      IN     1
【3】抓臂                            OUT    0
【4】翻袜套筒下                         IN     1
【5】翻袜套筒上                         OUT    0
【6】压环                           OUT    0
【7】套盘齿盘锁头                       OUT    0 
【8】套盘齿盘转臂销子                     IN     1

【9】缝头机剪刀                         OUT    0
【10】缝头机进                          OUT    0
【11】缝头机退                          IN     1
【12】转移盘勾放开                        OUT    0
【13】转移盘勾收紧                       IN     1
【14】转移盘压盘                        IN     0
【15】袜子进入吸风筒保护                    OUT    0
【16】转移顶盘下                         IN     1

【17】转移顶盘上                         OUT   0
【18】反袜筒固定销                        OUT   0
【19】转移盘压盘半级                       OUT   0


*/

void Sock_toe_technology(void)
{
	// 1.导纱盘升起->机头升降马达（袜机）
	// 2.转移盘下降->转移盘升降马达   GOTO_DIR或者MOVE
	// 3.转移盘勾放出->
	// 4.转移盘移到中间->转移盘左右马达 GoTo_DIR或者MOVE
	// 5.转移盘升上->转移盘升降马达  GoTo_DIR或者MOVE
	// 6.c->转移盘左右马达
	// 7.转移盘移到机器针筒上方->转移盘左右马达
	// 8.停止吸风
	// 9.转动机器抄针->袜机
	// 10.转移盘下一级->转移盘升降马达
	// 11.转移盘向下两级->转移盘升降马达
	// 12.转移压盘向上->【14】转移压盘由进到出
	// 13.转移盘向下三级：最低位->转移盘升降马达*【12】转移盘勾放开由出到进
	// 14.转移盘高度校正->转移盘升降马达
	// 15.转移盘勾收紧
	// 16.转移盘向上升一级->转移盘升降马达
	// 17.转移盘高度校正->转移盘升降马达
	// 18.针筒铜管向下
	// 19.生克眉毛收紧
	// 20.转移亚盘向下压->【13】转移盘眉毛收紧由进到出*【19】转移盘压盘半级由出到进
	// 21.转移盘升上两级->转移盘升降马达*【14】转移盘压盘由出到进
	// 22.生克眉毛复位
	// 23.针筒钢管向上
	// 24.针筒锁头释放
	// 25.起动机器压针
	// 26.end of yarn sliding control
	// 27.反袜筒定位销打开->【18】翻袜管固定销由退到出
	// 28.剪刀架向下
	// 29.转移盘移出至中间->转移盘左右马达
	// 30.转移压盘向上->转移盘升降马达*【14】转移盘压盘由进到出*【19】转移盘压盘半级由进到出
	//---------长袜整理
	// 31.转移压盘移动到0位+长袜整理->转移盘左右马达
	// 32.吸风马达1位->缝头吸风马达
	// 33.吸风管摆向中间+拨动杆回位->翻袜管倾斜马达
	//---------拨动杆回位
	// 34.反袜管向上？
	// 35.反袜管向下+->翻袜管倾斜马达
	//---------吸风筒向上
	// 36.吸风马达2位->缝头吸风马达
	// 37.吸风管倾斜收回归零位->缝盘转臂马达
	// 38.剪刀架向上
	// 39.袜子进入吸风管筒保护打开->【15】袜子进入吸风筒保护由出到进
	// 40.吸风马达3位->缝头吸风马达
	// 41.反袜筒定位销进去->【18】翻袜管固定销由进到出
	// 42.转移盘勾放开->【12】转移盘勾放开由进到出*【13】转移盘眉毛收紧由出到进
	// 43.转移盘升上->转移盘升降马达
	// 44.转移盘勾收紧->【12】转移盘勾放开由出到进*【13】转移盘眉毛收紧由进到出
	// 45.转移盘校正？
	// 46.吸风马达4位->缝头吸风马达
	// 47.反袜管升上（同时导沙盘向下）->翻袜管倾斜马达*【15】袜子进入吸风筒保护由进到出
	// 48.保护杆收回->抓臂马达   ？
	// 49.转移顶盘向上+抓臂马达复位- >抓臂马达*【16】转移顶盘下由进到出*【17】转移顶盘上由出到进
	// 53.抓臂抓紧反袜筒->【3】抓臂由出到进
	// 54.抓臂（马达）向下？
	// 55.抓臂放开->【3】抓臂由进到出
	// 51.抓臂（马达）向上零位？
	// 52.抓臂放开？
	// 53.抓臂抓紧反袜筒->【3】抓臂由出到进
	// 54.抓臂（马达）向下？
	// 55.抓臂放开->【3】抓臂由进到出
	// 56.抓臂（马达）向上一级->抓臂马达
	// 57.抓臂放开->抓臂马达
	// 58.抓臂抓紧反袜管->【3】抓臂由出到进
	// 59.反袜管套筒锁出
	// 60.反袜筒套筒向下->【4】翻袜套筒上由进到出*【5】翻袜套筒下由出到进
	// 61.反袜管高度调整
	// 62.反袜管套筒锁进->【1】反袜管套筒销释放由出到进*【2】反袜管套筒销锁紧由进到出
	// 63.反袜筒马达向下半位->翻袜管倾斜马达
	// 65.转移盘勾收紧->【12】转移盘勾放开由进到出*【13】转移盘勾眉毛收紧由出到进
	// 64.转移顶盘向下->【16】转移顶盘下由出到进*【17】转移顶盘上由进到出
	// 66.转移盘向下半位->转移盘升降马达
	// 67.转移盘勾放开
	// 68.转移盘移出至中间->转移盘左右马达
	// 69.转移盘下降到零位->转移盘升降马达
	// 70.缝盘转臂进->【8】套盘齿盘转臂销子由进到出
	// 71.缝盘锁头松开->【7】套盘齿盘锁头由出到进
	// 73.缝盘转臂反转->缝头吸风马达
	// 74.缝头机进->【10】缝头机进由出到进*【11】缝头机退由进到出*缝盘转臂马达
	// 75.停止吸风->缝头吸风马达
	// 76.缝盘转臂出->【8】套盘齿盘转臂销子由出到进
	// 77.套盘压环压下->【6】压环由出到进
	// 78.套盘压环向上->【6】压环由进到出
	// 79.套盘压环压下->【6】压环由出到进
	// 80.缝头->缝头电机


	// 81.剪刀（缝头）工作向前->【9】缝头机剪刀由出到进
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x93);
	SPI_Sim_Write(0xF5);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 82.剪刀后退->【9】缝头机剪刀由j到c
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x92);
	SPI_Sim_Write(0xF5);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 83.缝盘回转->缝盘马达
	// 84.缝盘马达归零->缝盘马达
	// 85.开始吸风->缝头吸风马达
	// 86.套盘压环向上->【6】压环由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x92);
	SPI_Sim_Write(0xD5);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 87.缝盘转臂进->【8】套盘齿盘转臂销子由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x92);
	SPI_Sim_Write(0x55);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 88.缝头机后退->【10】缝头机进由进到出*【11】缝头机退出到进
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x55);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 89.停止吸风->
	// 90.吸风马达6位置->缝头吸风马达
	// 91.缝盘转臂转回一级->缝盘转臂马达
	// 92.缝盘转臂归零->>缝盘转臂马达
	// 93.缝盘锁头锁进->【7】套盘齿盘锁头由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x15);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 94.吸风马达7位->缝头吸风马达
	// 95.套盘压环向下->【6】压环由出到进
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x35);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 96.套盘压环向上->【6】压环由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x15);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 97.套盘锁头放开->【7】套盘齿盘锁头由出到进
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x55);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 98.缝盘转臂转回一级->缝盘转臂马达
	// 99.反袜筒套筒向上->【6】压环由出到进*【7】套盘齿盘锁头由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x35);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 100.抓臂马达向下到最低->抓臂马达
	// 101.反袜筒套筒向下->【6】压环由进到出*【7】套盘齿盘锁头由出到进*缝盘转臂马达
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x55);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 102.缝盘转臂归零->缝盘转臂马达
	// 103.缝盘锁头锁进->【7】套盘齿盘锁头由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x15);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 104.套盘压环向下->【6】压环由出到进
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x35);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 105.套盘压环向上->【6】压环由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x15);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 106.套盘转臂进->缝盘转臂马达
	// 107.套盘转臂退->缝盘转臂马达*【8】套盘齿盘转臂销子由出到进
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x95);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 108.停止吸风->缝头吸风马达
	// 109.反袜管马达向上一级->吸风升降马达
	// 110.反袜管套筒锁头放开->【1】反袜管套筒销释放由进到出*【2】反袜管套筒销锁紧由出到进
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x96);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 111.反袜筒套筒向上->【4】反袜套筒上由出到进*【5】反袜套筒下由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x8E);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 112.抓臂放开->【3】抓臂由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x8A);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 113.反袜管马达向下+西风筒下降->抓臂马达
	// 114.抓臂马达向上归零->抓臂马达
	// 115.抓臂放开
	// 116.翻袜管锁销出
	// 117.保护杆收回，压盘下->【14】转移盘压盘由出到进
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0xB4);
	SPI_Sim_Write(0x8A);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	// 118.转移盘归零->转移盘左右马达
	// 119.转移压盘下降->【14】转移盘压盘由进到出
	GPIO_ResetBits(GPIOC, GPIO_Pin_0);
	SPI_Sim_Write(0x00);
	SPI_Sim_Write(0x94);
	SPI_Sim_Write(0x8A);
	GPIO_SetBits(GPIOC, GPIO_Pin_0);
	//
	//
	//
	//
	//
	//
	//
}
