// FUN_02023fc8 - readable. matched: src/arm9/FUN_02023fc8.c
/* Bind local port, remote port, and remote IP (mapping loopback to host IP) on the current socket. */
#include "psz_nns_arm_v3.h"

void CPS_SocBind(u16 local_port, u16 remote_port, u32 remote_ip)
{
    CpsSoc *soc = g_OsThreadInfoD.current->cps_soc;

    if (!soc)
        return;
    if (remote_ip == CPS_IPV4_LOOPBACK)
        remote_ip = g_CpsState.my_ip;
    soc->remote_port = soc->remote_port_bound = remote_port;
    soc->remote_ip = soc->remote_ip_bound = remote_ip;
    if (local_port) {
        soc->local_port = local_port;
        return;
    }
    soc->local_port = CPSi_AllocEphemeralPort();
}
