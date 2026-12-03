// FUN_02067d1c - readable. matched: src/arm9/FUN_02067d1c.c
/* Initialize Hardware Timer 0 at clk/64 with IRQ enabled to drive the 64-bit OS tick counter. */
#include "psz_nitro_arm_v5.h"

void OS_InitTick(void)
{
    if (g_OsTickWork.initialized)
        return;
    g_OsTickWork.initialized = 1;
    OSi_SetTickCount(0);
    g_OsTickWork.count_lo = 0;
    g_OsTickWork.count_hi = 0;
    N5_REG_TM0CNT_H = 0;
    N5_REG_TM0CNT_L = 0;
    N5_REG_TM0CNT_H = OS_TIMER_CTRL_ENABLE_IRQ_DIV64;
    OS_SetIrqFunction(OS_IE_TIMER0, N5_U32(OSi_TickCountIntr));
    OS_EnableIrqMask(OS_IE_TIMER0);
    g_OsTickWork.tick_use = 0;
}
