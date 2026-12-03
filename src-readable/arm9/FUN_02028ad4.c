// FUN_02028ad4 - readable. matched: src/arm9/FUN_02028ad4.c
/* Set the thread priority used during SSL cryptographic operations. */
#include "psz_nns_arm_v3.h"

void CPS_SetSslPriority(s32 priority)
{
    g_CpsSslGlobalCfgG.thread_priority = NNS3_U32(priority);
}
