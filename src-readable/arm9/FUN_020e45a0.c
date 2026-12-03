// FUN_020e45a0 - readable. matched: src/arm9/FUN_020e45a0.c
/* Dispatch unrecognized GT2 UDP packets to QR2 query parsing or ServerBrowser NATNeg. */
#include "psz_upper_v6.h"

s32 DwcMatch_HandleUnrecognizedUdp(s32 unused_sock, s32 src_ip, s32 src_port, u8 *packet_buf, s32 packet_len)
{
    DwcUdpSockAddr from_addr;
    u8 first_byte;
    if (packet_len == 0 || packet_buf == 0)
        return 0;
    Upper6_CpuFill32(0, &from_addr, sizeof(from_addr));
    from_addr.family = DWC_MATCH_UDP_AF_INET;
    from_addr.addr = src_ip;
    from_addr.port = UPPER6_BYTESWAP16(src_port);
    first_byte = packet_buf[0];
    if ((first_byte == DWC_MATCH_UDP_QR2_PREFIX_0 && packet_buf[1] == DWC_MATCH_UDP_QR2_PREFIX_1)
        || first_byte == DWC_MATCH_UDP_QR2_BACKSLASH) {
        if (Upper6_DwcMatch_GetCtrl()->qr2_handle)
            Upper6_Qr2_ParseQuery(Upper6_DwcMatch_GetCtrl()->qr2_handle, packet_buf, packet_len, &from_addr);
    } else if (Upper6_MemCmp(packet_buf, g_DwcNatNegMagic, DWC_MATCH_UDP_NN_MAGIC_LEN) == 0)
        Upper6_Sb_ProcessUdpPacket(packet_buf, packet_len, &from_addr);
    else if (first_byte == DWC_MATCH_UDP_QR2_PREFIX_0) {
        if (unused_sock)
            return 0;
        return 0;
    } else
        return 0;
    return 1;
}
