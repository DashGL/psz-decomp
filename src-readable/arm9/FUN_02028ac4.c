// FUN_02028ac4 - readable. matched: src/arm9/FUN_02028ac4.c
/* Return the configured thread priority used during SSL cryptographic operations. */
#include "psz_nns_arm_v3.h"

s32 CPS_GetSslPriority(void)
{
    return NNS3_S32(g_CpsSslGlobalCfgG.thread_priority);
}
