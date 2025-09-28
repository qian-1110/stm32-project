#include "stm32f10x.h"   // Device header
#include "Delay.h"
void key_Init(void)
{
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
    GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;//上拉输入
	//GPIO_InitStructure.GPIO_Pin=GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_1 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	//点亮一：//GPIO_ResetBits(GPIOA,GPIO_Pin_0);
	//关闭一：//GPIO_SetBits(GPIOA,GPIO_Pin_0);
	//点亮二：//GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_RESET);
	//关闭二：//GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_SET);
	

}
uint8_t key_GetNum(void)
{
uint8_t keyNum=0;
if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==0)
{
Delay_ms(20);
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==0)
		Delay_ms(20);
	keyNum=1;
}
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==0)
{
Delay_ms(20);
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==0)
		Delay_ms(20);
	keyNum=2;
}
return keyNum;
}