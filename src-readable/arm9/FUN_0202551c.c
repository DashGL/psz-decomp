// FUN_0202551c - readable. matched: src/arm9/FUN_0202551c.c
/* Attempt DHCP lease renewal or rebind over UDP and compute the next wait duration. */
#include "psz_nns_arm_v4.h"

s32 CPSi_DhcpRenewLease(u32 *out_wait_sec, s32 renew_state)
{
    s32 status;
    s32 attempt;

    CPS_SocReset4();
    CPS_SocUse4();
    if (renew_state == CPS_DHCP_STATE_RENEW)
        CPS_SocBind4(CPS_DHCP_CLIENT_PORT_V4, CPS_DHCP_SERVER_PORT_V4, g_CpsState4.dhcp_server_ip);
    else
        CPS_SocBind4(CPS_DHCP_CLIENT_PORT_V4, CPS_DHCP_SERVER_PORT_V4, CPS_IPV4_BROADCAST_V4);
    for (attempt = 0; attempt < CPS_DHCP_RENEW_TRIES; attempt++) {
        status = CPSi_DhcpExchange4(CPSi_DhcpBuildRequest(renew_state), attempt);
        if (status)
            break;
    }
    CPS_SocRelease4();
    if (status == CPS_DHCP_RENEW_ACK) {
        *out_wait_sec = NNS4_VOLATILE_U32(g_CpsState4.dhcp_lease_sec) >> 1;
        g_CpsState4.dhcp_renew_interval = (NNS4_VOLATILE_U32(g_CpsState4.dhcp_lease_sec) * 3) >> 3;
        return 1;
    }
    {
        u32 next_wait = (g_CpsState4.dhcp_renew_interval >>= 1);

        *out_wait_sec = next_wait;
        switch (renew_state) {
        case CPS_DHCP_STATE_RENEW:
            if (next_wait < CPS_DHCP_RENEW_MIN_WAIT_SEC) {
                *out_wait_sec = 1;
                g_CpsState4.dhcp_renew_interval = g_CpsState4.dhcp_lease_sec >> 3;
            }
            break;
        case CPS_DHCP_STATE_REBIND:
            if (next_wait < CPS_DHCP_RENEW_MIN_WAIT_SEC)
                *out_wait_sec = 1;
            break;
        }
    }
    return 0;
}
