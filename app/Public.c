/*******************************************************************************
* Copyright 2021, 杭州飞邦数控科技有限公司
* All right reserved
*
* 文件名称：Public
*
* 文件标识：Public
* 摘    要：公有函数集合
*
*
* 当前版本：V1.0
* 作    者：wcp
* 完成日期：2021/2/7
* 编译环境：C:\Program Files (x86)\IAR Systems\Embedded Workbench 7.0\arm
*
* 历史信息：
*******************************************************************************/
#include "Public.h"
#include "ToeTechnology.h"
#include "Bsp.h"
#include "main.h"
#include "Flash.h"
#include "Interrupt.h"
#include "stm32f10x_it.h"
#include "Dlib_Product_string.h"
#include "led.h"
#include "SPI3.h"
#include "SPI1.h"
#include "iic.h"

#define ApplicationAddress    0x800A000    //这个是APP程序的首址.

typedef  void (*pFunction)(void);


static const unsigned short crc16tab[256] =
{
	0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
	0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
	0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
	0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
	0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
	0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
	0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
	0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
	0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
	0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
	0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
	0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
	0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
	0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
	0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
	0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
	0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
	0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
	0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
	0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
	0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
	0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
	0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
	0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
	0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
	0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
	0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
	0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
	0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
	0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
	0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
	0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0
};

void Delayus(long us)
{
	long i, k;
	for (i = 0; i < us; i++)
	{
#ifdef  GDCPU
		for (k = 0; k < 10; k++);  //1.02us  2023.8.16
#else
		for (k = 0; k < 10; k++);
#endif
	}
}


void Delayms(long ms) //100us
{
	long i, j, k;
	for (i = 0; i < ms; i++)
	{
#ifdef  GDCPU
		for (j = 0;  j < 150; j++)   //2023.5.8  100us  2023.5.25 2023.8.6 100us 2023.8.16  
		{
			for (k = 0; k < 10; k++);
		}
#else
		for (j = 0;  j < 70; j++)
		{
			for (k = 0; k < 10; k++);
		}
#endif
	}
}

void DelayMS(long ms)
{
	long i, j, k;
	for (i = 0; i < ms; i++)
	{
#ifdef  GDCPU
		for (j = 0; j < 240; j++)    //180  1.02MS  240  1.35MS
		{
			for (k = 0; k < 100; k++);
		}
#else
		for (j = 0; j < 120; j++)
		{
			for (k = 0; k < 100; k++);
		}
#endif
	}
}
//2023.7.31  缝头工艺运行的时候延时
void DelayMSRun(u16 ms)
{
  	u16 iActDelayRun;  
    iActDelayRun=ms;
  if(iActDelayRun>9999)  //最大2秒  2023.9.24
  {
    iActDelayRun=9999;  
  }  
	long i, j, k;
	for (i = 0; i < iActDelayRun; i++)
	{
#ifdef  GDCPU
		for (j = 0; j < 240; j++)
		{
			for (k = 0; k < 100; k++);
		}
#else
		for (j = 0; j < 120; j++)
		{
			for (k = 0; k < 100; k++);
		}
#endif
	}
}
/**********************************************函数定义*****************************************************
* 函数名称: void InitWorkPara(void)
* 输入参数: void
* 返回参数: void
* 功    能: 工作参数初始化
* 作    者: by wcp
* 日    期: 2021/2/7
************************************************************************************************************/
void InitWorkPara(void)
{
	int i;
	memset((void *)(&BasicInfo), 0, sizeof(BASICINFO));
	memset((void *)(&WorkInfo), 0, sizeof(WORKINFO));
	memset((void *)(&SewTeoFileContext), 0, sizeof(SEWTEOFILECONTEXT));

	for (i = 0; i < 50; i++)
	{
		memset((void *)(&SewSensInfo[i]), 0, sizeof(SEWSENSINFO));
	}
	 
	memset((void *)(&GasConfigInfo), 0, sizeof(GASCONFIGINFO));
}

//判断系统文件是否完整
int CheckSewSysState(void)
{
	int i = 0;

	/*
	if(BasicInfo.iPinCaseAmount == 0)
	{
		//WorkInfo.cSewSysState = 0;
		//return 1;
	}

	if(SewSensInfo[0].cEnable == 0)
	{
		SEWSENSINFO SewSenInfo;
		memset((void *)(&SewSenInfo), 0, sizeof(SEWSENSINFO));

		for ( i = 0; i < 50; i++)
		{
			if(memcmp((void *)(&SewSensInfo[i]),(void *)(&SewSenInfo),  sizeof(SEWSENSINFO)) != 0)
			{
				break;
			}
		}
		if(i>=50)
		{
			WorkInfo.cSewSysState = 0;
			return 1;
		}			
	}
	*/

	if(SewTeoFileContext.iActLength == 0)
	{
		WorkInfo.cSewSysState = 0;
		return 1;
	}

	//系统参数完整
	WorkInfo.cSewSysState = 1;
	return 0;
}

