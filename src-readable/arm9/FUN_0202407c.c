// FUN_0202407c - readable. matched: src/arm9/FUN_0202407c.c
/* Duplicate the current thread's CPS socket association onto dst_thread. */
#include "psz_nns_arm_v3.h"

void CPS_SocDup(CpsOsThread *dst_thread)
{
    dst_thread->cps_soc = g_OsThreadInfoData.current->cps_soc;
}
