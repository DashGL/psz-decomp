// FUN_02021ad8 - readable. matched: src/arm9/FUN_02021ad8.c
/* Construct and broadcast a 42-byte Ethernet ARP request packet for the target IPv4 address. */
#include "psz_nns_arm_v4.h"

void CPSi_SendArpRequest(u32 target_ip)
{
    CpsArpFrame4 frame;
    u32 local_ip;
    u16 src_hi, src_lo, dst_hi, dst_lo;

    MI_CpuFill8(&frame, 0, CPS_ARP_FRAME_LEN);
    MI_CpuFill8(&frame, 0xff, CPS_ETH_MAC_BYTES);
    MI_CpuCopy8(g_CpsLocalMac, frame.src_mac, CPS_ETH_MAC_BYTES);
    frame.ethertype = CPS_ETH_TYPE_ARP_BE;
    frame.htype_lo = 1;
    frame.oper_lo = 1;
    frame.ptype_hi = 8;
    frame.hlen_plen = CPS_ARP_HLEN_PLEN_BE;
    MI_CpuCopy8(g_CpsLocalMac, frame.sender_mac, CPS_ETH_MAC_BYTES);
    local_ip = g_CpsState4.my_ip;
    dst_hi = NNS4_HI16(target_ip);
    dst_lo = NNS4_LO16(target_ip);
    src_hi = NNS4_HI16(local_ip);
    src_lo = NNS4_LO16(local_ip);
    frame.sender_ip_hi = NNS4_SWAP16_U(src_hi);
    frame.sender_ip_lo = NNS4_SWAP16_U(src_lo);
    frame.target_ip_hi = NNS4_SWAP16_U(dst_hi);
    frame.target_ip_lo = NNS4_SWAP16_U(dst_lo);
    CPSi_SendLinkFrame4(&frame, CPS_ARP_FRAME_LEN, 0, 0);
}
