/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "hrtim.h"
#include "i2c.h"
#include "stm32g474xx.h"
#include "stm32g4xx_hal_gpio.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Control.h"
#include "QPR.h"
#include "adc_switch.h"
#include "OLED.h"
#include "UART.h"
#include "arm_math.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "PLL.h"
#include "PQ.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint16_t AD_value[6];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
	
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_HRTIM1_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
		/*------------------------------------------HRTIM---------------------------------------------------*/
	__HAL_HRTIM_TIMER_ENABLE_IT(&hhrtim1,HRTIM_TIMERINDEX_TIMER_A,HRTIM_TIM_IT_REP);//repetion counter
	HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_TIMER_A );
	HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_TIMER_B );
  HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_TIMER_C );
  HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_TIMER_D ); 
	HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_MASTER );
	
	HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2); 	//open
	HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TB1|HRTIM_OUTPUT_TB2); 
  HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TC1|HRTIM_OUTPUT_TC2); 	
	HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); 
//	HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2);  //stop
//	HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TB1|HRTIM_OUTPUT_TB2); 
//	HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TC1|HRTIM_OUTPUT_TC2);  
//	HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); 

	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 4250); //初始化D=0.5
	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 4250);
  __HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_C, HRTIM_COMPAREUNIT_1, 4250); 
	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_D, HRTIM_COMPAREUNIT_1, 4250);
	/*---------------------------------------继电器------------------------------------------*/	
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_10,GPIO_PIN_RESET);
	
	/*---------------------------------------PR------------------------------------------*/
  PR_init(&pr_v_ac_1, 0.015f, 5.6f, 0.00005f, 2 * 3.14f * 0.55f, 2 * 3.14f * 50.0f); //(PR *p, float Kp, float Kr, float Ts, float wc, float wo)
	PR_init(&pr_i_ac_1, 0.025f, 7.8f, 0.00005f, 2 * 3.14f * 0.6f, 2 * 3.14f * 50.0f); //(PR *p, float Kp, float Kr, float Ts, float wc, float wo)
  PR_init(&pr_v_ac_2, 0.015f, 4.2f, 0.00005f, 2 * 3.14f * 0.55f, 2 * 3.14f * 50.0f); //(PR *p, float Kp, float Kr, float Ts, float wc, float wo)
	PR_init(&pr_i_ac_2, 0.025f, 6.0f, 0.00005f, 2 * 3.14f * 0.6f, 2 * 3.14f * 50.0f); //(PR *p, float Kp, float Kr, float Ts, float wc, float wo)
	/*------------------------------------ADC----------------------------------------*/
	HAL_ADCEx_Calibration_Start(&hadc1,ADC_SINGLE_ENDED);
	HAL_ADC_Start_DMA(&hadc1,(uint32_t *)AD_value,6);
	/*------------------------------------Sine---------------------------------------*/
	Sine_wave_Init();
	 /*-------------------------------SOGI-------------------------------*/	 
	SOGI_Init(&sogi_U1,50.0f,1.0f,0.00005f);
  SOGI_Init(&sogi_I1,50.0f,1.0f,0.00005f); 
  SOGI_Init(&sogi_U2,50.0f,1.0f,0.00005f);
  SOGI_Init(&sogi_I2,50.0f,1.0f,0.00005f);
	 /*-------------------------------PQ-Droop-------------------------------*/
	PQ_Init(&pq_1,314.15926f);
	Droop_Init(&droop_1, 0.0001f , 0.0001f , 8 * 1.414f , 314.15926f , 0.0f , 0.00005f );//(DROOP *p,float m,float n,float Eref,float Wref,float L_virtual,float Ts)
	PQ_Init(&pq_2,314.15926f);
	Droop_Init(&droop_2, 0.0001f , 0.0001f , 8 * 1.414f , 314.15926f , 0.0f , 0.00005f );//(DROOP *p,float m,float n,float Eref,float Wref,float L_virtual,float Ts)
  /*------------------------------------adc_Turn-------------------------------*/
	MID_Init(&mymid_IO_1,20000.0f/50.0f);
	MID_Init(&mymid_UO_1,20000.0f/50.0f); 
	MID_Init(&mymid_IO_2,20000.0f/50.0f);
	MID_Init(&mymid_UO_2,20000.0f/50.0f); 	
  /*------------------------------------OLED-------------------------------*/
