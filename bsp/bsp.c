#include "bsp.h"
#include "includes.h"
#include "stm32f10x_it.h"
#include "stm32f10x_tim.h"
#include "stm32f10x_can.h"
#include "Public.h"
#include "timer.h"
#include "led.h"
#include "SPI3.h"
#include "SPI1.h"
#include "powerstep.h"
#include "iic.h"
#include "fsmc.h"
#include "exti.h"
#include "usart232.h"

#define SPI_Delay  5

extern u32 s_TimingDelay;

static void  BSP_Usart_Init (u32 USART_BaudRate);

void BSP_Timer2_Init(void);
void BSP_Timer3_Init(void);

void BSP_IWDG_Init(void);

void ApplicationInit(void);

//GPIO初始化
void BSP_GPIO_START_init(void);


//#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
//
//PUTCHAR_PROTOTYPE
//{
//	/* Place your implementation of fputc here */
//	/* e.g. write a character to the USART */
//	USART_SendData(USART1, (u8) ch);
//
//	/* Loop until the end of transmission */
//	while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET)
//	{}
//
//	return ch;
//}


#include <LowLevelIOInterface.h>

#pragma module_name = "?__write"

int MyLowLevelPutchar(int x)
{
      /* Place your implementation of fputc here */
	/* e.g. write a character to the USART */
	USART_SendData(USART1, (u8) x);

	/* Loop until the end of transmission */
	while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET)
	{}
     return x;
}

/*
 * If the __write implementation uses internal buffering, uncomment
 * the following line to ensure that we are called with "buffer" as 0
 * (i.e. flush) when the application terminates.
 */

size_t __write(int handle, const unsigned char * buffer, size_t size)
{
  /* Remove the #if #endif pair to enable the implementation */
#if 1

  size_t nChars = 0;

  if (buffer == 0)
  {
    /*
     * This means that we should flush internal buffers.  Since we
     * don't we just return.  (Remember, "handle" == -1 means that all
     * handles should be flushed.)
     */
    return 0;
  }

  /* This template only writes to "standard out" and "standard err",
   * for all other file handles it returns failure. */
  if (handle != _LLIO_STDOUT && handle != _LLIO_STDERR)
  {
    return _LLIO_ERROR;
  }

  for (/* Empty */; size != 0; --size)
  {
    if (MyLowLevelPutchar(*buffer++) < 0)
    {
      return _LLIO_ERROR;
    }

    ++nChars;
  }

  return nChars;

#else

  /* Always return error code when implementation is disabled. */
  return _LLIO_ERROR;

#endif

}

/**********************************************函数定义*****************************************************
* 函数名称: void Printf(const char *fmt, ...)
* 输入参数: const char *fmt, ...
* 返回参数: void
* 功    能: 串口调试打印数据
* 作    者: by wcp
* 日    期: 2015/9/6
************************************************************************************************************/
void Printf (const char *fmt, ...)
{
	va_list args;
	char printbuffer[512] = {0};

	va_start (args, fmt);

	/* For this to work, printbuffer must be larger than
	* anything we ever want to print.
	*/
	vsprintf (printbuffer, fmt, args);
	va_end (args);

	/* Print the string */
	PRINTF (printbuffer);
}


// 1ms延时
void BSP_TimeDelay(u32 nTime)
{
	s_TimingDelay = nTime;
	while (s_TimingDelay != 0);
}

//系统外设初始化配置
void BSP_SystemOpen(void)
{
	//All_Tim_init();      //所用到的定时器的初始化
	//delay_init();

	//看门狗初始化
	//BSP_IWDG_Init();

	BSP_GPIO_START_init();
	BSP_Usart_Init(115200);
	BSP_Timer2_Init();
	CANSet_Init();

	LED_Init();
	SPI3_GPIO_Init();
	spi1_Init();
	spi2_Init();            //两路电机SPI通信的初始化
	Poverstep01_1_Init();    
	Powerstep01_2_Init();
	IIC_GPIO_Init();        //模拟IIC初始化

	FSMC_SRAM_GPIO_Init();
	FSMC_SRAM_Init();    //数据总线初始化
	EncRst_GPIO_Init();  //编码器复位引脚初始化

	usart232_Init(115200);

	TIM5_Init(2500, 71);
//2024.9.22     Exti_Init();


	//TIM4_Init(65535, 71); //2022.03.03
	//TIM8_Init();

	//StepMotor_Enable();   //2022.03.03
	//  glovemotor_Init();   //powerstep芯片初始化
}

