// FUN_02022220 - readable. matched: src/arm9/FUN_02022220.c
/* Build an IPv4 pseudo-header and UDP header in the socket transmit buffer, checksum it, and send via IPv4. */
#include "psz_arm_tail_v1.h"

void CPSi_SendUdpDatagram(const void *payload, int len, At1CpsUdpSoc *soc)
{
    u16 *udp_hdr = AT1_CPS_UDP_HDR_PTR(soc);
    u16 word_val;
    u16 udp_len;
    u32 sum;

    word_val = AT1_U16(g_CpsMyIpWord >> 16);
    udp_hdr[-6] = AT1_BSWAP16(word_val);
    word_val = AT1_U16(g_CpsMyIpWord);
    udp_len = AT1_U16(len + 8);
    udp_hdr[-5] = AT1_BSWAP16(word_val);
    word_val = AT1_U16(soc->remote_ip >> 16);
    udp_hdr[-4] = AT1_BSWAP16(word_val);
    word_val = AT1_U16(soc->remote_ip);
    udp_hdr[-3] = AT1_BSWAP16(word_val);
    udp_hdr[-2] = CPS_UDP_PSEUDO_PROTO_BE;
    udp_hdr[2] = AT1_BSWAP16(udp_len);
    udp_hdr[-1] = udp_hdr[2];
    udp_hdr[1] = AT1_BSWAP16(soc->remote_port);
    udp_hdr[0] = AT1_BSWAP16(soc->local_port);
    udp_hdr[3] = 0;
    sum = CPSi_ChecksumPartial(udp_hdr - 6, 0x14, 0);
    sum = CPSi_ChecksumPartial(payload, len, sum);
    {
        u16 final_csum = CPSi_ChecksumFinish(AT1_U16(sum));
        udp_hdr[3] = AT1_BSWAP16(final_csum);
    }
    CPSi_SendIpv4Packet(udp_hdr, 8, payload, len, soc->remote_ip, CPS_IP_PROTO_UDP);
}
