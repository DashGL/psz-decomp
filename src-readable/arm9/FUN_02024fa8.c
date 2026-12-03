// FUN_02024fa8 - readable. matched: src/arm9/FUN_02024fa8.c
/* Build and transmit a DHCP DISCOVER packet, returning its generated transaction ID. */
#include "psz_nns_arm_v4.h"

u32 CPSi_DhcpBuildDiscover(void)
{
    u32 xid;
    u8 *pkt_base = g_CpsDhcpPktBuf4;
    u8 *cursor = CPSi_DhcpBuildMessage(NNS4_PTR(pkt_base), CPS_DHCP_MSG_DISCOVER, &xid);

    if (g_CpsState4.dhcp_offered_ip) {
        cursor[0] = CPS_DHCP_OPT_REQ_IP;
        cursor[1] = SOC_IPV4_ADDR_LEN;
        cursor[2] = NNS4_U8(NNS4_HI16(g_CpsState4.dhcp_offered_ip) >> 8);
        cursor[3] = NNS4_U8(g_CpsState4.dhcp_offered_ip >> 16);
        cursor[4] = NNS4_U8(NNS4_LO16(g_CpsState4.dhcp_offered_ip) >> 8);
        cursor[5] = NNS4_U8(g_CpsState4.dhcp_offered_ip);
        cursor += 6;
    }
    *cursor = CPS_DHCP_OPT_END_V4;
    cursor = CPSi_PadPacketBuffer4(0, CPS_DHCP_MIN_PACKET_LEN, cursor + 1, NNS4_PTR_DIFF(cursor + 1, pkt_base));
    CPS_SocWrite(pkt_base, NNS4_PTR_DIFF(cursor, pkt_base));
    return xid;
}
