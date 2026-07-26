#include "stm32g4xx_hal.h"
#include "QPR.h"
#include "Control.h"
#include "adc_switch.h"
#include "arm_math.h"
#include "PQ.h"

PQ pq_1;
PQ pq_2;

DROOP droop_1;
DROOP droop_2;

void PQ_Init(PQ *p,float w0)
{
	p->w0 = w0;
	p->P_out = 0.0f;
	p->Q_out = 0.0f;
}
	

void PQ_calc(PQ *p,SOGI *sogi_U,SOGI * sogi_I,float w1,float Vac_in,float Iac_in)
{
	sogi_U->wo = w1;	//跟随频率
	sogi_I->wo = w1;
	SOGI_Update(sogi_U,Vac_in);
	SOGI_Update(sogi_I,Iac_in);
	p->P_out = ( sogi_U->alpha * sogi_I->alpha + sogi_U->beta * sogi_I->beta )  / 2.0f ;
	p->Q_out = ( -sogi_U->alpha * sogi_I->beta + sogi_U->beta * sogi_I->alpha ) / 2.0f ;
	
}


void Droop_Init(DROOP *p,float m,float n,float Eref,float Wref,float L_virtual,float Ts)
{
	p->m = m;
	p->n = n;
	p->Eref = Eref;
	p->Wref = Wref;
	p->Ts = Ts;
	p->w0 = 314.15926f;
	p->new_Wref = Wref;
	p->new_Eref = Eref;
	p->theta = 0.0f;
	p->alpha = 0.0f;
	p->beta = 0.0f;
	p->last_alpha = 0.0f;
	p->P_in = 0.0f;
	p->Q_in = 0.0f;
	p->L_virtual = L_virtual;
	p->out = 0.0f;
	p->out_VIL = 0.0f;
	
}

void Droop_calc(DROOP *p,float P_in,float Q_in)
{
	p->P_in = P_in;
	p->Q_in = Q_in;
	
	p->new_Wref = p->Wref - (p->P_in * p->m);
	p->new_Eref = p->Eref - (p->Q_in * p->n);
	
	//****角速度限幅-即限制频率（49Hz-51Hz）*****
	if(p->new_Wref >= 320.4424452f) p->new_Wref = 320.4424452f;
	if(p->new_Wref <= 307.8760748f) p->new_Wref = 307.8760748f;
	
	p->theta = p->theta + p->Ts * p->new_Wref;
	
	//*****角度周期性变化*****
	if(p->theta > 6.283185307f)  p->theta -= 6.283185307f;
	float sin_val = arm_sin_f32(p->theta);
	
	p->out = sin_val * p->new_Eref;
	
	//*****SOGI提取IL的alpha(固定50Hz下)*****
	p->alpha = p->alpha + ((real_data.IO_1 - p->alpha)* 1.0f - p->beta) * p->w0 * p->Ts;
  p->beta = p->beta + p->alpha * p->w0 * p->Ts;
	
	//*****后向差分：dy/dt ≈ (x[k] - x[k-1]) / Ts 计算虚拟感抗*****
	float dI_dt = (p->alpha -p->last_alpha) / p->Ts; //计算电流导数
	p->last_alpha = p->alpha;
	
	float V_virtual = p->L_virtual * dI_dt;  //计算虚拟电感压降
	
	p->out_VIL = p->out - V_virtual;  //修正输出参考电压
	
}
