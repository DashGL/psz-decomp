// FUN_020d3738 - readable. matched: src/arm9/FUN_020d3738.c
/* Return the remote IPv4 address of a GT2 connection. */
#include "psz_upper_v1.h"

s32 Gt2_GetRemoteIP(Gt2Connection *conn)
{
    return conn->remote_ip;
}
