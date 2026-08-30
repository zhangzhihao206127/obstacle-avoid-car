#ifndef __PWM_H
#define __PWM_H		
//PWM初始化
void PWM_Init(void);
//设置CCR1 (PA6)
void PWM_SetCompare1(uint16_t compare);
//设置CCR2 (PA7)
void PWM_SetCompare2(uint16_t compare);
//设置CCR3 (PB0)
void PWM_SetCompare3(uint16_t compare);
//设置CCR4 (PB1)
void PWM_SetCompare4(uint16_t compare);
#endif  

