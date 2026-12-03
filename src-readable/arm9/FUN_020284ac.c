// FUN_020284ac - readable. matched: src/arm9/FUN_020284ac.c
/* Copy BSD SOCStartupConfig fields into the global SOCL configuration block and start SOCL. */
#include "psz_nns_arm_v4.h"

s32 SOC_Startup(const SocStartupConfig4 *cfg)
{
    g_SocGlobalWork.use_dhcp = NNS4_SOC_USE_DHCP(cfg->use_dhcp);
    g_SocGlobalWork.ip_addr = NNS4_SWAP32(cfg->ip_addr);
    g_SocGlobalWork.netmask = NNS4_SWAP32(cfg->netmask);
    g_SocGlobalWork.gateway = NNS4_SWAP32(cfg->gateway);
    g_SocGlobalWork.dns1 = NNS4_SWAP32(cfg->dns1);
    g_SocGlobalWork.dns2 = NNS4_SWAP32(cfg->dns2);
    g_SocGlobalWork.alloc_wrapper = SOCi_Alloc4;
    g_SocGlobalWork.free_wrapper = SOCi_Free4;
    g_SocGlobalWork.alloc_cb = cfg->alloc_fn;
    g_SocGlobalWork.free_cb = cfg->free_fn;
    g_SocGlobalWork.cmd_packet_max = SOCL_CMD_POOL_DEFAULT_MAX;
    g_SocGlobalWork.mtu = cfg->mtu;
    g_SocGlobalWork.rwin = cfg->rwin;
    return SOCL_Startup4(&g_SocGlobalWork.use_dhcp);
}
