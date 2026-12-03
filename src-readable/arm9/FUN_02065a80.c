// FUN_02065a80 - readable. matched: src/arm9/FUN_02065a80.c
/* Initialize Memory Interface defaults: map shared WRAM to ARM7 and stop DMA channel 0. */
#include <psz_nitro_arm_v2.h>

void MI_Init(void)
{
    MI_SetWramBank(MI_WRAM_ARM7_ALL);
    MI_StopDma(0);
}
