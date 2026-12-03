// FUN_02064d48 - readable. matched: src/arm9/FUN_02064d48.c
/* Configure the ARM9/ARM7 shared WRAM bank mapping in REG_WRAMCNT. */
#include <psz_nitro_arm_v2.h>

void MI_SetWramBank(u32 bank)
{
    HW_REG_WRAMCNT = bank;
}
