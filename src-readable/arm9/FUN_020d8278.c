// FUN_020d8278 - readable. matched: src/arm9/FUN_020d8278.c
/* Return the private IPv4 address of a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

s32 SbServer_GetPrivateAddress(SbServer *server)
{
    return server->private_ip;
}
