// FUN_02024094 - readable. matched: src/arm9/FUN_02024094.c
/* Store an option value on the current thread's CPS socket. */
#include "psz_nns_arm_v3.h"

void CPS_SocSetOption(u32 option_val)
{
    CpsSoc *soc = g_OsThreadInfo.current->cps_soc;

    if (soc)
        soc->option_val = option_val;
}
