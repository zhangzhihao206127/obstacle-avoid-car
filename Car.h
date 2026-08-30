#ifndef __CAR_H
#define __CAR_H		
//小车初始化
void Car_Init(void);
//设置小车左前轮的速度
void Car_SetLeftFrontSpeed(int16_t Speed);
//设置小车右前轮的速度
void Car_SetRightFrontSpeed(int16_t Speed);
//设置小车左后轮的速度
void Car_SetLeftBehindSpeed(int16_t Speed);
//设置小车右后轮的速度
void Car_SetRightBehindSpeed(int16_t Speed);
//小车停止
void Car_Stop(void);
//小车前进指定指定时间
//speed表示前进的速度 time 表示前进时间 如果传入0，则一直前进
void Car_Run(uint8_t speed,uint16_t time);
//小车后退指定指定时间
void Car_Reverse(int8_t speed,uint16_t time);
//小车左拐 (左轮慢，右轮快)
void Car_Turn_Left(int8_t speed,uint16_t time);
//小车右拐
void Car_Turn_Right(int8_t speed,uint16_t time);
//小车从左边调头
void Car_Turn_Left_Round(int8_t speed,uint16_t time);
//小车从右边调头
void Car_Turn_Right_Round(int8_t speed,uint16_t time);
//小车避障巡航
void Car_Auto_Cruise(void);
//小车跟随模式
void Car_Auto_Follow(void);
#endif