//跳转APP
void JumpToApp(void)
{
	pFunction   Jump_To_Application;
	u32      JumpAddress;

	//PRINTF("*************** STM32 IAP********************");

	PRINTF("Jump_To_Application ");

	if (((*(__IO uint32_t *)ApplicationAddress) & 0x2FFE0000 ) == 0x20000000)
	{
		__set_PRIMASK(1);  //关中断；       __set_PRIMASK(0)

		//跳转至用户代码
		JumpAddress = *(__IO uint32_t *) (ApplicationAddress + 4);
		Jump_To_Application = (pFunction) JumpAddress;

		__set_PSP(*(__IO uint32_t *) ApplicationAddress);
		__set_CONTROL(0);

		//初始化用户程序的堆栈指针
		__set_MSP(*(__IO uint32_t *) ApplicationAddress);
		Jump_To_Application();
	}
	else
	{
		//PRINTF("没有找到应用程序");
		while (1);
	}
}


//CRC-16/XMODEM
u16 CRC16(u8 *buf, int len)
{
	register int counter;
	register u16 crc = 0;
	for ( counter = 0; counter < len; counter++)
		crc = (crc << 8) ^ crc16tab[((crc >> 8) ^ * (char *)buf++) & 0x00FF];
	return crc;
}


u16 CRC16A(u8 *buf, int iLen, u16 crc)
{
	register int counter;
	register u16 crc16 = 0;

	crc16 = crc;
	for ( counter = 0; counter < iLen; counter++)
		crc16 = (crc16 << 8) ^ crc16tab[((crc16 >> 8) ^ * (char *)buf++) & 0x00FF];
	return crc16 & 0xffff;
}

//从片内FLASH读取数据进行CRC16校验
u16 CRC16FromFlash(u32 addess, u32 len)
{
	u8	*p = NULL;
	register int counter;
	register u16 crc = 0;
	p = (u8 *)(addess);
	FLASH_Unlock();
	for ( counter = 0; counter < len; counter++)
	{
		crc = (crc << 8) ^ crc16tab[((crc >> 8) ^ * (char *)p++) & 0x00FF];
	}
	FLASH_Lock();

	PRINTF("======(APP)CRC16FromFlash crc:%d======", crc);
	return crc;
}

//从片内FLASH读取数据进行CRC16校验
u16 GetParaCRC16(u8 type, u32 len)
{
	u32 addess = 0;

	if (type == 2)
		addess = DATA_FLASH_ADDR + SewToeFileHeadAddr;//缝头参数文件头 1page 2048字节，
	else if (type == 3)
		addess = DATA_FLASH_ADDR + SewToeFileStaAddr;//缝头参数文件数据32k，
	else if (type == 4)
		addess = DATA_FLASH_ADDR + SewSenslData_Row;//步序内容数据
	else if (type == 5)
		addess = DATA_FLASH_ADDR + CFGConfigData_Row;//气阀配置数据
	return CRC16FromFlash(addess, len);

}

short bytes2Short(unsigned char *bytes)
{
	short num = 0;
	int length = sizeof(bytes) > 2 ? 2 : sizeof(bytes);
	for (int i = 0; i < length; i++)
	{
		num += ((bytes[i] & 0xff) << (8 * i));
	}
	return num;
}

unsigned int bytes2IntegerA(unsigned char *bytes)
{
	unsigned int num = 0;
	int length = sizeof(bytes) > 2 ? 2 : sizeof(bytes);  //取的是地址的长度 sizeof(bytes) = 4
	for (int i = 0; i < length; i++)
	{
		num += ((bytes[i] & 0xff) << (8 * i));
	}
	return (num & 0x0FFFFL);
}

unsigned int bytes2Integer(unsigned char *bytes, int iLen, int start, int end)
{
	if ((iLen < start) || iLen < (end - 1) || (start > end))
	{
		return 0;
	}
	unsigned int num = 0;
	int length = (end - start) > 4 ? 4 : (end - start);
	for (int i = start; i < (start + length); i++)
	{
		num += ((bytes[i] & 0xff) << (8 * (i - start)));
	}
	return (num & 0x0FFFFL);
}

unsigned long bytes2UnIntegerA(unsigned char *bytes)
{

	int num = 0;
	int length = sizeof(bytes) > 4 ? 4 : sizeof(bytes);
	for (int i = 0; i < length; i++)
	{
		num += ((bytes[i] & 0xff) << (8 * i));
	}
	return (num & 0x0FFFFFFFFL);
}

unsigned long bytes2UnInteger(unsigned char *bytes, int iLen, int start, int end)
{

	if (iLen < start || iLen < (end - 1) || (start > end))
	{
		return 0;
	}
	int num = 0;
	int length = (end - start) > 4 ? 4 : (end - start);
	for (int i = start; i < (start + length); i++)
	{
		num += (((bytes [i]) & 0xff) << (8 * (i - start)));
	}
	return (num & 0x0FFFFFFFFL);
}



//定时器1(10ms)
void Drv_InterruptTime2_1ms_Process(void)
{


}











