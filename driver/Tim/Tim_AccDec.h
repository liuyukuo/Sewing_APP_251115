#ifndef __ACC_DEC_H
#define __ACC_DEC_H
#include "stm32f10x.h"

typedef struct
{
    u8 run_state ;//运动状态
    u8 dir ;  //运动方向
    s32 step_delay;//下一个脉冲的周期（时间间隔），启动时为加速度 -- 变量C
    u32 decel_start;//减速启动的位置
    s32 decel_val;//设置减速速率
    s32 min_delay;//匀速时的C---目标C
    s32 accel_count;//加减速步数计数--步数n
} speedRampData;
extern speedRampData srd;


#define sysclk 72000000
#define PSC    35

#define Clockwise 0          //顺时针
#define anticlockwise 1      //逆时针

//运行状态：run_state
#define  STOP  0
#define  DECEL 1
#define  ACCEL 2
#define  RUN   3

//电机参数
#define  T8_Freq     (sysclk/(PSC+1))   //定时器计数频率 2MHz
#define  FSPR        200                //旋转一圈需要的步数
#define  SPR         (Micro_Step*FSPR)  //旋转一圈需要的脉冲数
#define  Micro_Step  2                 //细分数

//数学 常量
#define  Alpha          ((float)(2*3.14159/SPR))
#define  A_T_x10        ((float)(Alpha*T8_Freq*10))  //常量定义，并10倍处理
#define  T8_Freq_mod    ((float)(T8_Freq*0.676/10))  //0.676修正误差值
#define  A_SQ           ((float)(2*Alpha*100000)) //196.
#define  A_x200         ((float)(200*Alpha))



void MotorFollow(u32 iAcc,u32 iDec,float speed);
uint32_t axis_sqrt(u32 x);



#endif
