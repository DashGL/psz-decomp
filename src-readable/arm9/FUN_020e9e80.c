// FUN_020e9e80 - readable. matched: src/arm9/FUN_020e9e80.c
/* Return the remaining GT2 buffer free space for an AID minus 519 bytes of overhead. */
#include "psz_upper_v4.h"

u32 DwcTransport_GetSendFreeSpace(u32 aid)
{
    u32 free_bytes = Upper4_Gt2_GetInBufFreeSpace(Upper4_DwcConn_GetByAid(aid)) - DWC_TRANSPORT_FREE_SPACE_PAD;
    if (UPPER4_TO_S32(free_bytes) > 0)
        return free_bytes;
    return 0;
}
