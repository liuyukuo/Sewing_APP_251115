#include "Tim_AccDec.h"


speedRampData srd;
u8 MotionStatus = 0; //电机的状态 0：停止，1：运动
u16 iLast_Accel_Delay;  //加速过程中的最后一个C值
static  u32 iLast_Spd = 0 ;
u16 iNow_Delay;         /*******************此变量原本为静态变量，为了移植中断函数，改为了全局变量，加减速不正确的话可能与这里有关********/

/*********************************函数定义*************************************
*函数名称：uint32_t axis_sqrt(uint32_t x)
*输入参数：要开方的值
*输出参数：空
*功能：开方函数
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
/*纯手写开方函数*/
u32 axis_sqrt(u32 x)
{
	register u32 xr;  // result register
	register u32 q2;  // scan-bit register
	register u8 f;   // flag (one bit)

	xr = 0; 					// clear result
	q2 = 0x40000000L;			// higest possible result bit
	do
	{
		if ((xr + q2) <= x)
		{
			x -= xr + q2;
			f = 1;					// set flag
		}
		else
		{
			f = 0;					// clear flag
		}
		xr >>= 1;
		if (f)
		{
			xr += q2;				// test flag
		}
	}
	while (q2 >>= 2);			// shift twice
	if (xr < x)
	{
		return xr + 1; 			// add for rounding
	}
	else
	{
		return xr;
	}
}

/*********************************函数定义*************************************
*函数名称：void MotorFollow(u32 iAcc,u32 iDec,float speed)
*输入参数：加速度  减速度  速度
*输出参数：空
*功能：梯形加减速
*作者：By Liu
*日期：2020-11-17
******************************************************************************/
void MotorFollow(u32 iAcc, u32 iDec, float speed)
{
  	static u32 spd;   //目标角速度     
	//static u16 capture = 0;
	u32 iMax_Lim; 
        
	spd = (u32)(speed * 3.14159 / 3) ;

	if (( MotionStatus == 0) || (spd >= 0))                     //如果当前电机是停止，并且目标速度大于0
	{
		srd.run_state = ACCEL;                    //定义为加速
		MotionStatus = 1;                         //电机标记为运行

		srd.step_delay = 2500;                    //C0值
		// min_delay = (alpha / tt)/ w
		srd.min_delay  =  A_T_x10 / spd / 2;        //到达目标速度时的C，目标C

		// iMax_Lim = speed^2 / (2*alpha*accel)
		iMax_Lim = spd * spd / (2 * iAcc); 	      //到达目标速度所需的步数

		if (srd.step_delay <= srd.min_delay) // 如果加速幅度很小可以直接用C做C0
		{
			srd.step_delay = srd.min_delay;
			iLast_Accel_Delay = srd.min_delay;
			srd.run_state = RUN; //
		}
		else
		{
			srd.run_state = ACCEL; //如果不是，就要加速
		}

		srd.accel_count = 0;  //  总计数器清零
		MotionStatus = 1;       //  运动

		// TIM_CtrlPWMOutputs(TIM8,ENABLE);            //   使能输出
		//TIM_SetCompare1(TIM8,srd.step_delay);       // 写入CCR1
		TIM_SetCompare1(TIM8, TIM_GetCapture1(TIM8) + srd.step_delay); //-----
		TIM_SetAutoreload(TIM8, srd.step_delay);    // 写入ARR
		TIM_ITConfig(TIM8, TIM_IT_CC1, ENABLE);     //开启中断
		TIM_CCxCmd(TIM8, TIM_Channel_1, TIM_CCx_Enable);
		// TIM_Cmd(TIM8, ENABLE);                  //  使能TIM8
	}
	else                                                  //此时电机在运行，再改变其速度
	{
		srd.step_delay = iNow_Delay;    //C0从当前的C值开始计算
		srd.min_delay  = A_T_x10 / spd / 2;

		if (spd == 0)
		{
			srd.run_state = STOP;
			MotionStatus = 0;       //  运动
		}
		else
		{
			if (iLast_Spd < spd)
			{
				srd.run_state = ACCEL;
				if (srd.step_delay <= srd.min_delay) // 如果加速幅度很小可以直接用C做C0
				{
					iLast_Accel_Delay = srd.min_delay;
					srd.step_delay = srd.min_delay;
					srd.run_state = RUN; //
				}
				else
				{
					srd.run_state = ACCEL; //如果不是，就要加速
				}
			}
			else if (iLast_Spd > spd)
			{
				srd.run_state = DECEL;
			}
			else
			{
				srd.run_state = RUN;
			}
			MotionStatus = 1;       //  运动
		}

		// 公式iMax_Lim = speed^2 / (2*alpha*accel)
		iMax_Lim = spd * spd / (2 * iAcc); 	      //到达目标速度所需的步数

		//      if(srd.step_delay <= srd.min_delay) // 如果加速幅度很小可以直接用C做C0
		//      {
		//      srd.step_delay = srd.min_delay;
		//      srd.run_state = RUN; //
		//    }
		//    else{
		//      srd.run_state = ACCEL; //如果不是，就要加速
		//    }

		//  总计数器清零
		TIM_CtrlPWMOutputs(TIM8, ENABLE); //   使能输出
		//TIM_SetCompare1(TIM8,srd.step_delay);       // 写入CCR1
		TIM_SetCompare1(TIM8, TIM_GetCapture1(TIM8) + srd.step_delay);
		//TIM_SetAutoreload(TIM8,srd.step_delay);     // 写入ARR
		TIM_ITConfig(TIM8, TIM_IT_CC1, ENABLE);     //开启中断
		TIM_CCxCmd(TIM8, TIM_Channel_1, TIM_CCx_Enable);
		//   TIM_Cmd(TIM8, ENABLE);                  //  使能TIM8

	}
	iLast_Spd = spd ;

}

