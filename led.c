#include "stm32f10x.h"                // Device header

void led_Init(void)//初始化
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	//GPIO_InitStructure.GPIO_Pin=GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_1 | GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	//点亮一：//GPIO_ResetBits(GPIOA,GPIO_Pin_0);
	//关闭一：//GPIO_SetBits(GPIOA,GPIO_Pin_0);
	//点亮二：//GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_RESET);
	//关闭二：//GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_SET);
	
	GPIO_SetBits(GPIOA,GPIO_Pin_1 | GPIO_Pin_2);
	
	
}
void led1_ON(void)
{
GPIO_ResetBits(GPIOA,GPIO_Pin_1);

}
void led1_OFF(void)
{
GPIO_SetBits(GPIOA,GPIO_Pin_1);

}
void led1_Turn(void)
{
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)==0)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_1);
	}
	else
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_1);
	}
}
void led2_Turn(void)
{
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)==0)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_2);
	}
	else
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_2);
	}
}
void led2_ON(void)
{
GPIO_ResetBits(GPIOA,GPIO_Pin_2);

}
void led2_OFF(void)
{
GPIO_SetBits(GPIOA,GPIO_Pin_2);

}