// FUN_0206859c - readable. matched: src/arm9/FUN_0206859c.c
/* Clear the exclusive VRAM bank lock bitmask and all 9 per-bank owner lock IDs. */
#include <psz_nitro_arm_v2.h>

void OSi_InitVramExclusive(void)
{
    s32 bank_idx;

    g_OSVramExclusiveMaskInit[0] = 0;
    for (bank_idx = 0; bank_idx < OS_VRAM_BANK_COUNT; bank_idx++)
        g_OSVramExclusiveOwnersInit[bank_idx] = 0;
}
