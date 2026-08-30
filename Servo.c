#include "stm32f10x.h"                  // Device header
//舵机初始化
void Servo_Init(void){
RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA,ENABLE);
RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM2 ,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode =GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin =GPIO_Pin_1;
	GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
  GPIO_Init(GPIOA,&GPIO_InitStruct);
	TIM_InternalClockConfig (TIM2);
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
	TIM_TimeBaseStruct.TIM_ClockDivision =TIM_CKD_DIV1;
	TIM_TimeBaseStruct.TIM_CounterMode =TIM_CounterMode_Up;
	TIM_TimeBaseStruct.TIM_Period =20000-1;
	TIM_TimeBaseStruct.TIM_Prescaler =72-1;
	TIM_TimeBaseStruct.TIM_RepetitionCounter =0;
	TIM_TimeBaseInit (TIM2,&TIM_TimeBaseStruct);
	TIM_OCInitTypeDef TIM_OCInitStruct;
	TIM_OCStructInit(&TIM_OCInitStruct);
	TIM_OCInitStruct.TIM_OCMode =TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OCPolarity =TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState =TIM_OutputState_Enable;
	TIM_OCInitStruct.TIM_Pulse =0;
	TIM_OC2Init (TIM2,&TIM_OCInitStruct);
	TIM_OC2PolarityConfig (TIM2,TIM_OCPreload_Enable);//CCR预加载
	TIM_Cmd (TIM2,ENABLE);
	
}
//设置舵机PWM占空比
void Servo_PWM_SetCompare(uint16_t compare){
TIM_SetCompare2 (TIM2,compare);
}

//设置舵机角度
void Servo_SetAngle(float angle){
	//限定舵机角度范围为0到180°
	angle=(angle>180||angle<0)?0:angle;
	Servo_PWM_SetCompare((uint16_t)(angle/180*2000+500));
}
