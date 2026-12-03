// FUN_020254c4 - readable. matched: src/arm9/FUN_020254c4.c
/* Run a DHCP negotiation over UDP ports 68->67 with up to 4 retries; returns 1 on lease acquired. */
#include "psz_nns_arm_v3.h"

s32 CPSi_DhcpNegotiate(void)
{
    s32 status;
    s32 attempt;

    CPS_SocReset();
    CPS_SocUse();
    CPS_SocBind(CPS_DHCP_CLIENT_PORT, CPS_DHCP_SERVER_PORT, CPS_IPV4_BROADCAST);
    for (attempt = 0; attempt < CPS_DHCP_MAX_RETRIES; attempt++) {
        status = CPSi_DhcpExchange(CPSi_DhcpBuildDiscover(), attempt);
        if (status == 1)
            break;
    }
    CPS_SocRelease();
    return status == 1;
}
