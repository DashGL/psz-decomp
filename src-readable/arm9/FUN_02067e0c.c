// FUN_02067e0c - readable. matched: src/arm9/FUN_02067e0c.c
/* Read the 64-bit OS system tick count by combining hardware Timer 0 with the software overflow counter. */
#include <psz_nitro_arm_v2.h>

u64 OS_GetTick(void)
{
    Vu16 tick_lo;
    Vu64 tick_hi;
    OSIntrMode saved_irq = OS_DisableInterrupts();

    tick_lo = HW_REG_TM0CNT_L_VOL;
    tick_hi = g_OSTickState.upper_count & OS_TICK_HI_MASK;
    if ((HW_REG_IF & OS_IRQ_TIMER0_BIT) && !(tick_lo & OS_TICK_OVERFLOW_SIGN_BIT))
        tick_hi++;

    OS_RestoreInterrupts(saved_irq);
    return (tick_hi << 16) | tick_lo;
}
