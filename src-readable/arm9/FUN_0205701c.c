// FUN_0205701c - readable. matched: src/arm9/FUN_0205701c.c
/* Read the Slot-2 cartridge bit-ID indicator bit from the shared hardware header. */
#include "psz_nitro_arm_v3.h"

u32 CTRDG_IsBitIDSet(void)
{
    return g_CtrdgSharedHeaderFlag.bit_id_flag;
}
