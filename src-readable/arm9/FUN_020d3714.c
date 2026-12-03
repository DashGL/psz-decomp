// FUN_020d3714 - readable. matched: src/arm9/FUN_020d3714.c
/* Map an internal GT2 connection state value to the public GT2ConnectionState enum. */
#include "psz_upper_v3.h"

s32 Gt2_GetConnectionState(const Gti2Connection *conn)
{
    s32 internal_state = conn->state;
    if (internal_state < GTI2_CONN_STATE_CONNECTED)
        return GTI2_PUBLIC_STATE_CONNECTING;
    if (internal_state == GTI2_CONN_STATE_CONNECTED)
        return GTI2_PUBLIC_STATE_CONNECTED;
    if (internal_state == GTI2_CONN_STATE_CLOSING)
        return GTI2_PUBLIC_STATE_CLOSING;
    return GTI2_PUBLIC_STATE_CLOSED;
}
