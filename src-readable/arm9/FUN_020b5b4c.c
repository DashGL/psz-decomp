// FUN_020b5b4c - readable. matched: src/arm9/FUN_020b5b4c.c
/* Increment the global drop counter when drop_id passes the eligibility check. */
#include <psz_engine_v2.h>

void DropCounter_Increment(s32 drop_id)
{
    if (DropCounter_IsEligible(drop_id))
        ++g_DropCounterRaw;
}
