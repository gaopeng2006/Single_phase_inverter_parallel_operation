#ifndef _ADC_SWITCH_H_
#define _ADC_SWITCH_H_

#include "stm32g4xx_hal.h"
#include "main.h"

#define		IO_coefficient		 163.84f						//输出电流对应增益系数（可改）
#define		UO_coefficient		 41.37f					    //输出电压对应增益系数（可改）
#define   DC_coefficient     33.296054f         //输入DC对应增益系数（可改）
#define   UG_coefficient     41.37f         //输入DC对应增益系数（可改）

typedef struct
{
	uint16_t current_count;
	uint16_t cycle_count;
  uint16_t result;
	uint32_t sum;
}MID;

typedef struct
{
	float UO_1;
	float IO_1;
	float UO_2;
	float IO_2;
	float DC;
	float UG;
	float TEMP_1;
	float TEMP_2;
	uint16_t IO1_offest;
	uint16_t UO1_offest;
	uint16_t IO2_offest;
	uint16_t UO2_offest;
	uint16_t UG_offest;
}REAL_DATA;

//有效值结构体
typedef struct
{
	 uint16_t RMS_Cnt;					//当前计数次数
	 uint16_t Cycle_Count;			//计数周期
	 float Cycle_f;							//1/计数周期
	 int32_t V_sum;							//过程和
	 int16_t V_diff;						//过程值
	 uint16_t mid_value;				//中值
	 float gain;								//增益系数
	 float RMS_Value;						//有效值
}RMS_DATA;		


typedef struct
{
	uint16_t reference;
	uint16_t reference_1;
}REF;


extern REAL_DATA real_data;
extern MID mymid_UO_1;
extern MID mymid_IO_1;
extern MID mymid_UO_2;
extern MID mymid_IO_2;
extern MID mymid_UG;
extern RMS_DATA myrms_UO;
extern RMS_DATA myrms_IO;
extern RMS_DATA myrms_UG;
extern REF ref_v;
extern REF ref_i;
extern REF ref_f;


extern float power_output;

void MID_Init(MID *mid,uint16_t cycle_cnt);
void Get_Mid(MID *mid,uint16_t adc_value);
void ADC_to_value(void);

void RMS_init(RMS_DATA *myrms,uint16_t Cycle_Count,float gain,uint16_t mid_value);
void RMS_Cal(RMS_DATA *myrms,float input); 

float P_calc(float V,float I);

#endif
