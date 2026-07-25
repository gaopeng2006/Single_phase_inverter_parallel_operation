#include "stm32g4xx_hal.h"
#include "QPR.h"
#include "main.h"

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


PR pr_v_ac_1 = { 0 };
PR pr_i_ac_1 = { 0 };
PR pr_v_ac_2 = { 0 };
PR pr_i_ac_2 = { 0 };


void PR_init(PR *p,float Kp,float Kr,float Ts,float wc, float wo)
{
    float temp = 0;
    p->Ts = Ts;
    p->Kp = Kp;
    p->Kr = Kr;
    p->wc = wc;
    p->wo = wo;
    temp = 4 / p->Ts / p->Ts + 4 * p->wc / p->Ts + p->wo * p->wo;

    p->B0 = (4 * p->Kp / p->Ts / p->Ts + 4 * p->wc * (p->Kp + p->Kr) / p->Ts
            + p->Kp * p->wo * p->wo) / temp;
    p->B1 = (-8 * p->Kp / p->Ts / p->Ts + 2 * p->Kp * p->wo * p->wo) / temp;
    p->B2 = (4 * p->Kp / p->Ts / p->Ts - 4 * p->wc / p->Ts * (p->Kp + p->Kr)
            + p->Kp * p->wo * p->wo) / temp;
    p->A1 = (-8 / p->Ts / p->Ts + 2 * p->wo * p->wo) / temp;
    p->A2 = (4 / p->Ts / p->Ts - 4 * p->wc / p->Ts + p->wo * p->wo) / temp;
    /*PRpr;
     * 差分方程
     * y[n]+A1[n-1]+A2[n-2]=B0x[n]+B1x[n-1]+B2[n-2]
     */
}


    /*PRpr;
     * 差分方程
     * y[n]+A1[n-1]+A2[n-2]=B0x[n]+B1x[n-1]+B2[n-2]
     */

		


void PR_calc(PR *p)
{
    p->vo = -p->A1 * p->vo_1 - p->A2 * p->vo_2 + p->B0 * p->vi + p->B1 * p->vi_1
            + p->B2 * p->vi_2;
    
    // update and store
    p->vo_2 = p->vo_1;
    p->vo_1 = p->vo;
    p->vi_2 = p->vi_1;
    p->vi_1 = p->vi;

}
