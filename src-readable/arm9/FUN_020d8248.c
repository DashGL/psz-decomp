// FUN_020d8248 - readable. matched: src/arm9/FUN_020d8248.c
/* Return a ServerBrowsing server's public query port converted to host byte order. */
#include "psz_upper_v3.h"

u16 SbServer_GetPublicQueryPort(SbServer *server)
{
    s32 raw_port = server->public_port;
    return UPPER_BSWAP16(raw_port);
}
