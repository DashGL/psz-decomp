// FUN_020210a4 - readable. matched: src/arm9/FUN_020210a4.c
/* Initialize the CPS TCP/IP stack configuration, RNG, MAC address, and start RX/TX worker threads. */
#define AT1_CPS_USE_STATE_STRUCT
#include "psz_arm_tail_v1.h"

void CPS_Startup(const At1CpsConfig *cfg)
{
    AT1_CardNotifyInit(g_CpsInitToken);
    if (cfg->seed)
        At1_CpsInitRand32(&g_CpsState.rng, cfg->seed);
    else
        At1_CpsInitRand32(&g_CpsState.rng, OS_GetTick());
    if (cfg->alloc_fn && cfg->free_fn) {
        g_CpsState.alloc_fn = cfg->alloc_fn;
        g_CpsState.free_fn = cfg->free_fn;
    } else {
        g_CpsState.alloc_fn = AT1_U32(FUN_02021098);
        g_CpsState.free_fn = AT1_U32(FUN_02021098);
    }
    g_CpsState.mode = cfg->mode;
    if (cfg->mss)
        g_CpsState.mss = AT1_U16(cfg->mss);
    else
        g_CpsState.mss = 1460;
    g_CpsState.max_arp = cfg->max_arp;
    g_CpsState.lan_buflen = cfg->lan_buflen;
    if (cfg->dhcp_cb)
        g_CpsState.dhcp_cb = cfg->dhcp_cb;
    else
        g_CpsState.dhcp_cb = AT1_U32(FUN_02021098);
    if (cfg->link_cb)
        g_CpsState.link_cb = cfg->link_cb;
    else
        g_CpsState.link_cb = AT1_U32(FUN_0202109c);
    g_CpsState.dns0 = cfg->dns0;
    g_CpsState.dns1 = cfg->dns1;
    g_CpsState.dhcp_ip = 0;
    g_CpsState.gateway_a = 0;
    g_CpsState.ephem_port = AT1_U16(At1_CpsRand32(&g_CpsState.rng, 3976) + 1024);
    OS_GetMacAddress(g_CpsMacAddrBuf);
    g_CpsState.shutting_down = 0;
    AT1_OS_CREATE_THREAD_FULL(g_CpsRxThread, FUN_02023e14, 0, g_CpsRxStack, 0x800, g_CpsThreadPrio);
    AT1_OS_CREATE_THREAD_FULL(g_CpsTxThread, FUN_02024a78, 0, g_CpsTxStack, 0x800, g_CpsThreadPrio);
    OS_WakeupThreadDirectSingle(g_CpsRxThread);
    OS_WakeupThreadDirectSingle(g_CpsTxThread);
}
