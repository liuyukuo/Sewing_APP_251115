#include "led.h"
#include "stm32f10x.h"
#include "fsmc.h"


void LED_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE|RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_11;                     //L5
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;          
    GPIO_Init(GPIOF,&GPIO_InitStructure);
    GPIO_ResetBits(GPIOE,GPIO_Pin_11);

	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_4|GPIO_Pin_5;					   //L1-L2
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;		   
        GPIO_Init(GPIOC,&GPIO_InitStructure);
	GPIO_SetBits(GPIOC,GPIO_Pin_4);
	GPIO_SetBits(GPIOC,GPIO_Pin_5);

	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;					   //L3-L4
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;		   
        GPIO_Init(GPIOB,&GPIO_InitStructure);
	GPIO_SetBits(GPIOB,GPIO_Pin_0);
	GPIO_ResetBits(GPIOB,GPIO_Pin_1);
}

//±³¾°µÆÁÁ¶Èµ÷½Ú
void BackLedLevel(LEDDEGREE Degree)
{
	fsmc_sram_test_write(Degree,LedLevelAddr);
}