//看门狗初始化
void BSP_IWDG_Init(void)
{
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);//关闭WDG_PR和IWDG_RLR的写保护
	IWDG_SetReload(0xfff);//设置重装载值0x0fff
	IWDG_SetPrescaler(IWDG_Prescaler_32);//设置预分频32
	//IWDG_ReloadCounter();//喂狗
	//IWDG_Enable();//使能看门狗
}

//看门狗初始化
void BSP_IWDG_Init_S(u8 cDelays)
{
	u16 iTemp;

	iTemp = (cDelays * 1000 * 10) / 64;

	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);//关闭WDG_PR和IWDG_RLR的写保护
	IWDG_SetReload(iTemp);//设置重装载值0x0fff
	IWDG_SetPrescaler(IWDG_Prescaler_256);//设置预分频32
	IWDG_ReloadCounter();//喂狗
	IWDG_Enable();//使能看门狗

}

//看门狗重启
void IWDG_Sys_Reset(void)
{
	u16 iTemp;

	iTemp = (1 * 1000 * 10) / 64;

	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);//关闭WDG_PR和IWDG_RLR的写保护
	IWDG_SetReload(iTemp);//设置重装载值0x0fff
	IWDG_SetPrescaler(IWDG_Prescaler_256);//设置预分频32
	IWDG_ReloadCounter();//喂狗
	IWDG_Enable();//使能看门狗
	while (1);
}

//看门狗重启
void IWDG_Sys_Reset_Secend(u8 cDelays)
{
	u16 iTemp;

	iTemp = cDelays; // (cDelays * 1000 * 10) / 64;

	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);//关闭WDG_PR和IWDG_RLR的写保护
	IWDG_SetReload(iTemp);//设置重装载值0x0fff
	IWDG_SetPrescaler(IWDG_Prescaler_256);//设置预分频32
	IWDG_ReloadCounter();//喂狗
	IWDG_Enable();//使能看门狗
}

//定时器2初始化
void BSP_Timer2_Init(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	NVIC_InitTypeDef NVIC_InitStructure;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

	//NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn; //选择TIM2中断

	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;//

	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0; //

	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//使能

	NVIC_Init(&NVIC_InitStructure);
	TIM_TimeBaseInitStruct.TIM_Period = 7200;//0xFFFF;
	TIM_TimeBaseInitStruct.TIM_Prescaler = 99;//10ms 计数
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);        // Time base configuration
	TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE); //开启计数中断

	TIM_Cmd(TIM2, ENABLE);
}

//定时器3初始化
void BSP_Timer3_Init(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

	//NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn; //选择TIM2中断

	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;//

	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2; //

	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//使能

	NVIC_Init(&NVIC_InitStructure);
	//  TIM2 Configuration:向上计数中断:
	/* Time base configuration */
	TIM_TimeBaseInitStruct.TIM_Period = 7200;
	TIM_TimeBaseInitStruct.TIM_Prescaler = 19;//1 MS
	TIM_TimeBaseInitStruct.TIM_ClockDivision = 0;
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;

	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStruct);
	TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE); //开启计数中断
	/* TIM2 enable counter */
	TIM_Cmd(TIM3, ENABLE);//开启时钟
}

