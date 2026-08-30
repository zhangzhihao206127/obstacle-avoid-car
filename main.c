#include "stm32f10x.h"                  // Device header
#include "Car.h"
#include "OLED.h"
#include "Delay1.h"
#include "Key.h"
#include "Servo.h"
#include "USC.h"
#include "PWM.h"
extern uint32_t distance;
uint8_t carMode;//小车当前模式
int main(void){
	//先配中断优先级分组
	NVIC_PriorityGroupConfig (NVIC_PriorityGroup_2);
	Car_Init();
	OLED_Init();
	Key_Init();
while(1){
OLED_ShowString(1,1,"Car Mode:");
OLED_ShowString (2,1,"switch:OFF");
	Car_Auto_Cruise();
	OLED_ShowString(1,10,"Cruise");
	
	//小车跟随
	//Car_Auto_Follow();
	//OLED_ShowString(1,10,"Follow");
}
	
}

