// FUN_020d86e0 - readable. matched: src/arm9/FUN_020d86e0.c
/* Return the status flag byte from a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

s32 SbServer_GetFlags(SbServer *server)
{
    return server->flags;
}
