#ifndef MYAPP_MYPR_MYPR_H
#define MYAPP_MYPR_MYPR_H
#include "main.h"
#include "Control.h"


#define     CF                            10                                 //精度补偿系数，将VG、IG的精度翻10倍

/**
 * @brief 初始化PR控制器
 * @param Kp 比例系数
 * @param Kr 谐振系数
 * @param Ts 采样时间 [s] 定时器中断周期
 * @param wc 截止频率（带宽）
 * @param wo 指定频率
 * @param temp 推导公式的分母公共项
 * @param A1/A2/B0/B1/B2  双线性变换化简后，差分方程里的固定系数
 * @param vo/vo_1/vo_2 PR输出信号 以及（历史项）前两拍值（离散化后需要）
 * @param vi/vi_1/vi_2 PR输入信号 以及历史项 vi= 目标-实际采样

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

extern PR pr_v_ac;
extern PR pr_i_ac;

void PR_init(PR *p, float Kp, float Kr, float Ts, float wc, float wo);

void PR_calc(PR *p); //电压环PR控制器  电流环PR控制器


#endif 
