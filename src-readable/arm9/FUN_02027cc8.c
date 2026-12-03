// FUN_02027cc8 - readable. matched: src/arm9/FUN_02027cc8.c
/* Resolve a hostname directly while temporarily clearing the active DNS server pair under IRQ lock. */
#include <psz_nns_arm_v2.h>

u32 SOCL_GetHostByNameRaw(const void *host_name)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    u32 saved_dns1 = g_CpsDnsResolvers.dns1;
    u32 saved_dns2 = g_CpsDnsResolvers.dns2;
    u32 resolved_ip;

    g_CpsDnsResolvers.dns1 = 0;
    g_CpsDnsResolvers.dns2 = 0;
    resolved_ip = CPS_Resolve(host_name);
    g_CpsDnsResolvers.dns1 = saved_dns1;
    g_CpsDnsResolvers.dns2 = saved_dns2;
    OS_RestoreInterrupts(saved_irq);
    return resolved_ip;
}
