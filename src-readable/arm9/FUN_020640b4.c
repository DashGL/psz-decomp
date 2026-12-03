// FUN_020640b4 - readable. matched: src/arm9/FUN_020640b4.c
/* Mark Multiboot parent sending active and advance the child communication state. */
#include "psz_nitro_arm_v4.h"

s32 MB_CommStartSending(s32 child_aid)
{
    g_MbCommRoot[3]->is_sending = 1;
    return MBi_CommChangeState(child_aid);
}
