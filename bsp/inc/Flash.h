

#ifndef __DBASE_FLASH_H__
#define __DBASE_FLASH_H__


#include "bsp.h"


//引导程序占用32K空间	0x0800 0000 - 0x0800 C000
//应用程序占用160K空间	0x0800 C000 - 0x0803 4000
//数据占用64K空间	0x0803 4000 - 0x0807 FFFF
//48k+160k+48k
/*
256K  (2K为一个page一共有128个page)
2	2	2	2	.........2

*flash 需要重新定义,

名称               地址                      大小(字节)
页0   0x0800 0000 - 0x0800 07FF  			2K
页1 	 0x0800 0800 - 0x0800 0FFF  			2K
页2 	 0x0800 1000 - 0x0800 17FF 				2K
页3   0x0800 1800 - 0x0800 1FFF  			2K
…  …  …
…  …  …
页255    0x0807 F800 - 0x0807 FFFF  			2K



*/


#define	IAP_FLASH_ADDR		(0x08000000)//引导程序地址(48k)
#define	APP_FLASH_ADDR		(0x0800C000)//应用程序地址(400K-32k)//程序144K-32k + 256K FPGA程序数据
#define	DATA_FLASH_ADDR		(0x08068000)//存储数据地址(64k+32k)	//增加数据存储 2022.0319

#define	END_FLASH_ADDR		(0x08080000)//存储数据地址结束 512k

char DB_FlashWriteHalfWord(u32 addrOff, u16 data);

char DB_FlashWriteWord(u32 addrOff, u32 data);

char DB_FlashProgramedata (u32 addrOff, u16 data);

char DB_FlashWrite(u32 addrOff, u8 *pBuf, u32 size);

void DB_FlashRead(u32 addrOff, u8 *pBuf, u32 size);

char DB_FlashErase(u32 iPage);

char DB_FlashEraseUserData(u32 iPage);

char DB_FlashEraseAPP (void);

char DB_FlashReadUserData(u32 addrOff, u8 *pBuf, u32 size);

char DB_FlashWriteUserData(u32 addrOff, u8 *pBuf, u32 size);

char DB_FlashWriteData(u32 WriteAddr, u8 *pBuffer, u16 NumByteToWrite);


//char DB_FlashEraseUserData(u32 addrOff, u32 size);


#endif



