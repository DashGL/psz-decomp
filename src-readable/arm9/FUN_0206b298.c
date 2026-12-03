// FUN_0206b298 - readable. matched: src/arm9/FUN_0206b298.c
/* Check whether any touch-panel error flag selected by error_mask is set. */
#include "psz_nitro_arm_v3.h"

u32 TP_CheckError(u32 error_mask)
{
    return g_TpErrorFlag & error_mask;
}
