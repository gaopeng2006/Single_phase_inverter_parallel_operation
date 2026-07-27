#include "stm32g4xx_hal.h"
#include "QPR.h"
#include "Control.h"
#include "adc_switch.h"
#include "arm_math.h"
#include "PLL.h"
#include "PQ.h"

extern HRTIM_HandleTypeDef hhrtim1;

Grid_State currentState = Grid_wait;
Cooperation_State coop_State = Coop_first;

uint16_t i;
float sine_wave[400];
float sine_wave1[400];
float cose_wave[400];
uint16_t count = 0;
uint16_t relay_cnt = 0;
uint16_t state = 0;
float theta = 0;

void Sine_wave_Init(void)
{
	for(i = 0; i < 400 ; i++ )
	{
		float sine_val = sinf(2 * 3.14f * i / 400); // -1 到 1 的 正弦波基底
		float cose_val = cosf(2 * 3.14f * i / 400); // -1 到 1 的 余弦波基底
		
		sine_wave[i] = (sine_val + 1.0f) * 3250 + 1000; //偏置后的正弦表 1000-7500
	}
}

void v_control_Li_1()
{	
	//*******开环*************************************************
//		pr_v_ac_1.out = sine_wave[count];
//		count++;
//		if(count>=400){count -= 400;}
	//*******闭环*************************************************
//		ref_f.reference = 50;
//		float v_reference = arm_sin_f32(theta) * 1.414214f *  10.0f; //有效值目标设定  * (V)
//		theta = theta + 2 * 3.1415926f * 50 * 0.00005f; //频率50Hz  可改变
//		if(theta > 6.2831853f) theta -= 6.2831853f;
//		
//		pr_v_ac_1.vi = (v_reference - real_data.UO_1) ; //PR控制器 误差输入信号
//		PR_calc(&pr_v_ac_1); 	//PR控制器计算
//		pr_v_ac_1.out = pr_v_ac_1.vo * 4250 + 4250; //4250校准CCR
		
		
//		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR = pr_v_ac_1.out;//调制波载入 单环直接载入  双环需要注释
//		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_B].CMP1xR = pr_v_ac_1.out;
	//*******下垂控制无虚拟阻抗闭环*************************************************

//		theta = theta + 2 * 3.1415926f * 50 * 0.00005f;
//		if(theta > 6.2831853f) theta -= 6.2831853f;
	
//		ref_v.reference1 = arm_sin_f32(theta) * 1.414214f *  10.0f;
//		ref_v.reference1 = droop_1.out;
		

		pr_v_ac_1.vi = (droop_1.out - real_data.UO_1);
		PR_calc(&pr_v_ac_1); 
}

void i_control_Li_1()
{
		float i_reference = pr_v_ac_1.vo;
		
		pr_i_ac_1.vi = (i_reference - real_data.IO_1) * 1.0f; //PR输入误差信号
	
		PR_calc(&pr_i_ac_1); //PR控制器计算
	
		pr_i_ac_1.out =pr_i_ac_1.vo * 4250 + 4250;
	
//		if(pr_i_ac_1.out >= 8490) pr_i_ac_1.out = 8490;
//		if(pr_i_ac_1.out <= 10) pr_i_ac_1.out = 10;
	
		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR = pr_i_ac_1.out;//调制波载入
		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_B].CMP1xR = pr_i_ac_1.out;
	
}

void v_control_Li_2()
{	
	//*******开环*************************************************
//		pr_v_ac_2.out = sine_wave[count];
//		count++;
//		if(count>=400){count -= 400;}
	//*******闭环*************************************************
//		ref_f.reference = 50;
//		float v_reference = arm_sin_f32(theta) * 1.414214f *  10.0f; //有效值目标设定  * (V)
//		theta = theta + 2 * 3.1415926f * 50 * 0.00005f; //频率50Hz  可改变
//		if(theta > 6.2831853f) theta -= 6.2831853f;
//		
//		pr_v_ac_2.vi = (v_reference - real_data.UO_2) ; //PR控制器 误差输入信号
//		PR_calc(&pr_v_ac_2); 	//PR控制器计算
//	
//		pr_v_ac_2.out = pr_v_ac_2.vo * 4250 + 4250; //4250校准CCR
		
		
//		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_C].CMP1xR = pr_v_ac_2.out;//调制波载入 单环直接载入  双环需要注释
//		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_D].CMP1xR = pr_v_ac_2.out;1
	
	//*******下垂控制无虚拟阻抗闭环*************************************************

//		theta = theta + 2 * 3.1415926f * 50 * 0.00005f;
//		if(theta > 6.2831853f) theta -= 6.2831853f;

//		ref_v.reference2 = arm_sin_f32(theta) * 1.414214f *  10.0f;
//		ref_v.reference2 = droop_2.out;

		
		pr_v_ac_2.vi = (ref_v.reference2 - real_data.UO_2) * 0.1f;
		PR_calc(&pr_v_ac_2); 
		
		
}

void i_control_Li_2()
{
		float i_reference = pr_v_ac_2.vo;
		
		pr_i_ac_2.vi = (i_reference - real_data.IO_2) * 1.0f; //PR输入误差信号
	
		PR_calc(&pr_i_ac_2); //PR控制器计算
	
//		pr_i_ac_2.out =pr_i_ac_2.vo * 4250 + 4250;
			pr_i_ac_2.out =pr_i_ac_2.vo + pr_i_ac_1.out;
	
//		if(pr_i_ac_2.out >= 8490) pr_i_ac_2.out = 8490;
//		if(pr_i_ac_2.out <= 10) pr_i_ac_2.out = 10;
	
		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_C].CMP1xR = pr_i_ac_2.out;//调制波载入
		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_D].CMP1xR = pr_i_ac_2.out;
	
}

void v_control_Bing()
{
		SOGI_Update(&sogi_B,real_data.UG);
		PLL_Update(&sogi_B);
		SOGI_Frequency_Update(&sogi_B);
		
		pr_v_ac_1.out = real_data.UG / 1.0f * 4250 + 4250;
	
		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR = pr_v_ac_1.out;
		HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_B].CMP1xR = pr_v_ac_1.out;
	

}

void i_control_Bing()
{
			SOGI_Update(&sogi_B,real_data.UG);
			PLL_Update(&sogi_B);
			SOGI_Frequency_Update(&sogi_B);
	
			ref_i.reference1 = 1.0f * 1.414f * arm_sin_f32(sogi_B.theta);
				
			pr_i_ac_1.vi = ref_i.reference1 - real_data.IO_1;
	
			PR_calc(&pr_i_ac_1);
	
			pr_i_ac_1.out = (real_data.UG + pr_i_ac_1.vo) / 1.0f * 4250 + 4250;

			HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR = pr_i_ac_1.out;
			HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_B].CMP1xR = pr_i_ac_1.out;
}

void protect(void)
{
	if((real_data.IO_1 >= 3.0f)||(real_data.IO_1 <= -3.0f))
	{
		count++;
		if(count >= 200){
		HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2); //关闭TIMER_A的波形输出
		HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TB1|HRTIM_OUTPUT_TB2); //关闭TIMER_E的波形输出
		HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TC1|HRTIM_OUTPUT_TC2); //关闭TIMER_A的波形输出
		HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); //关闭TIMER_E的波形输出
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_10,GPIO_PIN_RESET);//关闭继电器
		coop_State = Coop_off;
		state = 100;	
		}					
	}
}
