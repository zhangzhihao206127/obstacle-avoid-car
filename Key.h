#ifndef __KEY_H
#define __KEY_H
#include "stm32f10x.h"                  // Device header
//按键初始化
void Key_Init(void);
//获取按键码
uint8_t Key_GetNum(void);
#endif
