// FUN_0206453c - readable. matched: src/arm9/FUN_0206453c.c
/* Return TRUE if the Multiboot communication layer is currently started. */
#include "psz_nitro_arm_v3.h"

s32 MBi_IsCommStarted(void)
{
    MBCommCommon *comm = g_MbCommWorkData.common;
    return comm->is_started == 1;
}
