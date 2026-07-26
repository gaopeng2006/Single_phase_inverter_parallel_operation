#ifndef _PQ_H_
#define _PQ_H_

#include "stm32g4xx_hal.h"
#include "main.h"
#include "PLL.h"

typedef struct 
{
	float w0;      	//w初始值
	float w1;				//后续跟随w值
	float P_out;		//有功功率
	float Q_out;		//无功功率
}PQ;
	

void PQ_Init(PQ *p,float w0);
void PQ_calc(PQ *p,SOGI *sogi_U,SOGI * sogi_I,float w1,float Vac_in,float Iac_in);

typedef struct
{
	float	m;					//下垂系数m
	float n;					//下垂系数n
	float w0;					//w初始值
	float Eref;				//电压幅值参考值
	float Wref;				//w参考值
	float new_Wref;			//w新参考值
	float new_Eref;			//电压幅值参考值
	float P_in;				//有功功率输入	
	float Q_in;				//无功功率输入	
	float Ts;				//离散时间
	float theta;			//相位角
	float out;				//下垂输出（无虚拟阻抗）
	float out_VIL;			//下垂输出（有虚拟阻抗）
	float alpha;			//SOGI alpha值
	float last_alpha;		//向后差分法
	float beta;				//SOGI beta值
	float L_virtual;		//虚拟电感值（系数）
}DROOP;

void Droop_Init(DROOP *p,float m,float n,float Eref,float Wref,float L_virtual,float Ts);
void Droop_calc(DROOP *p,float P_in,float Q_in);

extern PQ pq_1;
extern PQ pq_2;

extern DROOP droop_1;
extern DROOP droop_2;

#endif
