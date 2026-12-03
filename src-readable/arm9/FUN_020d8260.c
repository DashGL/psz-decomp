// FUN_020d8260 - readable. matched: src/arm9/FUN_020d8260.c
/* Return the public query port of a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

s32 SbServer_GetPublicPort(SbServer *server)
{
    return server->public_port;
}
