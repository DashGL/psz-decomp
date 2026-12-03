// FUN_02025618 - readable. matched: src/arm9/FUN_02025618.c
/* Construct and transmit a DHCPRELEASE packet to the active DHCP server. */
#include "psz_nns_arm_v3.h"

void CPSi_DhcpRelease(void)
{
    u8 *pkt_buf;
    u8 *cursor;

    CPS_SocReset();
    CPS_SocUse();
    CPS_SocBind(CPS_DHCP_CLIENT_PORT, CPS_DHCP_SERVER_PORT, g_CpsStateDat.dhcp_ip);
    pkt_buf = NNS3_VOLATILE_U8_PTR(g_CpsDhcpPktBuf);
    cursor = CPSi_DhcpBuildMessage(pkt_buf, CPS_DHCP_MSG_RELEASE, 0);
    *cursor++ = CPS_DHCP_OPT_END;
    cursor = CPSi_PadPacketBuffer(0, CPS_DHCP_MIN_PKT_LEN, cursor, NNS3_U32(cursor - pkt_buf));
    CPSi_UdpSendPacket(pkt_buf, NNS3_S32(cursor - pkt_buf));
    CPS_SocRelease();
}
