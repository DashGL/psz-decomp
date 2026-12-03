// FUN_020d3828 - readable. matched: src/arm9/FUN_020d3828.c
/* Send a 2-byte GT2 application keep-alive control message on a connection. */
#include "psz_upper_v1.h"

s32 Gti2_SendKeepAlive(void *conn)
{
    return Gti2_SendAppMessage(conn, GTI2_APP_MSG_KEEPALIVE_TYPE, GTI2_APP_MSG_KEEPALIVE_LEN);
}
