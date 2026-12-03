// FUN_0206b2e8 - readable. matched: src/arm9/FUN_0206b2e8.c
/* Spin until the active PM PXI transaction completes, manually pumping PXI when IRQs are masked. */
#include <psz_nitro_arm_v2.h>

u32 PMi_WaitBusy(void)
{
    u32 pending = g_PMWork.lock_busy;
    Vu32 *busy_ptr = &g_PMLockBusy;

    while (pending) {
        if (OS_GetProcModeIrqBit() == PM_IRQ_DISABLED_CPSR_FLAG)
            PXIi_HandlerRecvFifoNotEmpty();
        pending = *busy_ptr;
    }
    return pending;
}
