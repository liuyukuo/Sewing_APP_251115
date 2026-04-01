/**
  ******************************************************************************
  * @file    GPIO/IOToggle/stm32f10x_it.c
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and peripherals
  *          interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x_it.h"
#include "bsp.h"
#include "main.h"
#include "Interrupt.h"
#include "CanWork.h"
#include "led.h"
#include "powerstep_target.h"

/** @addtogroup STM32F10x_StdPeriph_Examples
  * @{
  */

/** @addtogroup GPIO_IOToggle
  * @{
  */
/* State values for ZTool protocal */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M3 Processor Exceptions Handlers                         */
/******************************************************************************/


/*最后一位是DP*/

u32	s_TimingDelay = 0;
u32	s_TimingTick = 0;

//检查固定位置信号 2022.7.22
extern unsigned char CheckSignalAction(unsigned char ID);
// 2024.4.18 extern void SignalActionID(unsigned char ID);
extern u32  TimerFrequency;
extern u16 s_PlateLRCount;

extern u8 s_SewPinRunPro;     // 2023.12.20  缝齿电机可以转
/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
	/* Go to infinite loop when Hard Fault exception occurs */
	while (1)
	{
	}
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
	/* Go to infinite loop when Memory Manage exception occurs */
	while (1)
	{
	}
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
	/* Go to infinite loop when Bus Fault exception occurs */
	while (1)
	{
	}
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
	/* Go to infinite loop when Usage Fault exception occurs */
	while (1)
	{
	}
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSV_Handler exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  * 系统节拍1ms进来一次
  */
