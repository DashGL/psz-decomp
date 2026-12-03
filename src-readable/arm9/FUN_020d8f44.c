// FUN_020d8f44 - readable. matched: src/arm9/FUN_020d8f44.c
/* Return the index of server in a ServerBrowsing server list, or -1 if absent. */
#include "psz_upper_v5.h"

s32 SbServerList_FindServer(SbServerList *list, void *server)
{
    s32 idx, server_count = GsArray_GetLength(list->servers);
    for (idx = 0; idx < server_count; idx++) {
        if (server == UPPER5_DEREF_PTR(GsArray_Nth(list->servers, idx)))
            return idx;
    }
    return -1;
}
