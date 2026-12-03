// FUN_020d9030 - readable. matched: src/arm9/FUN_020d9030.c
/* Return the server pointer at the requested index from a ServerBrowsing server list. */
#include "psz_upper_v3.h"

void *SbServerList_GetServer(SbServerList *list, s32 index)
{
    return UPPER_ARRAY_NTH_PTR(list->servers, index);
}
