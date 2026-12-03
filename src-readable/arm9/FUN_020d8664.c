// FUN_020d8664 - readable. matched: src/arm9/FUN_020d8664.c
/* Return the measured ping value of a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

s32 SbServer_GetPing(SbServer *server)
{
    return server->ping;
}
