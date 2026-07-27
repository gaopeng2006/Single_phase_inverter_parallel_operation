#ifndef _CONTROL_H_
#define _CONTROL_H_

#include "stm32g4xx_hal.h"
#include <math.h>
#include "main.h"

typedef enum{
	
		Grid_wait,
		Grid_off,
		Grid_ing,
		Grid_on
	
}Grid_State;

typedef enum{
		Coop_off,
		Coop_first,
		Coop_on

}Cooperation_State;


extern uint16_t i;
extern float sine_wave[400];
extern float cose_wave[400];
extern uint16_t count;
extern uint16_t state;
extern float theta ;
extern uint16_t relay_cnt;
extern Grid_State currentState;
extern Cooperation_State coop_State;

void Sine_wave_Init(void);
void v_control_Li_1(void);
void i_control_Li_1(void);
void v_control_Li_2(void);
void i_control_Li_2(void);

void v_control_Bing(void);
void i_control_Bing(void);
void protect(void);

#endif