//	OLED_Init();
//	OLED_Clear();
//	OLED_Update();
	
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
			Vofa_JustFloat_multiple(8,
	(float)state,
		(float)droop_1.out,
		 (float)droop_2.out,
			(float)real_data.UO_1,
				(float)real_data.IO_1,
				 (float)real_data.UO_2, 
						(float)real_data.IO_2,
							(float)pr_i_ac_1.out);
							
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV5;
  RCC_OscInitStruct.PLL.PLLN = 68;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_HRTIM_RepetitionEventCallback(HRTIM_HandleTypeDef *hhrtim,uint32_t TimerIdx)
{
	//*************************离网***************************// 
				// if (TimerIdx == HRTIM_TIMERINDEX_TIMER_A) 
				// {
					
				// 		ADC_to_value();
					
					
				// 		PQ_calc(&pq_1 , &sogi_U1 , &sogi_I1 , droop_1.new_Wref , real_data.UO_1 , real_data.IO_1 );
				// 		Droop_calc(&droop_1,pq_1.P_out,pq_1.Q_out);
					
				// 		PQ_calc(&pq_2 , &sogi_U2 , &sogi_I2 , droop_2.new_Wref , real_data.UO_2 , real_data.IO_2 );
				// 		Droop_calc(&droop_2,pq_2.P_out,pq_2.Q_out);					
					
				// 		v_control_Li_1();
				// 		i_control_Li_1();
				// 		v_control_Li_2();
				// 		i_control_Li_2();
					
			  // }

	//*************************离网并机-一单机先带载二单机后并入***************************// 
  if (TimerIdx == HRTIM_TIMERINDEX_TIMER_A) 
				{
					
						ADC_to_value();
          
            switch (coop_State) {
							
							case Coop_off:
								
							break;
								
              case Coop_first:
              state = 100;
              PQ_calc(&pq_1 , &sogi_U1 , &sogi_I1 , droop_1.new_Wref , real_data.UO_1 , real_data.IO_1 );
              Droop_calc(&droop_1,pq_1.P_out,pq_1.Q_out);
              v_control_Li_1();
						  i_control_Li_1();
							
							HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_C].CMP1xR = pr_i_ac_1.out;//二号机空开预同步中
							HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_D].CMP1xR = pr_i_ac_1.out;		
							
							PLL_Update(&sogi_U1);								//PLL锁相提取相位角theta
              
							droop_2.theta = sogi_U1.theta;     //相位角预同步 为并机后无缝衔接做准备
							ref_v.reference2 = droop_1.out;
							droop_2.out = droop_1.out;
							
							// 让二号机的 SOGI 也在后台运行 
							// 用锁到的频率驱动，让 SOGI 内部状态稳定 
							float w_suo = sogi_U1.wo;  // PLL 锁到的频率 
							PQ_calc(&pq_2, &sogi_U2, &sogi_I2, w_suo, real_data.UO_1, real_data.IO_1); //SOGI预同步 使用一号机						

              relay_cnt++;

              if(relay_cnt >= 8000)
              {
								state = 300;
                coop_State = Coop_on;
								HAL_GPIO_WritePin(GPIOB,GPIO_PIN_10,GPIO_PIN_SET);//open 继电器
                relay_cnt = 0;
              }
              
              break;

              case Coop_on:
              state = 300;
							real_data.UO_2 = real_data.UO_1;
              PQ_calc(&pq_1 , &sogi_U1 , &sogi_I1 , droop_1.new_Wref , real_data.UO_1 , real_data.IO_1 );
              Droop_calc(&droop_1,pq_1.P_out,pq_1.Q_out);
              PQ_calc(&pq_2 , &sogi_U2 , &sogi_I2 , droop_2.new_Wref , real_data.UO_2 , real_data.IO_2 );
						  Droop_calc(&droop_2,pq_2.P_out,pq_2.Q_out);
							
              v_control_Li_1();
						  i_control_Li_1();

              ref_v.reference2 = droop_2.out;	

              v_control_Li_2();
						  i_control_Li_2();
              
              protect();
              
              break;
							
            }
					
			  }
				
//	//*************************并网*****************************//
//				
///**
// * @param state 100  继电器吸合前			电压环开启
// * @param state 200  继电器吸合过渡期	电压环保持 稳定3个正弦周期
// * @param state 300  继电器完全吸合后  电流环开启
// */
// /**
// * @param cnt  400	 1个正弦周期  0.02秒
// * @param cnt  800	 2个正弦周期  0.04秒
// * @param cnt  1200	 3个正弦周期  0.06秒
// */				
//				if (TimerIdx == HRTIM_TIMERINDEX_TIMER_A) 
//				{
//						ADC_to_value();
//						
//						switch(currentState){
//							
//							case Grid_wait:
//								
//							state = 100;
//							if(real_data.UG >= 20.0f){currentState = Grid_off;}
//							else{currentState = Grid_wait;}
//								
//							break;
//							
//							case Grid_off:
//							state = 200;	
//							v_control_Bing();
//							if(49.5f <= sogi_B.f <= 50.5f)
//							{
//								relay_cnt++;
//							}
//							else{relay_cnt = 0; currentState = Grid_off; state = 100;}
//							if(relay_cnt >= 10000){currentState = Grid_ing;}
//								
//							break;
//							
//							case Grid_ing:
//							HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET);//open 继电器
//							
//							currentState = Grid_on;
//							state = 300;
//							protect();
//
//							break;
//							
//							case Grid_on:
//							i_control();
//							protect();
//								
//							break;
//							
//							default:
//								currentState = Grid_off;
//							break;
//						}
//			  }

			
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
