// FUN_020c8824 - readable. matched: src/arm9/FUN_020c8824.c
/* Return remaining GT2 outgoing buffer space for a GameSpy Core peer endpoint, or 0 if not found. */
#include "psz_upper_v7.h"

s32 GsCore_GetFreeSendSpace(s32 remote_ip, u16 remote_port)
{
    GsCoreConnEntry lookup_key;
    GsCoreState *core = GsCore_GetContext();
    s32 conn_idx;
    if (!core->initialized)
        return 0;
    lookup_key.ip = remote_ip;
    lookup_key.port = remote_port;
    conn_idx = GsArray_Search(core->conn_array, &lookup_key, UPPER7_FN_TO_VOIDPTR(GsCore_CompareEndpoint), 0, 0);
    if (conn_idx != -1) {
        GsCoreConnEntry *entry = GsArray_Nth(core->conn_array, conn_idx);
        return Gt2_GetOutgoingBufFreeSpace(entry->gt2_conn);
    }
    return 0;
}
