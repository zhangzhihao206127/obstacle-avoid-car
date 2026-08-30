#ifndef __SERVO_H
#define __SREVO_H		
//舵机初始化
void Servo_Init(void);
//设置舵机PWM占空比
void Servo_PWM_SetCompare(uint16_t compare);
//设置舵机角度
void Servo_SetAngle(float angle);
#endif
