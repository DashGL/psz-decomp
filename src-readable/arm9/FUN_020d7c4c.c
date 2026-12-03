// FUN_020d7c4c - readable. matched: src/arm9/FUN_020d7c4c.c
/* Close a ServerBrowsing query engine's socket and clear both of its query queues. */
#include "psz_upper_v3.h"

void SbQueryEngine_Shutdown(SbQueryEngine *engine)
{
    GsSocket_Close(engine->query_socket);
    engine->query_socket = -1;
    SbQueryQueue_Clear(&engine->fifo_list);
    SbQueryQueue_Clear(&engine->pending_list);
}
