


#include "Flash.h"
#include "stm32f10x_flash.h"

#define PAGESIZE	2048
static u8 FLASH_BUF[2048];


char DB_FlashWriteHalfWord(u32 addrOff, u16 data)
{
	FLASH_Status  FlashStatus = FLASH_COMPLETE;
	FLASH_Unlock();
	FlashStatus = FLASH_ProgramHalfWord(addrOff, data);
	FLASH_Lock();

	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

char DB_FlashWriteWord(u32 addrOff, u32 data)
{
	FLASH_Status  FlashStatus = FLASH_COMPLETE;
	FLASH_Unlock();
	FlashStatus = FLASH_ProgramWord(addrOff, data);
	FLASH_Lock();
	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

char DB_FlashProgramedata (u32 addrOff, u16 data)
{
	FLASH_Status  FlashStatus = FLASH_COMPLETE;
	static u32 flashwptr = 0x8012000;

	FLASH_Unlock();

	FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
	FlashStatus = FLASH_ProgramHalfWord(flashwptr, data);
	flashwptr = flashwptr + 2;

	FLASH_Lock();
	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

char DB_FlashWrite(u32 addrOff, u8 *pBuf, u32 size)
{
	u32 cnt = 0;
	u16 writeBuf;
	FLASH_Status  FlashStatus = FLASH_COMPLETE;

	FLASH_Unlock();

	for (cnt = 0; cnt < size; cnt++)
	{
		writeBuf = pBuf[cnt] + pBuf[cnt + 1] * 256;
		FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
		FlashStatus = FLASH_ProgramHalfWord(addrOff + cnt, writeBuf);
		if (FlashStatus != FLASH_COMPLETE)
		{
			break;
		}
		cnt++;
	}
	FLASH_Lock();

	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

void DB_FlashRead(u32 addrOff, u8 *pBuf, u32 size)
{
	u32 cnt = 0;
	u8	*p = NULL;

	p = (u8 *)(addrOff);

	FLASH_Unlock();
	for (cnt = 0; cnt < size; cnt++)
	{
		*(pBuf + cnt) = *p++;
	}
	FLASH_Lock();
}

//清除App Flash空间
char DB_FlashErase(u32 iPage)
{
	FLASH_Status  FlashStatus = FLASH_COMPLETE;

	//	FLASH_Unlock();

	//	FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);

	//	FlashStatus = FLASH_ErasePage(iPage * PAGESIZE);

	//	FLASH_Lock();

	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


//清除App Flash空间
char DB_FlashEraseAPP (void)
{
	u8 n = 0;

	FLASH_Status  FlashStatus = FLASH_COMPLETE;

	FLASH_Unlock();

	FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
	for (n = 0; n < 112; n++)
	{
		if (WATCHDOG_STATE == 1)
		{
			IWDG_ReloadCounter();	//喂狗
		}
		FlashStatus = FLASH_ErasePage(0x800C000 + (n * PAGESIZE));
		if (FlashStatus != FLASH_COMPLETE)
		{
			break;
		}
	}

	FLASH_Lock();

	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


//清除App Flash空间
char DB_FlashEraseUserData(u32 iPage)
{
	u32 ADDRESS = DATA_FLASH_ADDR +  iPage * PAGESIZE;
	//判断数据空间范围
	if (((ADDRESS) < DATA_FLASH_ADDR) || ((ADDRESS) >= END_FLASH_ADDR))
	{
		return 2;	//数据超出范围
	}
	FLASH_Status  FlashStatus = FLASH_COMPLETE;

	FLASH_Unlock();

	FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);

	FlashStatus = FLASH_ErasePage(DATA_FLASH_ADDR + iPage * PAGESIZE);

	FLASH_Lock();

	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

//读用户存储数据
char DB_FlashReadUserData(u32 addrOff, u8 *pBuf, u32 size)
{
	u32 ADDRESS = DATA_FLASH_ADDR + addrOff;
	//判断数据空间范围
	if (((ADDRESS) < DATA_FLASH_ADDR) || ((ADDRESS) >= END_FLASH_ADDR))
	{
		return 2;	//数据超出范围
	}

	u32 cnt = 0;
	u8	*p = NULL;

	p = (u8 *)(DATA_FLASH_ADDR + addrOff);

	FLASH_Unlock();
	for (cnt = 0; cnt < size; cnt++)
	{
		*(pBuf + cnt) = *p++;
	}
	FLASH_Lock();
	return 0;
}

//写用户存储数据
char DB_FlashWriteUserData(u32 addrOff, u8 *pBuf, u32 size)
{
	u32 ADDRESS = DATA_FLASH_ADDR + addrOff;
	//判断数据空间范围
	if (((ADDRESS) < DATA_FLASH_ADDR) || ((ADDRESS) >= END_FLASH_ADDR))
	{
		return 2;	//数据超出范围
	}
	char cRet;
	u32 cnt = 0;
	u16 writeBuf;
	FLASH_Status  FlashStatus = FLASH_COMPLETE;

	//先删除对应的page
	u32 lngOSTime = OS_TimeMS;
	cRet = DB_FlashEraseUserData(addrOff / PAGESIZE);
	if (cRet != 0)
	{
		return cRet;
	}
	PRINTF("删除page时长-地址:%d-%d", OS_TimeMS - lngOSTime,addrOff);

	lngOSTime = OS_TimeMS;
	FLASH_Unlock();

	for (cnt = 0; cnt < size; cnt++)
	{
		writeBuf = pBuf[cnt] + pBuf[cnt + 1] * 256;
		FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
		FlashStatus = FLASH_ProgramHalfWord(DATA_FLASH_ADDR + addrOff + cnt, writeBuf);
		if (FlashStatus != FLASH_COMPLETE)
		{
			break;
		}
		cnt++;
	}
	FLASH_Lock();
	PRINTF("写入page数据时长:%d", OS_TimeMS - lngOSTime);

	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

char DB_FlashWriteUserData_NoCheck(u32 addrOff, u8 *pBuf, u32 size)
{
	u32 ADDRESS = DATA_FLASH_ADDR + addrOff;
	//判断数据空间范围
	if (((ADDRESS) < DATA_FLASH_ADDR) || ((ADDRESS) >= END_FLASH_ADDR))
	{
		return 2;	//数据超出范围
	}

	u32 cnt = 0;
	u16 writeBuf;
	FLASH_Status  FlashStatus = FLASH_COMPLETE;

	FLASH_Unlock();

	for (cnt = 0; cnt < size; cnt++)
	{
		writeBuf = pBuf[cnt] + pBuf[cnt + 1] * 256;
		FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
		FlashStatus = FLASH_ProgramHalfWord(DATA_FLASH_ADDR + addrOff + cnt, writeBuf);
		if (FlashStatus != FLASH_COMPLETE)
		{
			break;
		}
		cnt++;
	}
	FLASH_Lock();

	if (FlashStatus != FLASH_COMPLETE)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}



//写 FLASH
//在指定地址开始写入指定长度的数据
//该函数带擦除操作!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址
//NumByteToWrite:要写入的字节数(最大4096)
char DB_FlashWriteData(u32 WriteAddr, u8 *pBuffer, u16 NumByteToWrite)
{
	//u8 FLASH_BUFA[2048]={0};

	u32 ADDRESS = DATA_FLASH_ADDR + WriteAddr;
	//判断数据空间范围
	if (((ADDRESS) < DATA_FLASH_ADDR) || ((ADDRESS) >= END_FLASH_ADDR))
	{
		return 2;	//数据超出范围
	}

	char cRet;
	u32 secpos;
	u16 secoff;
	u16 secremain;
	u16 i;
	secpos = WriteAddr / PAGESIZE; //扇区地址 0~511 for w25x16
	secoff = WriteAddr % PAGESIZE; //在扇区内的偏移
	secremain = PAGESIZE - secoff; //扇区剩余空间大小
	if (NumByteToWrite <= secremain)
		secremain = NumByteToWrite; //不大于2048个字节
	while (1)
	{
		DB_FlashReadUserData(secpos * PAGESIZE, FLASH_BUF, PAGESIZE); //读出整个扇区的内容
		for (i = 0; i < secremain; i++) //校验数据
		{
			if (FLASH_BUF[secoff + i] != 0XFF) break; //需要擦除
		}
		if (i < secremain) //需要擦除
		{
			cRet = DB_FlashEraseUserData(secpos);//擦除这个扇区
			if (cRet != 0) return cRet;
			for (i = 0; i < secremain; i++) //复制
			{
				FLASH_BUF[i + secoff] = pBuffer[i];
			}
			cRet = DB_FlashWriteUserData_NoCheck(secpos * PAGESIZE, FLASH_BUF, PAGESIZE); //写入整个扇区
			if (cRet != 0) return cRet;
		}
		else
		{
			cRet = DB_FlashWriteUserData_NoCheck(WriteAddr, pBuffer, secremain); //写已经擦除了的,直接写入扇区剩余区间.
			if (cRet != 0) return cRet;
		}

		if (NumByteToWrite == secremain)
		{
			PRINTF("DB_FlashWriteData写入结束了");
			break;//写入结束了
		}
		else//写入未结束
		{
			secpos++;//扇区地址增1
			secoff = 0; //偏移位置为0
			pBuffer += secremain; //指针偏移
			WriteAddr += secremain; //写地址偏移
			NumByteToWrite -= secremain; //字节数递减
			if (NumByteToWrite > PAGESIZE)
				secremain = PAGESIZE;  //下一个扇区还是写不完
			else
				secremain = NumByteToWrite;  //下一个扇区可以写完了
		}
	}
	return 0;
}


////清除 用户数据对应的 Flash空间
//char DB_FlashEraseUserData(u32 addrOff, u32 size)
//{
//	u8 n = 0;

//	FLASH_Status  FlashStatus = FLASH_COMPLETE;

//	FLASH_Unlock();

//	FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
//	for (n = 0; n <= (size / PAGESIZE); n++)
//	{
//		if (WATCHDOG_STATE == 1)
//		{
//			IWDG_ReloadCounter();	//喂狗
//		}
//		FlashStatus = FLASH_ErasePage(addrOff + (n * PAGESIZE));
//		if (FlashStatus != FLASH_COMPLETE)
//		{
//			break;
//		}
//	}

//	FLASH_Lock();

//	if (FlashStatus != FLASH_COMPLETE)
//	{
//		return 1;
//	}
//	else
//	{
//		return 0;
//	}

//}


