#include "stm32f10x.h"                  // Device header
#include "Delay1.h"
#include "OLED.h"
//按键初始化
void Key_Init(void){
RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA ,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode =GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin =GPIO_Pin_0;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
}
//获取按键码
uint8_t Key_GetNum(void){
uint8_t KeyNum=0;
	if(GPIO_ReadInputDataBit (GPIOA,GPIO_Pin_0)==RESET){
	Delay_ms(20);
		while(GPIO_ReadInputDataBit (GPIOA,GPIO_Pin_0)==RESET);
	Delay_ms(20);	
		KeyNum=1;	}
			return KeyNum;
}
