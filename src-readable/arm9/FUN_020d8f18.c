// FUN_020d8f18 - readable. matched: src/arm9/FUN_020d8f18.c
/* Append a server pointer to a ServerBrowsing server list and notify the list callback. */
#include "psz_upper_v5.h"

void SbServerList_AppendServer(SbServerList *list, void *server, ...)
{
    GsArray_Append(list->servers, &server);
    list->list_callback(list, SB_LIST_EVENT_ADDED, server, list->instance);
}
