// FUN_02065d8c - readable. matched: src/arm9/FUN_02065d8c.c
/* Register a hardware timer interrupt callback and enable its IRQ mask bit. */
#include <psz_nitro_arm_v2.h>

void OSi_EnterTimerCallback(u32 timer_no, OSIrqCallback callback, void *arg)
{
    g_OSTimerCallbackTable[timer_no].func = callback;
    g_OSTimerCallbackTable[timer_no].arg = arg;
    OS_EnableIrqMask(1u << (timer_no + OS_IRQ_TIMER_FIRST));
    g_OSTimerCallbackTable[timer_no].enable = 1u;
}
