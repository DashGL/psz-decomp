// FUN_02027d14 - readable. matched: src/arm9/FUN_02027d14.c
/* Configure primary and secondary DNS server addresses once the local host IP is assigned. */
#include <psz_nns_arm_v2.h>

s32 SOCL_SetResolver(u32 dns1, u32 dns2)
{
    if (!SOCL_GetHostID())
        return SOC_ENETRESET;
    g_CpsDnsResolvers.dns1 = dns1;
    g_CpsDnsResolvers.dns2 = dns2;
    return 0;
}