void SysTick_Handler(void)
{
	OS_TimeMS++;
	if (s_TimingDelay != 0x00)
	{
		s_TimingDelay--;
	}
	s_TimingTick += 1;
    
 //   StepMotoRunInfo[2].iMotorBMQ=Get_Encoder(2); //2024.9.20 test
    
    
	if (s_TimingTick % 1 == 0)
	{

	}
	if (OS_TimeMS % 500 == 0)
	{
		LED4 = !LED4;
        
        //2025.8.9  缝头状态下检测 探头
        if((s_SewingMode != NoSewing)&&(s_SewingMode !=YarnRun))  //
        {
      //     iSewSingCheck++;
          if(s_SewPinRunPro==1)
          {
             iSewSingCheck++;      //2025.8.10
            if(iSewSingSpeed<60)
            {
               if(iSewSingCheck>12) //6秒
               {
                  s_SewPlateErrState = 2;         //缝头断线
                  MotorControl_CmdHardStop(SewingMotor);   //缝头电机停止 （紧急停止）
                  s_SewPinRunPro=0;//2023.12.30
                  MotorControl_WaitWhileActive(SewingMotor);

                  MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
                  MotorControl_WaitWhileActive(SewingMotor);
                  iSewSingCheck=0;
              
                }  
             }  
            else
            {
                if(iSewSingCheck>6) //3秒
               {
                  s_SewPlateErrState = 3;         //缝头机探头
                  MotorControl_CmdHardStop(SewingMotor);   //缝头电机停止 （紧急停止）
                  s_SewPinRunPro=0;//2023.12.30
                  MotorControl_WaitWhileActive(SewingMotor);

                  MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.4.16
                  MotorControl_WaitWhileActive(SewingMotor);
                  iSewSingCheck=0;
              
                }             
            
             } 
          
           }   
           else
           {  
                //2025.8.10  缝头机张力
              //2023.6.10  f05 缝头线张力 出错 报警，停车
              if((s_SewingMode!=NoSewing)&&(s_SewBigStep<4))  //2023.12.27  张力恢复不能执行会出错
              {
                  if(CheckSignalAction(55)==1)//55分头张力信号  
                  {

                      ExtiStopState = ExtiSewingStop;      //外部停止状态位置成缝头停止 2023.6.25
                       
                      s_SpecialAlarmType = 4;  //缝头线张力
                      s_SewWorkState = 3;      //2023.12.27   =3 改为  2   不报错
                      
                 //     Exti_TecModeBkp = s_StepTecMode;    //将工艺状态备份，恢复时从此状态恢复
                  //    s_StepTecMode = NoTeching;           //将模式置非工艺状态
                      
                      s_ExtiStopState = 0;  //清除急停标志位
                      s_StepStopState = 1;  // 添加步序终止标志位(当前步序已经紧急停止，未完成的步骤不在执行)
                      s_MotorZeroFlag = 0;   //2022.9.14
                      s_MotorFaultFlag = 0;  //2022.9.14           
                      s_EncoderErrFlag = 0;  //电机编码器报警标志位          
                      s_SewPlateErrState = 0;//清除标志位
                      BackLedLevel(s_LedLevelArr[1]);    //灯亮
            //          MotorControl_CmdHardHiZ(SewingMotor); //缝头电机使能关  2022.9.15      
             //         s_SewPinRunPro=0;//2023.12.30
                      
                      s_StopFlag = 0; //2023.12.27 故障切换到单步


                  }
              }             
          
           }
         }  
	}
    //2022.7.19 落袜和摆臂保护
    if((s_PlateLRM==1)&&(s_PlateLRMStop==0)) //2022.7.19   2024.4.19  2024.5.21
    {
      if ((SewSensInfo[11].cEnable&0X0F) == 0)  //2023.7.17   if (s_FallStockCount < SewSensInfo[25].cSens)
      {    
          if(CheckSignalAction(62)==1)//62信号 摆臂保护   
          {
             if(CheckSignalAction(62)==1)//62信号 摆臂保护
             {  
               
      //         Exti_HardStop();	
               //落袜要报警
            //   SignalActionID(62);  //2022.9.9
               if(s_PlateLRCount> SewSensInfo[11].cSens) //2023.7.17
               { 
                
                  s_SpecialAlarmType=2;  //摆臂保护  2022.9.10
                  s_PlateLRCount=0;
               }
               else
               {
                  s_PlateLRCount++;
                }  
               
              }
            }  
            else
            {
              s_PlateLRCount=0;
             
            }  
       }
     }
    
     if (s_SewingMode == NoSewing) //不是缝头
    {
   //   /*
    	//缝头零位灯一直亮
      //2023.7.17 前面4大步在报这个错误
      if(s_SewBigStep<4)  //2023.7.17
      { 
        /*  2023.7.28    缝头机位置报警先取消
        if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_9) == 0x00)
        {
            if(s_SewWorkState==1)
            {  
                s_SewWorkState = 3;
                s_SpecialAlarmType=3;   //缝头机位置不对 
            }
         } 
        else
        {
           if(s_SpecialAlarmType==3)
           {
              s_SpecialAlarmType=0;
              s_SewWorkState = 1;   //2022.9.22
           
            } 
        
         } 
        */
      }  
 //     */
     }  
    
    if(s_FallStock==1) 
    {
        if(CheckSignalAction(76)==0)//76信号 缝头落袜  =1 红，自己的平时为红   if ((SewSensInfo[25].cEnable == 0) 
        {
           s_FallStockCount++;
         }  
    
     } 
    if(s_CpuReset!=1)
    {  
           IWDG_ReloadCounter();	//喂狗   
    }
}
/******************************************************************************/
/*            STM32F10x Peripherals Interrupt Handlers                        */
/******************************************************************************/

/**
  * @brief  This function handles TIM2 global interrupt request.
  * @param  None
  * @retval None
  */
void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
	{
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);

		Drv_InterruptTime2_1ms_Process();
	}
}

/*
void TIM3_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
	{
		TIM_ClearITPendingBit(TIM3, TIM_IT_Update);

	}
}
*/

//void USART1_IRQHandler(void)
//{
//
//	if(USART_GetITStatus(USART1,USART_IT_RXNE))
//	{
//
//		USART_ReceiveData(USART1);
//		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
//	}
//}

