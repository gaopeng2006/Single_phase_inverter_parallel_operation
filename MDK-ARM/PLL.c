#include "stm32g4xx_hal.h"
#include "PLL.h"
#include "arm_math.h"
#include <math.h>

SOGI sogi_U1;
SOGI sogi_I1;
SOGI sogi_B;
SOGI sogi_U2;
SOGI sogi_I2;


//**************************************SOGI二阶广义积分器初始化**********************//
void SOGI_Init(SOGI*sogi,float Frequency,float k,float sogi_t)
{
	sogi->k = k;
	sogi->wo = 2.0f * 3.141592f * Frequency;
	sogi->ts = sogi_t;
	
	sogi->alpha = 0.0f;
	sogi->beta = 0.0f;
	
	sogi->w1 = 2.0f * 3.141592f * Frequency;
	sogi->theta = 0.0f;
	sogi->f = Frequency;
	sogi->d = 0.0f;
	sogi->q = 0.0f;
	
	sogi->kp = 0.8f;
	sogi->ki = 100.0f;
	sogi->err = 0.0f;
	sogi->last_err = 0.0f;
	sogi->adjust = 0.0f;
	
}

void SOGI_Update(SOGI *sogi,float input)
{
	//前向欧拉法
		//α[n] = α[n-1] + [k*(v_in - α[n-1]) - β[n-1]]*ω0*Ts
		//β[n] = β[n-1] + ω0*α[n]·Ts

    sogi->alpha = sogi->alpha + ((input - sogi->alpha)* sogi->k - sogi->beta) * sogi->wo * sogi->ts;
    sogi->beta = sogi->beta + sogi->alpha * sogi->wo * sogi->ts;
		// alpha 超前 beta 90度
	
}

void PLL_Update(SOGI *sogi)
{
	float cos_theta = arm_cos_f32(sogi->theta);
	float sin_theta = arm_sin_f32(sogi->theta);
	
//		sogi->d = sin_theta * sogi->alpha - cos_theta * sogi->beta;
    sogi->q = sogi->alpha * cos_theta + sogi->beta * sin_theta;
	
	//**误差计算**
	sogi->err = 0 - sogi->q;
	
	//***增量式PI***
	sogi->adjust = sogi->kp * sogi->err + sogi->ki * (sogi->err - sogi->last_err);
	sogi->w1 = sogi->wo - sogi->adjust;
	
	//****角速度限幅-即限制频率（45Hz-55Hz）
	if(sogi->w1 >= 345.575191885f) sogi->w1 = 345.575191885f;
	if(sogi->w1 <= 282.743338815f) sogi->w1 = 282.743338815f;
	sogi->last_err = sogi->err;
	sogi->theta = sogi->theta + sogi->w1 * sogi->ts;
	
	//*****角度周期性变化*****
	if(sogi->theta > 6.283185307f)  sogi->theta -= 6.283185307f;
	
}

void SOGI_Frequency_Update(SOGI *sogi)
{
	//sogi->f = sogi->w1/(2*PI);
	sogi->f = sogi->w1*0.159154945806786f;
}
