// FUN_020d3734 - readable. matched: src/arm9/FUN_020d3734.c
/* Return the local port number bound to a GT2 socket. */
#include "psz_upper_v1.h"

s32 Gt2_GetSocketPort(Gt2Socket *sock)
{
    return sock->port;
}
