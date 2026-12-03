// FUN_020d86d8 - readable. matched: src/arm9/FUN_020d86d8.c
/* Set the intrusive next-server link word on a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

void SbServer_SetNext(SbServer *server, s32 next_server)
{
    server->next = next_server;
}
