
/*******************************************************************************
* Copyright 2021, 杭州飞邦数控科技有限公司
* All right reserved
*
* 文件名称：DataFlash.c
*
* 文件标识：DataFlash.c
* 摘    要：本地数据存储
*
*
* 当前版本：V1.0
* 作    者：wcp
* 完成日期：2021/2/16
* 编译环境：C:\Program Files (x86)\IAR Systems\Embedded Workbench 7.0\arm
*
* 历史信息：
*******************************************************************************/


#include "main.h"
#include "bsp.h"
#include "DataFlash.h"
#include "Flash.h"
#include "Public.h"
#include "ToeTechnology.h"

//读取基本参数信息
int ReadBasicInfo(BASICINFO *pBasicInfo)
{
	u8 Buffer[256] = {0};//注意:BASICINFO结构体数据不能大于Buffer[256]
	u8 BufferF[256] = {0};
	unsigned int FilePos;
	unsigned int FileLen;

	FilePos = BasicData_Row;
	FileLen = sizeof(BASICINFO);
	DB_FlashReadUserData(FilePos, Buffer, FileLen);

	memset(BufferF,0xff,sizeof(BufferF));
	if(memcmp(BufferF,Buffer,FileLen)==0)
	{
		memset(Buffer,0x00,sizeof(Buffer));
	}
	
	memcpy(pBasicInfo, Buffer, sizeof(BASICINFO));

	return 0;
}

//写基本参数信息
int WriteBasicInfo(BASICINFO *pBasicInfo)
{
	int ret;
	u8 Buffer[256] = {0};//注意:BASICINFO结构体数据不能大于Buffer[256]

	unsigned int FilePos;
	unsigned int FileLen;
    
    PRINTF("======写基本参数信息======");

	FilePos = BasicData_Row;
	FileLen = sizeof(BASICINFO);
	memcpy(Buffer, pBasicInfo, sizeof(BASICINFO));

	FileLen = sizeof(Buffer);
	ret = DB_FlashWriteUserData(FilePos, Buffer, FileLen);

	return ret;
}


//读缝头灵敏度50字节
int ReadSewSensInfo(SEWSENSINFO pSewSensInfo[])
{
	int i;
	u8 Buffer[256] = {0};
	u8 BufferF[256] = {0};
	unsigned long long a = 0x0000000000000001;

	unsigned int FilePos;
	unsigned int FileLen;

	int iLen = sizeof(SEWSENSINFO);

	FilePos = SewSenslData_Row;
	FileLen = sizeof(SEWSENSINFO) * 50;
	DB_FlashReadUserData(FilePos, Buffer, FileLen);
	//判断读取的数据是否是FF ，如果是则置0
	memset(BufferF,0xff,sizeof(BufferF));
	if(memcmp(BufferF,Buffer,FileLen)==0)
	{
		memset(Buffer,0x00,sizeof(Buffer));
	}

	for (i = 0; i < 50; i++)
	{
		memcpy(&pSewSensInfo[i], Buffer + (iLen * i), iLen);
	}
	//信号使能设置屏蔽位2022.7.7 
	for (i = 0; i < 50; i++)
	{
		//0 -关 1-开
		if ((pSewSensInfo[i].cEnable&0x0f) != 0)    //2024.4.18 高4位当电平使用
		{
			CloSigErrorBit &= ~(a << i);
		}
		else
		{
			CloSigErrorBit |= (a << i);
		}
		//0 -正常 1-反向 2024.4.18   2024.4.19
		if ((pSewSensInfo[i].cEnable&0xf0) != 0) 
        {
          SewSensLevel[i]=1;
            
        }
        else
        {
          SewSensLevel[i]=0;
        }


	}
	return 0;
}



//写缝头灵敏度文件
int WriteSewSensData( u8 *pBuf, u32 size)
{

	int ret = 0;
	unsigned long FilePos = 0;
    
    PRINTF("======写缝头灵敏度文件======");

	//缝头灵敏度参数256字节，
	FilePos = SewSenslData_Row;

	ret = DB_FlashWriteUserData(FilePos, pBuf, size);

	return ret;
}


