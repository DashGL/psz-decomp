// FUN_020e99d0 - readable. matched: src/arm9/FUN_020e99d0.c
/* Return the byte size of a DWC transport header (12 bytes for types 2..4, else 8). */
#include "psz_upper_v4.h"

s32 DwcTransport_GetHeaderSize(s32 header_type)
{
    switch (header_type) {
    case 2:
    case 3:
    case 4:
        return DWC_TRANSPORT_HDR_LONG_LEN;
    default:
        return DWC_TRANSPORT_HDR_SHORT_LEN;
    }
}
