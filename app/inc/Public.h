

#ifndef __PUBLIC_H__
#define __PUBLIC_H__


#include "stm32f10x.h"


extern void Delayus(long us);

extern void Delayms(long Nms);


//一分钟差两秒
extern void DelayMS(long Nms);

//工作参数的初始化
extern void InitWorkPara(void);

//判断系统文件是否完整
extern int CheckSewSysState(void);
//跳转APP
extern void JumpToApp(void);

//CRC-16/XMODEM
extern u16 CRC16(u8 *buf, int len);
extern u16 CRC16A(u8 *buf, int iLen, u16 crc);
//从片内FLASH读取数据进行CRC16校验
extern u16 CRC16FromFlash(u32 addess, u32 len);
//从片内FLASH读取数据进行CRC16校验
extern u16 GetParaCRC16(u8 type, u32 len);

extern short bytes2Short(unsigned char *bytes);

extern unsigned int bytes2IntegerA(unsigned char *bytes);
extern unsigned int bytes2Integer(unsigned char *bytes, int iLen, int start, int end);

extern unsigned long bytes2UnIntegerA(unsigned char *bytes);
extern unsigned long bytes2UnInteger(unsigned char *bytes, int iLen, int start, int end);



#endif

