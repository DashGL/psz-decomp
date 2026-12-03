// FUN_020d86dc - readable. matched: src/arm9/FUN_020d86dc.c
/* Store the status flag byte on a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

void SbServer_SetFlags(SbServer *server, s32 flags)
{
    server->flags = flags;
}