//void USART2_IRQHandler(void)
//{
//
//	if(USART_GetITStatus(USART2,USART_IT_RXNE)==SET)
//	{
//
//
//		USART_ClearITPendingBit(USART2,USART_IT_RXNE);
//
//	}
//	else if(USART_GetFlagStatus(USART2,USART_IT_ORE)==SET)
//	{
//		USART_ReceiveData(USART2);
//	}
//}

void USART3_IRQHandler(void)
{
	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
	{
		USART_ClearITPendingBit(USART3, USART_IT_RXNE);
	}
}


/*
void EXTI9_5_IRQHandler(void) //2022.6.24
{
  EXTI_ClearITPendingBit(EXTI_Line9);
}
*/
/**
  * @brief  This function handles RTC global interrupt request.
  * @param  None
  * @retval None
  */
void RTC_IRQHandler(void)
{
}


//CAN接收数据中断接收
void USB_LP_CAN1_RX0_IRQHandler(void)
{
	CanRxMsg RxMessage;
	CANRECVINFO CanRecvDataInfo;

	CAN_Receive(CAN1, CAN_FIFO0, &RxMessage);
	CanRecvDataInfo.iID = RxMessage.ExtId;
	CanRecvDataInfo.iMask = RxMessage.IDE;
	CanRecvDataInfo.cLen = RxMessage.DLC;
	memcpy(CanRecvDataInfo.cRecData, RxMessage.Data, CanRecvDataInfo.cLen);
	CAN_Recv_Process(CanRecvDataInfo);

	/*
	int STEP_Adress = 0x0003;
	if ( (STEP_Adress & 0x0007) == 0x0003 )		//board 1
	{
		if ((RxMessage.ExtId == 0xa1) && (RxMessage.IDE == CAN_ID_EXT)	&& (RxMessage.DLC == 8) )	//0x10
		{
			int DJ1STEPdata = (RxMessage.Data[2] & 0x07) * 65536 + RxMessage.Data[1] * 256 + RxMessage.Data[0];
			int DJ1speed = (RxMessage.Data[2] & 0x0f0) >> 4;
			int DJ1ford = (RxMessage.Data[2] & 0x08) >> 3;
			int DJ1Control = RxMessage.Data[3];

			int DJ2STEPdata = (RxMessage.Data[6] & 0x07) * 65536 + RxMessage.Data[5] * 256 + RxMessage.Data[4];
			int DJ2speed = (RxMessage.Data[6] & 0x0f0) >> 4;
			int DJ2ford = (RxMessage.Data[6] & 0x08) >> 3;

			int DJ2Control = RxMessage.Data[7];
		}
	}
	*/

}

void TIM5_IRQHandler()
{
	//查看是否为更新中断
	if (TIM_GetITStatus(TIM5, TIM_IT_Update) != RESET)
	{
		TIM_ClearITPendingBit(TIM5, TIM_IT_Update);

		//当前位置等于目标位置（已到位）停止转动
		if (s_WindCurPos == s_WindTarPos)
		{
			TIM_Cmd(TIM5, DISABLE); //关闭定时器
			TIM_ITConfig(TIM5, TIM_IT_Update, DISABLE); //关闭中断
			s_WindWaitFlag = 1;   //标志着脉冲发送完成
		}
        else
        {
          //如果是正转，每个脉冲，当前位置计数+1
          if (s_WindDirState == 1)   //2023.12.11  0
          {
              s_WindCurPos++; //计数器++
          }
          else
          {
              s_WindCurPos--;
          }        
        }
//2022.9.3      if((s_WindCurPos > 800) || (s_WindCurPos < (-800))) 
       if((s_WindCurPos > 410) || (s_WindCurPos < (-410))) 
      {
        return;
      }
	}
}



/******************************************************************************/
/*                 STM32F10x Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f10x_xx.s).                                            */
/******************************************************************************/

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/



/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/
