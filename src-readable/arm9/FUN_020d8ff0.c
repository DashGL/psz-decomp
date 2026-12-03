// FUN_020d8ff0 - readable. matched: src/arm9/FUN_020d8ff0.c
/* Notify removal, remove a server by index, and queue it on the dead-server list. */
#include "psz_upper_v5.h"

void SbServerList_RemoveServer(SbServerList *list, s32 index)
{
    void *server = UPPER5_DEREF_PTR(GsArray_Nth(list->servers, index));
    list->list_callback(list, SB_LIST_EVENT_REMOVED, server, list->instance);
    GsArray_RemoveAt(list->servers, index);
    SbServerList_PushDeadServer(list, server);
}
