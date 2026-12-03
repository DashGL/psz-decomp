// FUN_020d8264 - readable. matched: src/arm9/FUN_020d8264.c
/* Return non-zero if a ServerBrowsing server record advertises a private IP address. */
#include "psz_upper_v3.h"

s32 SbServer_HasPrivateAddress(const SbServer *server)
{
    return (server->flags & SB_SERVER_FLAG_PRIVATE_IP) == SB_SERVER_FLAG_PRIVATE_IP;
}
