// FUN_02028620 - readable. matched: src/arm9/FUN_02028620.c
/* Forward socket library teardown to SOCL_Cleanup. */
#include <psz_nns_arm_v2.h>

s32 SOC_Cleanup(void)
{
    return SOCL_Cleanup();
}
