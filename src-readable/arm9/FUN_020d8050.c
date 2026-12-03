// FUN_020d8050 - readable. matched: src/arm9/FUN_020d8050.c
/* Remove a server node from either the pending or FIFO queue of a query engine. */
#include "psz_upper_v3.h"

s32 SbQueryEngine_RemoveFromQueues(SbQueryEngine *engine, void *server_node)
{
    s32 removed = SbQueryQueue_Remove(&engine->pending_list, server_node);
    if (!removed)
        removed = SbQueryQueue_Remove(&engine->fifo_list, server_node);
    return removed;
}
