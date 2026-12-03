// FUN_020d7be8 - readable. matched: src/arm9/FUN_020d7be8.c
/* Initialize a ServerBrowsing query engine, open its UDP socket, and reset active/pending queues. */
#include "psz_upper_v8.h"

void Sb_QueryEngineInit(SbQueryEngine *qe, s32 max_updates, s32 query_ver, s32 skip_avail_check, void *callback, void *instance)
{
    if (skip_avail_check || g_GsAvailabilityCheckOk == 1) {
        Gs_SocketStartUp();
        qe->query_version = query_ver;
        qe->max_updates = max_updates;
        qe->query_from_key = 0;
        qe->list_callback = callback;
        qe->instance = instance;
        qe->my_local_ip = 0;
        qe->sock = Gs_SocketCreate(2, 2, 0);
        Sb_QueryQueueInit(&qe->pending_list);
        Sb_QueryQueueInit(&qe->active_list);
    }
}
