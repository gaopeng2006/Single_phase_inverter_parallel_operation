#include "stm32g4xx_hal.h"
#include "adc_switch.h"
#include "arm_math.h"

REAL_DATA real_data;
MID mymid_UO_1 ;
MID mymid_IO_1 ;
MID mymid_UO_2 ;
MID mymid_IO_2 ;
MID mymid_UG ;
RMS_DATA myrms_UO ;
RMS_DATA myrms_IO ;
RMS_DATA myrms_UG ;
REF ref_v;
REF ref_f;
REF ref_i;


float power_output = 0;

void MID_Init(MID *mid,uint16_t cycle_cnt)
{
	mid->current_count = 0;
	mid->cycle_count = cycle_cnt;
	mid->result = 2048;
	mid->sum = 0;
}

void Get_Mid(MID *mid,uint16_t adc_value)
{
	mid->sum += adc_value;
	mid->current_count ++;
	if(mid->current_count >= mid->cycle_count)
	{
		mid->current_count = 0;
		mid->result =mid->sum /mid->cycle_count;
		mid->sum = 0 ;
	}
}

/**
 * @param AD_value 0   UO_1   //采样通道对应采样值（可改）
 * @param AD_value 1   IO_1
 * @param AD_value 2   UO_2
 * @param AD_value 3   IO_2
 * @param AD_value 4   DC
 * @param AD_value 5   UG
 */

void ADC_to_value(void)
{
//	real_data.UO_1 = (float)(AD_value[0] - real_data.UO1_offest) / UO_coefficient;
//	real_data.IO_1 = (float)(AD_value[1] - real_data.IO1_offest) / IO_coefficient;
	real_data.UO_2 = (float)(AD_value[2] - real_data.UO2_offest) / UO_coefficient;
	real_data.IO_2 = (float)(AD_value[3] - real_data.IO2_offest) / IO_coefficient;
//  real_data.DC = (float)(AD_value[2] - 0 ) * 3.3f * DC_coefficient /4096.0f;
//  real_data.UG = (float)(AD_value[3]- real_data.UG_offest) / UG_coefficient;	
	
//******************温度真实值转换*******************************************	
//	float x = (float)(AD_value[3]) * 3.3f / 4096.0f;
//	float y = (float)(AD_value[4]) * 3.3f / 4096.0f;
//	real_data.TEMP_1 = -152.25f*x*x*x*x*x+814.25f*x*x*x*x-1666.5f*x*x*x+1629.4f*x*x-825.12f*x+271.68f; //温度传递函数
//	real_data.TEMP_2 = -152.25f*y*y*y*y*y+814.25f*y*y*y*y-1666.5f*y*y*y+1629.4f*y*y-825.12f*y+271.68f;
	
//******************实时计算中值*******************************************	
//	Get_Mid(&mymid_UO_1,AD_value[0]); //输出电压
//	Get_Mid(&mymid_IO_1,AD_value[1]); //输出电流
	Get_Mid(&mymid_UO_2,AD_value[2]); //输出电压
	Get_Mid(&mymid_IO_2,AD_value[3]); //输出电流
		
//******************更新中值*******************************************	
//	real_data.UO1_offest = mymid_UO_1.result;
//	real_data.IO1_offest = mymid_IO_1.result;
	real_data.UO2_offest = mymid_UO_2.result;
	real_data.IO2_offest = mymid_IO_2.result;

}

/**
 * @brief 初始化RMS有效值计算结构体
 * 
 * @param RMS_S RMS结构体指针
 * @param Cycle_Count 计算周期（采样点数）
 * @param gain 增益系数
 * @param mid_value 信号中值（零点偏移）
 */
void RMS_init(RMS_DATA *myrms,uint16_t Cycle_Count,float gain,uint16_t mid_value)
{
	myrms->Cycle_Count = Cycle_Count;
	myrms->Cycle_f =1.0f / Cycle_Count ;						
	myrms->gain = gain;
	myrms->mid_value = mid_value;
	myrms->RMS_Cnt = 0;
	myrms->RMS_Value = 0;
  myrms->V_diff = 0;
	myrms->V_sum = 0;

}


/**
 * @brief 计算信号的有效值(RMS)
 * 
 * @param RMS_S RMS结构体指针
 * @param input 输入信号值
 * 
 * @note 此函数需要在每个采样周期调用一次
 */
 void RMS_Cal(RMS_DATA *myrms,float input)
{
	//计算有效值
	float final_value;
	myrms->RMS_Cnt++;
	myrms->V_diff = input-myrms->mid_value;
	myrms->V_sum += myrms->V_diff * myrms->V_diff;			

	if(myrms->RMS_Cnt == myrms->Cycle_Count)
	{
		myrms->RMS_Cnt = 0;
		float temp = myrms->V_sum * myrms->Cycle_f;
		arm_sqrt_f32(temp,&final_value);
		myrms->RMS_Value = final_value*myrms->gain;
		myrms->V_sum = 0;
	}	
}


float P_calc(float V,float I)
{
	float P = V * I;
	return P;
}

