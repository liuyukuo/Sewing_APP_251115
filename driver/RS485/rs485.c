/*****************************************************************************
* Copyright 2020 浙江
* All right reserved
*
*文件名称：rs485.c
*
*文件标识：
*摘    要：spi初始化
*
*
*当前版本：1.0
*作   者：Liu
*日   期：2020-11-17
*编译环境：E:\Program Files (x86)\Source Insigtht\Source Insigtht4
*
*历史信息：
******************************************************************************/
#include "rs485.h"
#include "delay.h"
#include "crc.h"
#include "usart.h"

extern u8 RS485Busy = 0;
/* 用于保存读命令获取的数据 */
u16 ReadDateVal = 0;
/*用于标识串口接收数据包是否完成*/
static u8 From_Flag = 0;
/* 串口中断接收数据的长度变量 */
static u8 USART_RX_CNT = 0;
/* 串口中断接收数据的保存缓冲区*/
static u8 USART2_RX_BUF[64];
/*********************************函数定义*************************************
*函数名称:void USART2_IRQHandler(void)
*输入参数:空
*输出参数:空
*功能:Usart2中断处理
*作者:By Liu
*日期:2020-11-17
******************************************************************************/
void USART2_IRQHandler(void)
{
	unsigned char ucTemp;
	if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) 	//接受数据
	{
		ucTemp = USART_ReceiveData(USART2); 					//保存接收到的数据
		if (USART_RX_CNT < 64)
		{
			USART2_RX_BUF[USART_RX_CNT] = ucTemp;			//记录接收到的值
			USART_RX_CNT ++;								//接收数据增加1
		}
	}
}
/*********************************函数定义*************************************
*函数名称：void RS485_Init(u32 bound)
**输入参数:u32 bound
*输出参数:空
*功能：485初始化
*作者:By Liu
*日期:2020-11-17
******************************************************************************/
//初始化IO，串口2
//pclk1:PCLK1 时钟频率(Mhz)
//bound:波特率
void RS485_Init(u32 bound)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOD, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOD, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	RCC_APB1PeriphResetCmd(RCC_APB1Periph_USART2, ENABLE);
	RCC_APB1PeriphResetCmd(RCC_APB1Periph_USART2, DISABLE);

	USART_InitStructure.USART_BaudRate = bound;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

	USART_Init(USART2, &USART_InitStructure); ;

	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

	USART_Cmd(USART2, ENABLE);

	RS485_TX_EN = 0;

}

