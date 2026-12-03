// FUN_020d8244 - readable. matched: src/arm9/FUN_020d8244.c
/* Return the public IPv4 address of a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

s32 SbServer_GetPublicAddress(SbServer *server)
{
    return server->public_ip;
}
