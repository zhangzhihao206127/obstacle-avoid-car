#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "Delay1.h"
#include "Key.h"
#include "PWM.h"
#include "Servo.h"
#include "USC.h"
#define LENGTH 20 //自定义障碍物距离
uint8_t carState; //小车启停标志 1：正在运行 0：正在停止
uint32_t maxDist=0; //最大障碍物距离（前 左 右）
extern uint32_t distance;//引入其他文件中定义的distance全局变量
//小车初始化
void Car_Init(void){
//控制电机的引脚初始化
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode =GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin =GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_10|GPIO_Pin_11;
	GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz ;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	GPIO_InitStruct.GPIO_Mode =GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin =GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz ;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	PWM_Init();
	//舵机初始化
  Servo_Init();
	//超声波初始化
  USC_Init();
}
//设置小车左前轮的速度
void Car_SetLeftFrontSpeed(int16_t Speed){
if(Speed>=0){//正转
GPIO_SetBits (GPIOB,GPIO_Pin_13);
GPIO_ResetBits (GPIOB,GPIO_Pin_12);	
	PWM_SetCompare1(Speed);
}else{
GPIO_SetBits (GPIOB,GPIO_Pin_12);
GPIO_ResetBits (GPIOB,GPIO_Pin_13);	
	PWM_SetCompare1(-Speed);
}
}
//设置小车右前轮的速度
void Car_SetRightFrontSpeed(int16_t Speed){
if(Speed>=0){//正转
GPIO_SetBits (GPIOB,GPIO_Pin_15);
GPIO_ResetBits (GPIOB,GPIO_Pin_14);	
	PWM_SetCompare2(Speed);
}else{
GPIO_SetBits (GPIOB,GPIO_Pin_14);
GPIO_ResetBits (GPIOB,GPIO_Pin_15);	
	PWM_SetCompare2(-Speed);
}
}
//设置小车左后轮的速度
void Car_SetLeftBehindSpeed(int16_t Speed){
if(Speed>=0){//正转
GPIO_SetBits (GPIOA,GPIO_Pin_9);
GPIO_ResetBits (GPIOA,GPIO_Pin_8);	
	PWM_SetCompare3(Speed);
}else{
GPIO_SetBits (GPIOA,GPIO_Pin_8);
GPIO_ResetBits (GPIOA,GPIO_Pin_9);	
	PWM_SetCompare3(-Speed);
}
}
//设置小车右后轮的速度
void Car_SetRightBehindSpeed(int16_t Speed){
if(Speed>=0){//正转
GPIO_SetBits (GPIOA,GPIO_Pin_11);
GPIO_ResetBits (GPIOA,GPIO_Pin_10);	
	PWM_SetCompare4(Speed);
}else{
GPIO_SetBits (GPIOA,GPIO_Pin_10);
GPIO_ResetBits (GPIOA,GPIO_Pin_11);	
	PWM_SetCompare4(-Speed);
}
}
//小车停止
void Car_Stop(void){
Car_SetLeftFrontSpeed(0);
Car_SetRightFrontSpeed(0);
Car_SetLeftBehindSpeed(0);
Car_SetRightBehindSpeed(0);
}
//小车前进指定指定时间
//speed表示前进的速度 time 表示前进时间 如果传入0，则一直前进
void Car_Run(uint8_t speed,uint16_t time){
Car_SetLeftFrontSpeed(speed);
Car_SetRightFrontSpeed(speed);
Car_SetLeftBehindSpeed(speed);
Car_SetRightBehindSpeed(speed);
	if(time){
	Delay_ms (time);
	Car_Stop();	
	}
}
//小车后退指定指定时间
void Car_Reverse(int8_t speed,uint16_t time){
Car_SetLeftFrontSpeed(-speed);
Car_SetRightFrontSpeed(-speed);
Car_SetLeftBehindSpeed(-speed);
Car_SetRightBehindSpeed(-speed);
	if(time){
	Delay_ms (time);
	Car_Stop();	
	}
}
//小车左拐 (左轮慢，右轮快)
void Car_Turn_Left(int8_t speed,uint16_t time){
Car_SetLeftFrontSpeed(-speed);
Car_SetRightFrontSpeed(speed);
Car_SetLeftBehindSpeed(-speed);
Car_SetRightBehindSpeed(speed);
	if(time){
	Delay_ms (time);
	Car_Stop();	
}
}
//小车右拐
void Car_Turn_Right(int8_t speed,uint16_t time){
Car_SetLeftFrontSpeed(speed);
Car_SetRightFrontSpeed(-speed);
Car_SetLeftBehindSpeed(speed);
Car_SetRightBehindSpeed(speed);
	if(time){
	Delay_ms (time);
	Car_Stop();	
}
}
//小车从左边调头
void Car_Turn_Left_Round(int8_t speed,uint16_t time){
Car_SetLeftFrontSpeed(-speed);
Car_SetRightFrontSpeed(speed);
Car_SetLeftBehindSpeed(-speed);
Car_SetRightBehindSpeed(speed);
	if(time){
	Delay_ms (time);
	Car_Stop();	
}
}
//小车从右边调头
void Car_Turn_Right_Round(int8_t speed,uint16_t time){
Car_SetLeftFrontSpeed(speed);
Car_SetRightFrontSpeed(-speed);
Car_SetLeftBehindSpeed(speed);
Car_SetRightBehindSpeed(-speed);
	if(time){
	Delay_ms (time);
	Car_Stop();	
}
}
//小车避障巡航
void Car_Auto_Cruise(void){
int32_t frontDist=0,leftDist=0,rightDist=0;//前 左 右 障碍物距离变量
	uint8_t keyNum=0;
	while(1){
		OLED_ShowNum(2,14,keyNum,2);
		OLED_ShowNum(2,12,carState,1);

	keyNum =Key_GetNum ();//获取按键码
				
		if(keyNum==1){
			carState =(carState==0?1:0);//切换启停状态
		}//判断当前 小车状态并更新
		if(carState ==0){//停止
			OLED_ShowString(2,8,"OFF");
			OLED_ShowString(3,1,"        ");//清空第3行
			OLED_ShowString(4,1,"        ");//清空第4行
		Car_Stop();
			Servo_SetAngle(90);//舵机回正
			break;
		}  
		//运行
		OLED_ShowString (2,8,"   ");
		OLED_ShowString (2,8,"ON");
		OLED_ShowString (3,1,"F:");//展示前方距离
		OLED_ShowString (4,1,"L:0000,R:0000");//展示左右距离
		//1先测量前方障碍物距离
		   USC_GetDist(90);//先转动舵机到正前方
		frontDist=distance;//获得前方距离
		OLED_ShowNum(3,3,frontDist,3);
		//判断前方距离是否在控制范围内
		if(frontDist<=LENGTH){//前方有障碍物，避障
			Car_Stop();//先停车
			Delay_ms (500);//等待停车
		   USC_GetDist(180);//转动舵机到左方
			Delay_ms (500);//等待舵机转动
				leftDist=distance;//获得左方距离
			OLED_ShowNum(4,3,leftDist,4);//展示左边距离
			Delay_ms (500);
			
			  USC_GetDist(0);//转动舵机到右方
			Delay_ms (500);//等待舵机转动
			rightDist=distance;//获得右方距离
			OLED_ShowNum(4,10,rightDist,4);//展示右边距离
			Delay_ms (400);
			maxDist =((leftDist>frontDist)?leftDist:frontDist)>rightDist?((leftDist>frontDist)?leftDist:frontDist):rightDist;
		 Delay_ms (400);//等待数据稳定
			Servo_SetAngle(90);//舵机回正
			
			//不管左右拐 还是掉头 先倒一把
		Car_Reverse(50,800);//后退1秒中
		
		
			Delay_ms (600);//等待后退完成
			OLED_ShowChar(2,15,'Y');
			if(maxDist ==leftDist){
			Car_Turn_Left(45,1400);//左转
			}else if(maxDist ==rightDist){
			Car_Turn_Right(45,1400);//右转
			}else{
			Car_Turn_Right_Round(60,1700);//调头
			}
		}else{//不需要避障，正常前进
			Car_Run(45,0);//为了防止堵转电流烧毁电机，转速不宜过大
		}
	}
}

//小车跟随模式
void Car_Auto_Follow(void){
uint8_t keyNum=0;
	while(1){
	keyNum =Key_GetNum ();
		if(keyNum==1){
			carState =(carState==0?1:0);//切换启停状态
		}
		if(carState==0){
		OLED_ShowString(2,8,"OFF");
			Car_Stop();
			Delay_ms(1000);
			OLED_ShowString(3,1,"dist:000cm");
			break;
		}else{
		OLED_ShowString(2,8,"ON");
			USC_GetDist(90);
			OLED_ShowString (3,1,"dist:   cm");
			OLED_ShowNum(3,6,distance,4);
			if(distance>70 || distance <=15){
				Car_Stop();//距离过远过近就不要很
			}else{
			Car_Run(45,0);
			}
		}
	}

}
