// FUN_02023f70 - readable. matched: src/arm9/FUN_02023f70.c
/* Bind a CPS socket structure to the currently executing OS thread. */
#include "psz_nns_arm_v3.h"

void CPS_SocRegister(CpsSoc *soc)
{
    g_OsThreadInfoData.current->cps_soc = soc;
}
