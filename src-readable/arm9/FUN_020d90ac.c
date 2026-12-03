// FUN_020d90ac - readable. matched: src/arm9/FUN_020d90ac.c
/* Allocate a ServerBrowsing server list's pointer array and reset its dead-server list. */
#include "psz_upper_v3.h"

void SbServerList_InitArrays(SbServerList *list)
{
    list->servers = GsArray_New(4, SB_SERVER_LIST_INIT_CAP, 0);
    list->dead_list = 0;
}
