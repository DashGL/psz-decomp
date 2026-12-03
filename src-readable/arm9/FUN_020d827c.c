// FUN_020d827c - readable. matched: src/arm9/FUN_020d827c.c
/* Return a ServerBrowsing server's private query port converted to host byte order. */
#include "psz_upper_v3.h"

u16 SbServer_GetPrivateQueryPort(SbServer *server)
{
    s32 raw_port = server->private_port;
    return UPPER_BSWAP16(raw_port);
}
