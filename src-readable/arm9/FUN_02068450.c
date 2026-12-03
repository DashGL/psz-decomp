// FUN_02068450 - readable. matched: src/arm9/FUN_02068450.c
/* Notify the VBlank wait hook and sleep the current thread until the next VBlank interrupt. */
#include <psz_nitro_arm_v2.h>

void OS_WaitVBlankIntr(void)
{
    OS_NotifyVBlankWait(1);
    OS_WaitIrq(1, OS_IRQ_VBLANK_BIT);
}
