#ifndef __USC_H
#define __USC_H		
//超声波初始化
void USC_Init(void);
//启动超声波模块
void USC_Start(void);
//超声波模块 开启完成
void USC_Stop(void);
//舵机就位，超声波开机
void USC_GetDist(uint8_t angle);
extern uint32_t distance;
#endif
