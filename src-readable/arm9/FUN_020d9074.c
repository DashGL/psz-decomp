// FUN_020d9074 - readable. matched: src/arm9/FUN_020d9074.c
/* Move all active servers to the dead list, clear the array, and free dead servers. */
#include "psz_upper_v5.h"

void SbServerList_Clear(SbServerList *list)
{
    s32 server_count = GsArray_GetLength(list->servers);
    s32 idx = 0;
    for (; idx < server_count; idx++)
        SbServerList_PushDeadServer(list, UPPER5_DEREF_PTR(GsArray_Nth(list->servers, idx)));
    GsArray_Clear(list->servers);
    SbServerList_FreeDeadServers(list);
}
