#include "low_power.h"

/**
 * @brief 进入低功耗
 *
 */
void low_power_enter(void)
{
    bit IE_EA;

    printf("low power enter\n");

    /*
        备注：进入STOP模式前应关闭相应的外设电路，如未使用到的IO尽量不要为悬浮状态(可设置为高阻态+上拉)，如下：
    */
    /* 
        配置P12为外部中断，用于唤醒cpu
    */
   P12F = (0x01 < 7) | (0x01 << 0) ; // 输入上拉
   

#if 1
    GPIO_Init(P00F, HIGH_Z | PU_EN);
    GPIO_Init(P01F, HIGH_Z | PU_EN);
    GPIO_Init(P02F, HIGH_Z | PU_EN);
    GPIO_Init(P03F, HIGH_Z | PU_EN);
    GPIO_Init(P04F, HIGH_Z | PU_EN);
    GPIO_Init(P05F, HIGH_Z | PU_EN);
    GPIO_Init(P06F, HIGH_Z | PU_EN);
    GPIO_Init(P07F, HIGH_Z | PU_EN);

    //	GPIO_Init(P10F,HIGH_Z|PU_EN);
    GPIO_Init(P11F, HIGH_Z | PU_EN);
    GPIO_Init(P12F, HIGH_Z | PU_EN);
    GPIO_Init(P13F, HIGH_Z | PU_EN);
    GPIO_Init(P14F, HIGH_Z | PU_EN);
    GPIO_Init(P15F, HIGH_Z | PU_EN);
    GPIO_Init(P16F, HIGH_Z | PU_EN);
    GPIO_Init(P17F, HIGH_Z | PU_EN);

    GPIO_Init(P20F, HIGH_Z | PU_EN);
    GPIO_Init(P21F, HIGH_Z | PU_EN);

    GPIO_Init(P30F, HIGH_Z | PU_EN);
    GPIO_Init(P31F, HIGH_Z | PU_EN);
    GPIO_Init(P32F, HIGH_Z | PU_EN);
    GPIO_Init(P33F, HIGH_Z | PU_EN);
    GPIO_Init(P34F, HIGH_Z | PU_EN);
    GPIO_Init(P35F, HIGH_Z | PU_EN);
    GPIO_Init(P36F, HIGH_Z | PU_EN);
    GPIO_Init(P37F, HIGH_Z | PU_EN);
#endif

#if (SYSCLK_SRC == PLL)
    Sys_Clk_Set_IRCH(); // 如果系统时钟为PLL，在进入STOP之前要把系统时钟切换回IRCH
    PLLCON = 0;         // 关闭PLL
#endif
    I2CCON = 0;        // 关闭I2C，否则无法关闭主时钟
    CKCON = 0;         // 所有时钟关闭
    PWCON &= ~0x08;    // 设置LDO进入低功率模式
    MECON |= (1 << 6); // 设置FLASH进入深度睡眠状态
    while (STPSTH | STPSTL)
        ;       // 如果有中断未响应,等待中断被响应
    IE_EA = EA; // 保存全局中断使能位状态
    EA = 0;

    PCON = (PCON & 0x84) | 0x02; // 进入STOP模式
    _nop_();
    _nop_();
    _nop_();

    EA = IE_EA;    // 恢复原全局中断开关状态
    PWCON |= 0x08; // 退出STOP模式后，把LDO设回高功率模式

#if (SYSCLK_SRC == PLL)
    Sys_Clk_Set_PLL(PLL_Multiple); // 系统时钟切换回PLL
#endif

    printf("low power exit\n");

}