//GPIO初始化
void BSP_GPIO_START_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB
	                       | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD
	                       | RCC_APB2Periph_GPIOE | RCC_APB2Periph_GPIOF
	                       | RCC_APB2Periph_GPIOG, ENABLE);

	//20230130 此处初始化GPIO影响CAN总线
	GPIO_DeInit(GPIOA);
	/*
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	*/

	GPIO_DeInit(GPIOB);
	/*
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	*/

	GPIO_DeInit(GPIOC);
	/*
	GPIO_SetBits(GPIOC, GPIO_Pin_8 | GPIO_Pin_9);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	*/

	GPIO_DeInit(GPIOD);
	/*
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	*/

	GPIO_DeInit(GPIOE);
	/*
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOE, &GPIO_InitStructure);
	*/

	GPIO_DeInit(GPIOF);
	/*
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOF, &GPIO_InitStructure);
	*/

	GPIO_DeInit(GPIOG);
	/*
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOG, &GPIO_InitStructure);
	*/

	//2020.6.27
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_8 | GPIO_Pin_10 | GPIO_Pin_11 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	//复位&ENABLE
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	//故障
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	//灯1
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	//灯2
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_SetBits(GPIOB, GPIO_Pin_12);
	GPIO_SetBits(GPIOA, GPIO_Pin_15);
    
    //CAN通讯指示灯
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOE, &GPIO_InitStructure);

	//输出为0，复位结束
	GPIO_ResetBits(GPIOB, GPIO_Pin_4 | GPIO_Pin_5);
	//  GPIO_SetBits(GPIOB,GPIO_Pin_4|GPIO_Pin_5);

	GPIO_ResetBits(GPIOB, GPIO_Pin_12);
	GPIO_ResetBits(GPIOA, GPIO_Pin_15);

	GPIO_SetBits(GPIOB, GPIO_Pin_12);
	GPIO_SetBits(GPIOA, GPIO_Pin_15);
	//输出控制
	GPIO_SetBits(GPIOB, GPIO_Pin_8);

	GPIO_SetBits(GPIOA, GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7);
	GPIO_SetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_10 | GPIO_Pin_11);

	GPIO_ResetBits(GPIOA, GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7);
	GPIO_ResetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2  | GPIO_Pin_10 | GPIO_Pin_11);

	GPIO_SetBits(GPIOA, GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7);
	GPIO_SetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_10 | GPIO_Pin_11);

	GPIO_SetBits(GPIOB, GPIO_Pin_8);

	//2022.8.12  复位电机芯片
	GPIO_ResetBits(GPIOC, Powerstep01_1_Reset_PIN);
	GPIO_ResetBits(GPIOD, Powerstep01_2_Reset_PIN);

}

/**********************************************************************************************************
*                                             BSP_Usart_Init (u32 USART_BaudRate)
*
* Description : Initialize the I/O for the Usart 串口初始化
*
* Argument(s) : USART_BaudRate. 9600 19200 38400 115200
*
* Return(s)   : none.
*
* Caller(s)   : BSP_Init().
*
* Note(s)     : none.
**********************************************************************************************************/
static void  BSP_Usart_Init (u32 USART_BaudRate)
{

	GPIO_InitTypeDef        GPIO_InitStructure;
	USART_InitTypeDef       USART_InitStructure;
	NVIC_InitTypeDef        NVIC_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_AFIO, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_PinRemapConfig(GPIO_PartialRemap_USART3, ENABLE);
	/* Configure USARTx_Tx as alternate function push-pull */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/* Configure USARTx_Rx as input floating */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	//GPIO_SetBits(GPIOA, GPIO_Pin_10);

	USART_InitStructure.USART_BaudRate            = USART_BaudRate;
	USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits            = USART_StopBits_1;
	USART_InitStructure.USART_Parity              = USART_Parity_No ;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;

	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	USART_Init(USART1, &USART_InitStructure);
	USART_Cmd(USART1, ENABLE);

	/* Enable the USARTx Interrupt */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 4;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 4;   //2022.9.15      0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

void BSP_Digitron_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	/*  1628-SDA  PB6   1628-SCK PB7 enable */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	/*  1628-STB  PD2*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
	/* Configure  in output pushpull mode */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	/* Configure  in output pushpull mode */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
}


