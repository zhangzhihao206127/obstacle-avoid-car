#include "stm32f10x.h"                  // Device header
#include "Delay1.h"
#include "Servo.h"
#define RCC_TIM RCC_APB1Periph_TIM4 
#define RCC_GPIO RCC_APB2Periph_GPIOA 
#define TIM TIM4
#define TIM_CHANNEL TIM4_IRQn //宏定义TIM4的中断通道
#define USC_GPIO_PORT GPIOA
#define USC_TRIG_PIN  GPIO_Pin_3
#define USC_ECHO_PIN  GPIO_Pin_2
#define EXTI_CHANNEL EXTI2_IRQn //宏定义EXTI2的外部中断通道
#define EXTI_LINE  EXTI_Line2   //宏定义外部中断线
#define GPIO_PINSOURCE GPIO_PinSource2 //宏定义外部中断映射的引脚源
#define GPIO_PORTSOURCE GPIO_PortSourceGPIOA //宏定义外部中断映射的端口源
uint8_t flag=0;//用于记录中断信号是上升沿还是下降沿
uint32_t number=0;//用于记录定时器中断的次数
uint32_t times; //记录回声信号持续的时间us
uint32_t distance;//保存测量计算的障碍物距离
//超声波初始化
void USC_Init(void){
RCC_APB2PeriphClockCmd (RCC_GPIO|RCC_APB2Periph_AFIO ,ENABLE);
RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM4,ENABLE);
	//Trig 的GPIO初始化
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode =GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin =USC_TRIG_PIN;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz ;
	GPIO_Init (USC_GPIO_PORT,&GPIO_InitStruct);
	//ECHO 的GPIO初始化
	GPIO_InitStruct.GPIO_Mode =GPIO_Mode_IN_FLOATING;
	GPIO_InitStruct.GPIO_Pin =USC_ECHO_PIN;
	GPIO_Init(USC_GPIO_PORT,&GPIO_InitStruct);
	//AFIO 映射中断引脚
	GPIO_EXTILineConfig (GPIO_PORTSOURCE,GPIO_PINSOURCE);
	//EXTI中断配置
	EXTI_InitTypeDef EXTI_InitStruct;
	EXTI_InitStruct.EXTI_Line =EXTI_LINE;
	EXTI_InitStruct.EXTI_LineCmd =ENABLE;
  EXTI_InitStruct.EXTI_Mode =EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger =EXTI_Trigger_Rising_Falling;//上升下降沿都触发中断
	EXTI_Init(&EXTI_InitStruct);
	//配置外部中断的NVIC
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel=EXTI_CHANNEL;//指定中断通道
  NVIC_InitStruct.NVIC_IRQChannelCmd =ENABLE ;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority =2;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =2;
	NVIC_Init(&NVIC_InitStruct);
	//配置定时器
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
	TIM_TimeBaseStruct.TIM_ClockDivision =TIM_CKD_DIV1;
	TIM_TimeBaseStruct.TIM_CounterMode =TIM_CounterMode_Up;
	TIM_TimeBaseStruct.TIM_Period =10-1;
	TIM_TimeBaseStruct.TIM_Prescaler =72-1;
	TIM_TimeBaseStruct.TIM_RepetitionCounter =0;
	TIM_TimeBaseInit (TIM4,&TIM_TimeBaseStruct);
	TIM_ITConfig (TIM,TIM_IT_Update ,ENABLE);//使能TIM4的Update中断
	//配置定时器内部中断的NVIC
	NVIC_InitTypeDef NVIC_InitStruct2;
	NVIC_InitStruct2.NVIC_IRQChannel =TIM_CHANNEL;
	NVIC_InitStruct2.NVIC_IRQChannelCmd =ENABLE;
	NVIC_InitStruct2.NVIC_IRQChannelPreemptionPriority =1;
	NVIC_InitStruct2.NVIC_IRQChannelSubPriority =1;
	NVIC_Init (&NVIC_InitStruct2);
}
//启动超声波模块
void USC_Start(void){
GPIO_SetBits (USC_GPIO_PORT,USC_TRIG_PIN);
}
//超声波模块 开启完成
void USC_Stop(void){
GPIO_ResetBits (USC_GPIO_PORT,USC_TRIG_PIN);
}
//舵机就位，超声波开机
void USC_GetDist(uint8_t angle){//定义指定角度的测距
	Servo_SetAngle(angle);//先旋转到指定角度
	Delay_ms (200);//等待舵机就位
USC_Start();
	Delay_us(15);
	USC_Stop();
	Delay_ms (100);//等待本次测距完成	
}
//定时器中断的中断相应函数
void TIM4_IRQHandler(void){
if(TIM_GetITStatus (TIM,TIM_FLAG_Update)==SET){//是否是TIM4的Update中断
number++;//累计中断次数  10微秒 中断1次
	TIM_ClearITPendingBit (TIM,TIM_FLAG_Update);//清除中断标记位
}
}
//外部中断的中断响应函数 超声波的ECHO引脚在每次上升沿 下降沿 触发
void EXTI2_IRQHandler(void){
if(EXTI_GetITStatus (EXTI_LINE)==SET){
	if(GPIO_ReadInputDataBit (GPIOA,USC_ECHO_PIN)==SET){//读取A2引脚上的电压，如果高，说明发波完成
		number =0;times =0;
		TIM_SetCounter (TIM,0);//TIM4的CNT清0
		TIM_Cmd (TIM,ENABLE);//TIM4开始计时
}else{//收波完成
	TIM_Cmd (TIM,DISABLE);//TIM4停止计时
	times =number *10;//微妙
	distance=times /58;//得到单程距离 cm
}
	EXTI_ClearITPendingBit (EXTI_LINE);//清除中断标记位
}
}