/*********************************函数定义*************************************
*函数名称：void Send_Data(u8 *buf,u8 len)
*输入参数：u8 *buf,u8 len
*输出参数：空
*功能：485发送字节
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
//RS485发送len个字节.
//buf:发送区首地址
//len:发送的字节数(为了和本代码的接收匹配,这里建议不要超过64个字节)
void Send_Data(u8 *buf, u8 len)
{
	u8 t;
	RS485_TX_EN = 1;			//设置为发送模式
	delay_ms(1);
	for (t = 0; t < len; t++)		//循环发送
	{
		while (USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET);
		USART_SendData(USART2, buf[t]);
	}
	delay_ms(1);
	USART_RX_CNT = 0;
	RS485_TX_EN = 0;				////设置为接收模式
}
/*********************************函数定义*************************************
*函数名称：u8 UartRead(u8 *buf, u8 len)
*输入参数：u8 *buf, u8 len
*输出参数：空
*功能：485接收字节
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
/*读取串口中断的数据，为串口驱动函数服务*/
u8 UartRead(u8 *buf, u8 len)  //把串口中断中接收到的数据存到buf所指向的地址，并且返回串口数据（字节单位）的实际长度
{
	u8 i;
	if (len > USART_RX_CNT)  		//指定读取长度大于实际接收到的数据长度时 意思是防止这个接收数组的长度容不下要接收的数据
	{
		len = USART_RX_CNT; 		//将 读取长度=串口实际接收到的数据长度    为将串口数据中数据读到新的地址中做准备
	}

	for (i = 0; i < len; i ++)  		//拷贝串口接收到的数据到buf指向的地址
	{
		*buf = USART2_RX_BUF[i];  	//将数据复制到buf中
		buf  ++;
	}
	USART_RX_CNT = 0;
	return len;
}
/*********************************函数定义*************************************
*函数名称：void UartDriver(void)
*输入参数：空
*输出参数：空
*功能：串口驱动
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
/*串口驱动函数，检测数据帧的接收，如果一帧数据接收完成（表明帧与帧之间的时间间隔是正确的），读取接收到的数据，判断校验位 */
void UartDriver(void)                                  //读取下位机返回的数据  放在主函数中
{

	//	unsigned char i;

	unsigned int crc;
	unsigned char crch, crcl;
	static unsigned char len;
	static unsigned char buf[64];
	if (From_Flag)
	{
		From_Flag = 0;
		len       = UartRead(buf, sizeof(buf));

		crc       = GetCRC16(buf, len - 2);
		crch = crc  >> 8;
		crcl = crc  &  0xFF;

		//		printf("485接收数据\r\n");
		//		for(i = 0;i < len;i ++)
		//		printf("485接收的值 = buf[%d] = %x \r\n",i,buf[i]);
		/*串口打印测试--打印串口收到的数据*/
		if ((buf[len - 2] == crch) && (buf[len - 1] == crcl))
		{
			if (buf[1] == 0x03)
			{
				if ((buf[2] == 0x00) && (buf[3] <= 0x05))
				{

					ReadDateVal = buf[3] * 256 + buf[4];
				}
			}
			RS485Busy = 0;
		}
		else
			//		 printf("接收错误\r\n");
			RS485Busy = 0;
	}
}
/*********************************函数定义*************************************
*函数名称：void UartDriver(void)
*输入参数：空
*输出参数：空
*功能：串口接收监视
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
/*串口接收监视函数，在定时器中断中调用；*/
/*每1ms执行一次此函数，如果串口有数据接收到进入第一个if，否则USART_RX_CNT=0，表示UartRead(u8 *buf, u8 len)已经读取完串口接收到的数据 */
/*再判断第二个if，如果有数据继续发过来则吧监控时间清零，否则表示 USART_RX_CNT>0且无数据发过来,则每相当于每进入定时器一次监控时间加一*/
/*当监控时间>=3.5个字符（9600bps时候约等于3.5ms）时将From_flag标志位置1，表示一帧数据接收完成*/
void UartRxMonitor(u8 ms)
{
	static u8 USART_RX_BKP = 0;
	static u8 idletmr      = 0;
	if (USART_RX_CNT > 0)
	{
		if (USART_RX_BKP != USART_RX_CNT)
		{
			USART_RX_BKP = USART_RX_CNT;
			idletmr      = 0;
		}
		else
		{
			if (idletmr < 3)
			{
				idletmr += ms;
				if (idletmr >= 3)
				{
					From_Flag = 1;
				}
			}
		}
	}
	else
	{
		USART_RX_BKP = 0;
		RS485Busy = 0;
	}
}
/*********************************函数定义*************************************
*函数名称：void RS485_RW_Reg(u8 ucAddr,u8 ucCmd,u16 ucReg,u16 uiDate)
*输入参数：u8 ucAddr,u8 ucCmd,u16 ucReg,u16 uiDate
*输出参数：空
*功能：modbus读写寄存器操作
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
void RS485_RW_Reg(u8 ucAddr, u8 ucCmd, u16 ucReg, u16 uiDate)
{
	unsigned int crc;
	unsigned char crcl;      //low
	unsigned char crch;	     //high
	unsigned char ucBuf[8];

	ucBuf[0] = ucAddr;
	ucBuf[1] = ucCmd;
	ucBuf[2] = ucReg >> 8;
	ucBuf[3] = ucReg;
	ucBuf[4] = uiDate >> 8;
	ucBuf[5] = uiDate;
	crc      = GetCRC16(ucBuf, 6);
	crch     = crc >> 8;
	crcl     = crc &  0xFF;
	ucBuf[6] = crch;
	ucBuf[7] = crcl;

	Send_Data(ucBuf, 8);
	RS485Busy = 1;
}
/*********************************函数定义*************************************
*函数名称：void RS485_RW_Coil(u8 ucAddr,u8 ucCmd,u16 ucCoil,u16 uiDate)
*输入参数：u8 ucAddr,u8 ucCmd,u16 ucReg,u16 uiDate
*输出参数：空
*功能：modbus读写线圈函数
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
void RS485_RW_Coil(u8 ucAddr, u8 ucCmd, u16 ucCoil, u16 uiDate)
{
	unsigned int crc;
	unsigned char crcl;      //low
	unsigned char crch;	     //high
	unsigned char ucBuf[8];

	ucBuf[0] = ucAddr;
	ucBuf[1] = ucCmd;
	ucBuf[2] = ucCoil >> 8;
	ucBuf[3] = ucCoil;
	ucBuf[4] = uiDate >> 8;
	ucBuf[5] = uiDate;
	crc      = GetCRC16(ucBuf, 6);
	crch     = crc >> 8;
	crcl     = crc &  0xFF;
	ucBuf[6] = crch;
	ucBuf[7] = crcl;

	Send_Data(ucBuf, 8);
	RS485Busy = 1;
}









