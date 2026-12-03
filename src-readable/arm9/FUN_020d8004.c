// FUN_020d8004 - readable. matched: src/arm9/FUN_020d8004.c
/* Service active ServerBrowsing queries and notify completion when all finish. */
#include "psz_upper_v5.h"

void SbQueryEngine_Think(SbQueryEngine *engine)
{
    if (engine->active_count) {
        SbQueryEngine_ProcessSockets(engine, 0);
        SbQueryEngine_CheckTimeouts(engine);
        if (engine->pending_list.count > 0)
            SbQueryEngine_PumpPending(engine);
        if (!engine->active_count)
            engine->list_callback(engine, SB_QUERY_EVENT_DONE, 0, engine->instance);
    }
}
