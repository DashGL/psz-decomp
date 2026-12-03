// FUN_020d8fc8 - readable. matched: src/arm9/FUN_020d8fc8.c
/* Push a removed server onto the head of a ServerBrowsing server list's dead-server chain. */
#include "psz_upper_v3.h"

void SbServerList_PushDeadServer(SbServerList *list, void *server)
{
    void *prev_dead = list->dead_list;
    if (!prev_dead)
        SbServer_SetNextLink(server, 0);
    else
        SbServer_SetNextLink(server, prev_dead);
    list->dead_list = server;
}
