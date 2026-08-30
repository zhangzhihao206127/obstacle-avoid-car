#include "stm32f10x.h"                  // Device header
//PWM初始化
void PWM_Init(void){
RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB ,ENABLE);
RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM3,ENABLE);
	//前轮电机 PWM引脚
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode =GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin =GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);	
	//后轮电机 PWM引脚
	GPIO_InitStruct.GPIO_Mode =GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin =GPIO_Pin_1 |GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
//TIM3初始化
	TIM_InternalClockConfig (TIM3);
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
	TIM_TimeBaseStruct.TIM_ClockDivision =TIM_CKD_DIV1;
	TIM_TimeBaseStruct.TIM_CounterMode =TIM_CounterMode_Up;
	TIM_TimeBaseStruct.TIM_Period =100-1;
	TIM_TimeBaseStruct.TIM_Prescaler =36-1;
	TIM_TimeBaseStruct.TIM_RepetitionCounter =0;
	TIM_TimeBaseInit (TIM3,&TIM_TimeBaseStruct);
	TIM_OCInitTypeDef TIM_OCInitStruct;
	TIM_OCStructInit(&TIM_OCInitStruct);
	TIM_OCInitStruct.TIM_OCMode =TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OCPolarity =TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState =TIM_OutputState_Enable;
	TIM_OCInitStruct.TIM_Pulse =0;
	TIM_OC1Init (TIM3,&TIM_OCInitStruct);
	TIM_OC2Init (TIM3,&TIM_OCInitStruct);
	TIM_OC3Init (TIM3,&TIM_OCInitStruct);
	TIM_OC4Init (TIM3,&TIM_OCInitStruct);
	TIM_OC1PolarityConfig (TIM3,TIM_OCPreload_Enable);//开启CCR预加载
	TIM_OC2PolarityConfig (TIM3,TIM_OCPreload_Enable);
	TIM_OC3PolarityConfig (TIM3,TIM_OCPreload_Enable);
	TIM_OC4PolarityConfig (TIM3,TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig (TIM3,ENABLE);//ARR预加载
	TIM_Cmd (TIM3,ENABLE);
}
//设置CCR1 (PA6)
void PWM_SetCompare1(uint16_t compare){
TIM_SetCompare1 (TIM3,compare);
}
//设置CCR2 (PA7)
void PWM_SetCompare2(uint16_t compare){
TIM_SetCompare2 (TIM3,compare);
}
//设置CCR3 (PB0)
void PWM_SetCompare3(uint16_t compare){
TIM_SetCompare3 (TIM3,compare);
}
//设置CCR4 (PB1)
void PWM_SetCompare4(uint16_t compare){
TIM_SetCompare4 (TIM3,compare);
}



