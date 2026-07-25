#ifndef MYAPP_MYPR_MYPR_H
#define MYAPP_MYPR_MYPR_H
#include "main.h"
#include "Control.h"


#define     CF                            10                                 //

/**
 * @brief 
 * @param Kp 
 * @param Kr 
 * @param Ts 
 * @param wc 
 * @param wo 
 * @param temp 
 * @param A1/A2/B0/B1/B2  
 * @param vo/vo_1/vo_2 PR
 * @param vi/vi_1/vi_2 PR

 */

typedef struct
{
    float Kp;
    float Kr;
    float wo;
    float wc;
    float Ts;
    float A0, A1, A2, B0, B1, B2;
    float vo, vo_1, vo_2;
    float vi, vi_1, vi_2;
		float out;

} PR;

extern PR pr_v_ac_1;
extern PR pr_i_ac_1;
extern PR pr_v_ac_2;
extern PR pr_i_ac_2;

void PR_init(PR *p, float Kp, float Kr, float Ts, float wc, float wo);

void PR_calc(PR *p); //


#endif 
