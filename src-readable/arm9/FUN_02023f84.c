// FUN_02023f84 - readable. matched: src/arm9/FUN_02023f84.c
/* Detach the CPS socket structure from the currently executing OS thread. */
#include "psz_nns_arm_v3.h"

void CPS_SocUnRegister(void)
{
    g_OsThreadInfo.current->cps_soc = 0;
}