/*外部中断配置*/
void BSP_PULSE_EXTI_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	NVIC_InitTypeDef NVIC_InitStructure;
	EXTI_InitTypeDef EXTI_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOC, &GPIO_InitStructure);

	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource6);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource7);
	EXTI_InitStructure.EXTI_Line = EXTI_Line6;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);
	EXTI_InitStructure.EXTI_Line = EXTI_Line7;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);

	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 4;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	//EXTI_GenerateSWInterrupt(EXTI_Line6);
	//EXTI_GenerateSWInterrupt(EXTI_Line7);
	EXTI_ClearITPendingBit(EXTI_Line6);        //清外部线路9中?
	EXTI_ClearITPendingBit(EXTI_Line7);
}


/**
  * @brief  Configures the NVIC and Vector Table base address.
  * @param  None
  * @retval None
  */
void NVIC_Configuration(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;

	/* Enable CANx RX0 interrupt IRQ channel */

	NVIC_InitStructure.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

//CAN 配置初始化
void CAN_SetUp (void)
{
	CAN_InitTypeDef        CAN_InitStructure;
	CAN_FilterInitTypeDef  CAN_FilterInitStructure;

	/* CAN register init */
	CAN_DeInit(CAN1);     //将参数修改为初始值

	CAN_StructInit(&CAN_InitStructure);  //将初始值填入

	/* CAN cell init */
	CAN_InitStructure.CAN_TTCM = DISABLE;  //时间触发模式
	CAN_InitStructure.CAN_ABOM = DISABLE;  //自动离线
	CAN_InitStructure.CAN_AWUM = DISABLE;  //自动唤醒
	CAN_InitStructure.CAN_NART = ENABLE;  //DISABLE;   //DIS自动发送重传允许，   *****
	CAN_InitStructure.CAN_RFLM = DISABLE; //接收溢出覆盖最后一个数据
	CAN_InitStructure.CAN_TXFP = ENABLE; //DISABLE;   //发送优先级有报文标示符决定（另位顺序）
	CAN_InitStructure.CAN_Mode = CAN_Mode_Normal; //CAN_Mode_LoopBack;   //can 模式  CAN_Mode_Normal


	CAN_InitStructure.CAN_SJW = CAN_SJW_1tq; //36M

	/* Baudrate = 500 Kbps */
	/*
	CAN_InitStructure.CAN_BS1=CAN_BS1_6tq; // 6  7
	CAN_InitStructure.CAN_BS2=CAN_BS2_1tq;//  5   2
	CAN_InitStructure.CAN_Prescaler=9;// 3
	CAN_Init(CANx, &CAN_InitStructure);
	*/
	/* Baudrate = 1000 Kbps */     //36/3/(3+8+1) 2017.7.16
	CAN_InitStructure.CAN_BS1 = CAN_BS1_8tq; // 6  7
	CAN_InitStructure.CAN_BS2 = CAN_BS2_3tq; //  5   2
	CAN_InitStructure.CAN_Prescaler = 3; // 3
	CAN_Init(CAN1, &CAN_InitStructure);

	//  */
	/* Baudrate = 375 Kbps */
	/*
	CAN_InitStructure.CAN_BS1=CAN_BS1_2tq;
	CAN_InitStructure.CAN_BS2=CAN_BS2_3tq;
	CAN_InitStructure.CAN_Prescaler=11;
	CAN_Init(CANx, &CAN_InitStructure);
	*/
	/* CAN filter init */

	CAN_FilterInitStructure.CAN_FilterNumber = 1;

	//不进行过滤id操作
	CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;
	CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;
	CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0800; //2022.1.3
	CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000 << 3;
	CAN_FilterInitStructure.CAN_FilterIdLow |= 0x04;
	CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0xf800; //2021.1.3
	CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000 << 3;
	CAN_FilterInitStructure.CAN_FilterMaskIdLow |= 0x04;

	//  //id过滤操作
	//  CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdList; ////CAN_FilterMode_IdMask;//CAN_FilterMode_IdList;              //CAN_FilterMode_IdMask;
	//  CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;
	//  CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
	//  CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000 << 3;
	//  CAN_FilterInitStructure.CAN_FilterIdLow |= 0x04;
	//  CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
	//  CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000 << 3;
	//  CAN_FilterInitStructure.CAN_FilterMaskIdLow |= 0X04;


	//  STEP_Adress = 0x0003;
	//  if ( (STEP_Adress & 0x0007) == 0x0003 )     //board 1
	//  {
	//      CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
	//      CAN_FilterInitStructure.CAN_FilterIdLow = 0x00A1 << 3;
	//      CAN_FilterInitStructure.CAN_FilterIdLow |= 0x04;
	//      CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
	//      CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x00A2 << 3; //
	//      CAN_FilterInitStructure.CAN_FilterMaskIdLow |= 0X04;
	//  }
	//  else if ( (STEP_Adress & 0x0007) == 0x0002 )        //board 2
	//  {
	//      CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
	//      CAN_FilterInitStructure.CAN_FilterIdLow = 0x00B1 << 3;
	//      CAN_FilterInitStructure.CAN_FilterIdLow |= 0x04;
	//      CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
	//      CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x00B2 << 3; //
	//      CAN_FilterInitStructure.CAN_FilterMaskIdLow |= 0X04;
	//  }
	//  else if ( (STEP_Adress & 0x0007) == 0x0001 )        //board 3
	//  {
	//      CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
	//      CAN_FilterInitStructure.CAN_FilterIdLow = 0x00C1 << 3;
	//      CAN_FilterInitStructure.CAN_FilterIdLow |= 0x04;
	//      CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
	//      CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x00C2 << 3; //
	//      CAN_FilterInitStructure.CAN_FilterMaskIdLow |= 0X04;
	//  }
	//  else if ( (STEP_Adress & 0x0007) == 0x0000 )        //board 4
	//  {
	//      CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
	//      CAN_FilterInitStructure.CAN_FilterIdLow = 0x00D1 << 3;
	//      CAN_FilterInitStructure.CAN_FilterIdLow |= 0x04;
	//      CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
	//      CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x00D2 << 3; //
	//      CAN_FilterInitStructure.CAN_FilterMaskIdLow |= 0X04;
	//  }


	CAN_FilterInitStructure.CAN_FilterFIFOAssignment = CAN_FIFO0;
	CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
	CAN_FilterInit(&CAN_FilterInitStructure);

	/* CAN FIFO0 message pending interrupt enable */
	// 2022.7.12 CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);


}

void SRAM_Init(void)
{
	//FSMC_NORSRAMInitTypeDef  FSMC_NORSRAMInitStructure;
	//FSMC_NORSRAMTimingInitTypeDef  p;
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOG | RCC_APB2Periph_GPIOE |
	                       RCC_APB2Periph_GPIOF, ENABLE);

	//MCO  pll/2  36M  2014.8.19
	//  GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_8;
	//
	//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//  GPIO_Init(GPIOA, &GPIO_InitStructure);


	//     RCC->CFGR &= (uint32_t)((uint32_t)~(RCC_CFGR_MCO));
	//     RCC->CFGR |= (uint32_t)RCC_CFGR_MCO_PLL;

	//   RCC->CFGR |= (uint32_t)RCC_CFGR_MCO_SYSCLK;
	//=============================================================
	//CAN
	/* Configure CAN pin: RX */

	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/* Configure CAN pin: TX */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}

//Can 设置初始
void CANSet_Init(void)
{
	// RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);

	/* Configure FSMC Bank1 NOR/SRAM3 */
	SRAM_Init();
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);
	/* NVIC Configuration */ //can 中断设置
	NVIC_Configuration();
	CAN_SetUp();
}

