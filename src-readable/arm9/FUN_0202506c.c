// FUN_0202506c - readable. matched: src/arm9/FUN_0202506c.c
/* Build and send a DHCP REQUEST packet, appending requested-IP and server-ID on initial request. */
#pragma opt_propagation off
#include "psz_nns_arm_v4.h"

u32 CPSi_DhcpBuildRequest(s32 renew_mode)
{
    u32 xid;
    u8 *pkt_base = g_CpsDhcpPktBuf4;
    u8 *cursor = CPSi_DhcpBuildMessage(NNS4_PTR(pkt_base), CPS_DHCP_MSG_REQUEST, &xid);

    if (!renew_mode) {
        cursor[0] = CPS_DHCP_OPT_REQ_IP;
        cursor[1] = SOC_IPV4_ADDR_LEN;
        cursor[2] = NNS4_U8(NNS4_HI16_HI8(NNS4_VOLATILE_U32(g_CpsState4.dhcp_offered_ip)));
        cursor[3] = NNS4_U8(NNS4_VOLATILE_U32(g_CpsState4.dhcp_offered_ip) >> 16);
        cursor[4] = NNS4_U8(NNS4_LO16_HI8(NNS4_VOLATILE_U32(g_CpsState4.dhcp_offered_ip)));
        cursor[5] = NNS4_U8(NNS4_VOLATILE_U32(g_CpsState4.dhcp_offered_ip));
        cursor[6] = CPS_DHCP_OPT_SERVER_ID;
        cursor[7] = SOC_IPV4_ADDR_LEN;
        cursor[8] = NNS4_U8(NNS4_HI16_HI8(NNS4_VOLATILE_U32(g_CpsState4.dhcp_server_ip)));
        cursor[9] = NNS4_U8(NNS4_VOLATILE_U32(g_CpsState4.dhcp_server_ip) >> 16);
        cursor[10] = NNS4_U8(NNS4_LO16_HI8(NNS4_VOLATILE_U32(g_CpsState4.dhcp_server_ip)));
        cursor[11] = NNS4_U8(NNS4_VOLATILE_U32(g_CpsState4.dhcp_server_ip));
        cursor += 12;
    }
    *cursor = CPS_DHCP_OPT_END_V4;
    cursor = CPSi_PadPacketBuffer4(0, CPS_DHCP_MIN_PACKET_LEN, cursor + 1, NNS4_PTR_DIFF(cursor + 1, pkt_base));
    CPS_SocWrite(pkt_base, NNS4_PTR_DIFF(cursor, pkt_base));
    return xid;
}
