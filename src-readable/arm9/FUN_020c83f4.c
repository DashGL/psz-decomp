// FUN_020c83f4 - readable. matched: src/arm9/FUN_020c83f4.c
/* Query the GT2 connection state for a GameSpy Core peer endpoint by IP and port. */
#include "psz_upper_v7.h"

s32 GsCore_GetConnState(s32 remote_ip, u16 remote_port, s32 *out_state)
{
    GsCoreConnEntry lookup_key;
    s32 conn_idx;
    GsCoreState *core = GsCore_GetContext();
    if (!core->initialized) {
        *out_state = GS_CORE_CONN_CLOSED;
        return GS_CORE_ERR_STATE_NOT_INIT;
    }
    lookup_key.ip = remote_ip;
    lookup_key.port = remote_port;
    if ((conn_idx = GsArray_Search(core->conn_array, &lookup_key, UPPER7_FN_TO_VOIDPTR(GsCore_CompareEndpoint), 0, 0)) == -1) {
        *out_state = GS_CORE_CONN_CLOSED;
        return GS_CORE_ERR_OK;
    }
    *out_state = Gt2_GetConnectionState(((GsCoreConnEntry *)GsArray_Nth(core->conn_array, conn_idx))->gt2_conn);
    return GS_CORE_ERR_OK;
}
