// FUN_020e99a0 - readable. matched: src/arm9/FUN_020e99a0.c
/* Copy an 8-byte transport header and return its type if magic matches 'DT', else 0. */
#include "psz_upper_v4.h"

u16 DwcTransport_ParseHeaderType(const void *packet)
{
    u16 header_words[4];
    MI_CpuCopy8(packet, header_words, DWC_TRANSPORT_HDR_SHORT_LEN);
    if (Upper4_MemCmp(&header_words[3], g_DwcTransportMagic, DWC_TRANSPORT_HDR_MAGIC_LEN) == 0)
        return header_words[2];
    return 0;
}
