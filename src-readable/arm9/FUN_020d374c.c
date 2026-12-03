// FUN_020d374c - readable. matched: src/arm9/FUN_020d374c.c
/* Return the underlying handle stored at offset 0 of a GT2 socket. */
#include "psz_upper_v1.h"

s32 Gt2_GetSocketHandle(Gt2Socket *sock)
{
    return sock->handle;
}