//写缝头文件头和参数表数据 192字节
int WriteSewingHeadData( u8 *pBuf, u32 size)
{

	int ret = 0;
	unsigned long FilePos = 0;
    
    PRINTF("======写缝头文件头和参数表数据======");

	//缝头参数文件头 1page 2048字节，
	FilePos = SewToeFileHeadAddr;

	ret = DB_FlashWriteUserData(FilePos, pBuf, size);

	return ret;
}

//写缝头文件统计表和缝头文件动作表数据
int WriteSewingFileData(u32 addrOff, u8 *pBuf, u32 size)
{

	int ret = 0;
	unsigned long FilePos = 0;
    
    PRINTF("======写缝头文件统计表和缝头文件动作表数据======");

	//缝头参数文件头 1page 2048字节，
	FilePos = (SewToeFileStaAddr) + (addrOff - 1) * 2048;

	ret = DB_FlashWriteUserData(FilePos, pBuf, size);

	return ret;
}



//读气阀配置参数
int ReadGasConfigInfo(GASCONFIGINFO *pGasConfigInfo)
{

	u8 Buffer[2048] = {0};
	u8 BufferF[256] = {0};

	PRINTF("================读气阀配置参数================\n");

	unsigned int FilePos;
	unsigned int FileLen;

	FileLen = sizeof(GASCONFIGINFO);
	FilePos = CFGConfigData_Row;
	
	DB_FlashReadUserData(FilePos, Buffer, FileLen);
	//判断读取的数据是否是FF ，如果是则置0
	memset(BufferF,0xff,sizeof(BufferF));
	if(memcmp(BufferF,Buffer,sizeof(BufferF))==0)
	{
		memset(Buffer,0x00,sizeof(Buffer));
	}
	memcpy(pGasConfigInfo, Buffer, sizeof(GASCONFIGINFO));
	
	return 0;
}

//写气阀配置参数
int WriteGasConfigInfo(GASCONFIGINFO *pGasConfigInfo)
{
	int ret;
	u8 Buffer[2048] = {0};//注意:BASICINFO结构体数据不能大于Buffer[256]

	unsigned int FilePos;
	unsigned int FileLen;
    
    PRINTF("======写气阀配置参数======");

	FilePos = CFGConfigData_Row;
	FileLen = sizeof(GASCONFIGINFO);
	memcpy(Buffer, pGasConfigInfo, sizeof(GASCONFIGINFO));

	FileLen = sizeof(Buffer);
	ret = DB_FlashWriteUserData(FilePos, Buffer, FileLen);

	return ret;
}


//写气阀配置参数文件
int WriteGasConfigData( u8 *pBuf, u32 size)
{

	int ret = 0;
	unsigned long FilePos = 0;
    
    PRINTF("======写气阀配置参数文件======");

	//缝头灵敏度参数256字节，
	FilePos = CFGConfigData_Row;

	ret = DB_FlashWriteUserData(FilePos, pBuf, size);

	return ret;
}

//写下发的文件数据
int WriteAllDataInfo(int iType, u32 addrOff, u8 *pBuf, u32 size)
{
	int ret = 0;
	unsigned long FilePos = 0;
    
    PRINTF("======写下发的文件数据======");

	if (iType == 1)
	{
		FilePos = 0;//应用程序
		return 1;
	}
	else if (iType == 2)
		FilePos = SewingHeadData_Row;//缝头参数文件头 1page 2048字节，
	else if (iType == 3)
		FilePos = SewingData_Row + (addrOff - 1) * 2048; //缝头参数文件数据            32k，
	else if (iType == 4)
		FilePos = StepData_Row + (addrOff - 1) * 2048; //步序内容数据
	else
		FilePos = StepData_Row + (addrOff - 1) * 2048;

	ret = DB_FlashWriteUserData(FilePos, pBuf, size);

	return ret;
}






