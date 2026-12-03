// FUN_020d9930 - readable. matched: src/arm9/FUN_020d9930.c
/* Compute the serialized byte length of a server entry header from its option flags. */
#include "psz_upper_v5.h"

u32 SbServer_CalcPacketSize(u32 pkt_flags)
{
    u32 pkt_size = SB_PKT_MIN_LEN;
    if (pkt_flags & SB_PKT_FLAG_PRIVATE_IP)
        pkt_size += 4;
    if (pkt_flags & SB_PKT_FLAG_ICMP_IP)
        pkt_size += 4;
    if (pkt_flags & SB_PKT_FLAG_NONSTANDARD_PORT)
        pkt_size += 2;
    if (pkt_flags & SB_PKT_FLAG_PRIVATE_PORT)
        pkt_size += 2;
    return pkt_size;
}
