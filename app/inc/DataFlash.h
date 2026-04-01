
#ifndef __DATAFLASH_H__
#define __DATAFLASH_H__

#include "main.h"

//读取基本参数信息
extern int ReadBasicInfo(BASICINFO *pBasicInfo);

//写基本参数信息
extern int WriteBasicInfo(BASICINFO *pBasicInfo);

//读缝头灵敏度50组数据
extern int ReadSewSensInfo(SEWSENSINFO pSewSensInfo[]);


//写缝头文件
extern int WriteSewSensData( u8 *pBuf, u32 size);

//解析缝头参数表
extern int WriteSewingHeadData( u8 *pBuf, u32 size);

//写缝头文件统计表和缝头文件动作表数据
extern int WriteSewingFileData(u32 addrOff, u8 *pBuf, u32 size);

//读气阀配置参数
extern int ReadGasConfigInfo(GASCONFIGINFO *GasConfigInfo);

//写气阀配置参数
extern int WriteGasConfigInfo(GASCONFIGINFO *pGasConfigInfo);

//写气阀配置参数文件
extern int WriteGasConfigData( u8 *pBuf, u32 size);

//写下发的文件数据
extern int WriteAllDataInfo(int iType, u32 addrOff, u8 *pBuf, u32 size);



#endif



















