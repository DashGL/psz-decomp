// FUN_02056ff4 - readable. matched: src/arm9/FUN_02056ff4.c
/* Return TRUE if a Slot-2 AGB/option cartridge is present and not flagged as a bit-ID device. */
#include "psz_nitro_arm_v3.h"

s32 CTRDG_IsExisting(void)
{
    if (CTRDG_IsOptionCartridge()) {
        if (!CTRDG_IsBitIDSet())
            return TRUE;
    }
    return FALSE;
}
