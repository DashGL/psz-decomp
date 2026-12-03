// FUN_020d903c - readable. matched: src/arm9/FUN_020d903c.c
/* Free every server linked on a ServerBrowsing list's deferred dead-server list. */
#include "psz_upper_v5.h"

void SbServerList_FreeDeadServers(SbServerList *list)
{
    void *node = list->dead_list;
    if (node) {
        void *to_free = node;
        while (node) {
            node = SbServer_GetNextLink(node);
            SbServer_Free(&to_free);
            to_free = node;
        }
        list->dead_list = 0;
    }
}
