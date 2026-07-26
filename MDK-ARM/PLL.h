#ifndef _PLL_H_
#define _PLL_H_

#include "stm32g4xx_hal.h"

//SOGI二阶广义积分器
typedef struct
{
    float k;            //增益系数
    float wo;           //角速度
    float ts;           //周期时间	
	
    float alpha;        //alhfa轴分量
    float beta;         //beta轴分量


    float d;
    float q;
    float w1;           //角速度
    float theta;        //角度
		float f;						//频率

/***********PLL_PI控制环参数*************/
    float kp;
    float ki;
    float err;
    float last_err;
    float adjust;
}SOGI;

void SOGI_Init(SOGI*sogi,float Frequency,float k,float sogi_t);
void SOGI_Update(SOGI *sogi,float input);
void PLL_Update(SOGI *sogi);
void SOGI_Frequency_Update(SOGI *sogi);

extern SOGI sogi_U1;
extern SOGI sogi_I1;
extern SOGI sogi_B;
extern SOGI sogi_U2;
extern SOGI sogi_I2;




#endif
