

#include "includes.h"
#include "stm32f10x.h"
#include "main.h"

#ifndef __BSP_H__
#define __BSP_H__

#define	PRINTF(a...)		{printf(a);printf("\r\n");}
#define	ERRORF(a...)		{printf(a);printf("\r\n");}

//关键打印信息！
#define PRINTA(format, args...) fprintf(stdout, "[%s@%s,%d] " format "\n", __FUNCTION__, __FILE__, __LINE__, ## args );
#define DEBUG
/* add by zhaoshuai for debug print */
#ifdef DEBUG
    #define D_STR(_STR_)   printf("file:%s (line:%d) ---%s--\n", __FILE__,__LINE__,_STR_);
    #define D_LINE         printf("file:%s (line:%d) --fn--:%s\n" ,__FILE__,__LINE__,__FUNCTION__);
    #define D_CHAR(_CHAR_) printf("file:%s (line:%d) --%d--\n", __FILE__,__LINE__,_CHAR_);
    #define D_HEX(_HEX_)   printf("file:%s (line:%d) [----0x%x---]\n", __FILE__,__LINE__,_HEX_);
    #define D_Message(_STR_,_NUM_) printf("-----------------%d %s-------------------\n",_NUM_, _STR_);
    #define D_Byte(_HEX_)  printf("%02x ",_HEX_);
    #define D_DEC(_DEC_)  printf("%d\n",_DEC_);
    #define D_Version(_VERSION_)   printf("--------------------%02x %02x %02x %02x----------------\n", _VERSION_[0], _VERSION_[1],_VERSION_[2],_VERSION_[3]);
#else
    #define D_STR(_STR_)   ;
    #define D_LINE         ;
    #define D_CHAR(_CHAR_) ;
    #define D_HEX(_HEX_)   ;
    #define D_Message(_STR_,_NUM_)	;
    #define D_DEC(_DEC_)	;
    #define D_Version(_HEX_)	;
#endif


//打印信息
void Printf (const char *fmt, ...);

//毫秒
void BSP_TimeDelay(u32 nTime);

//模块初始化接口
 void BSP_SystemOpen();

//看门狗初始化
void BSP_IWDG_Init_S(u8 cDelays);

//看门狗重启
void IWDG_Sys_Reset(void);

//看门狗重启
void IWDG_Sys_Reset_Secend(u8 cDelays);

//Can 设置初始
void CANSet_Init(void);

#endif


