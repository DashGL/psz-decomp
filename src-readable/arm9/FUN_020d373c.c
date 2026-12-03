// FUN_020d373c - readable. matched: src/arm9/FUN_020d373c.c
/* Return the remote port number of a GT2 connection. */
#include "psz_upper_v1.h"

s32 Gt2_GetRemotePort(Gt2Connection *conn)
{
    return conn->remote_port;
}
