// FUN_020d9a44 - readable. matched: src/arm9/FUN_020d9a44.c
/* Extract a server's 4-byte IPv4 address and 2-byte query port from a master packet. */
#include "psz_upper_v5.h"

void SbServer_ParseAddressAndPort(SbServerList *list, const u8 *pkt_data, s32 pkt_len, u8 *ip_out, Upper5VolatileBytePtr port_out)
{
    u32 pkt_flags;
    if (pkt_len < SB_PKT_MIN_LEN)
        return;
    pkt_flags = pkt_data[0];
    ip_out[0] = pkt_data[1];
    ip_out[1] = pkt_data[2];
    ip_out[2] = pkt_data[3];
    ip_out[3] = pkt_data[4];
    if (pkt_flags & SB_PKT_FLAG_NONSTANDARD_PORT) {
        u8 *port_bytes;
        if (pkt_len - SB_PKT_MIN_LEN < SB_PKT_PORT_LEN)
            return;
        port_bytes = port_out;
        port_bytes[0] = pkt_data[5];
        port_bytes[1] = pkt_data[6];
    } else
        UPPER5_WRITE_U16_UNALIGNED(port_out, list->default_query_port);
}
