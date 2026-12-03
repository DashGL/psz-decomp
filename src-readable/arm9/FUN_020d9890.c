// FUN_020d9890 - readable. matched: src/arm9/FUN_020d9890.c
/* Halt, clear, and release all resources owned by a ServerBrowsing server list. */
#include "psz_upper_v3.h"

void SbServerList_Cleanup(SbServerList *list)
{
    SbServerList_Halt(list);
    SbServerList_Clear(list);
    SbServer_CleanupKeyTable(list);
    if (list->servers)
        GsArray_Free(list->servers);
    list->servers = 0;
}
