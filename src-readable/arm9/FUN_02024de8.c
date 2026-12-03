// FUN_02024de8 - readable. matched: src/arm9/FUN_02024de8.c
/* Populate a BOOTP/DHCP header, generate a random XID, and append standard client DHCP options. */
#include "psz_nns_arm_v4.h"

u8 *CPSi_DhcpBuildMessage(CpsDhcpPacket4 *pkt_buf, u8 msg_type, u32 *out_xid)
{
    u32 xid;

    MI_CpuFill8(pkt_buf, 0, CPS_DHCP_FIXED_HDR_SIZE);
    pkt_buf->op_htype = CPS_DHCP_BOOT_REQUEST_ETHER_BE;
    pkt_buf->hlen = CPS_ETH_MAC_BYTES;
    g_CpsState4.rng_state = g_CpsState4.rng_mul * g_CpsState4.rng_state + g_CpsState4.rng_add;
    xid = NNS4_U32(g_CpsState4.rng_state >> 32);
    if (out_xid)
        *out_xid = xid;
    pkt_buf->xid_hi = NNS4_SWAP16_U(NNS4_HI16(xid));
    pkt_buf->xid_lo = NNS4_SWAP16_U(NNS4_LO16(xid));
    pkt_buf->ciaddr_hi = NNS4_SWAP16_U(NNS4_HI16(g_CpsState4.my_ip));
    pkt_buf->ciaddr_lo = NNS4_SWAP16_U(NNS4_LO16(g_CpsState4.my_ip));
    MI_CpuCopy8(g_CpsLocalMac, pkt_buf->chaddr, CPS_ETH_MAC_BYTES);
    pkt_buf->magic_hi = CPS_DHCP_MAGIC_HI_BE;
    pkt_buf->magic_lo = CPS_DHCP_MAGIC_LO_BE;
    pkt_buf->opt_msgtype_len = CPS_DHCP_OPT_MSGTYPE_LEN_BE;
    pkt_buf->opt_msgtype = msg_type;
    pkt_buf->opt_client_id = CPS_DHCP_OPT_CLIENT_ID;
    pkt_buf->opt_client_len = CPS_DHCP_OPT_CLIENT_ID_LEN;
    pkt_buf->opt_client_hwtype = 1;
    MI_CpuCopy8(g_CpsLocalMac, pkt_buf->opt_client_mac, CPS_ETH_MAC_BYTES);
    pkt_buf->opt_hostname = CPS_DHCP_OPT_HOSTNAME;
    pkt_buf->opt_hostname_len = CPS_DHCP_OPT_HOSTNAME_LEN;
    MI_CpuCopy8(k_CpsDhcpHostName, pkt_buf->opt_hostname_val, CPS_DHCP_OPT_HOSTNAME_LEN);
    pkt_buf->opt_param_req = CPS_DHCP_OPT_PARAM_REQ;
    pkt_buf->opt_param_len = 3;
    pkt_buf->opt_param_subnet = CPS_DHCP_OPT_SUBNET_MASK;
    pkt_buf->opt_param_router = CPS_DHCP_OPT_ROUTER;
    pkt_buf->opt_param_dns = CPS_DHCP_OPT_DNS;
    return pkt_buf->opt_tail;
}
