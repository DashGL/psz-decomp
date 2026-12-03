// FUN_020d7fdc - readable. matched: src/arm9/FUN_020d7fdc.c
/* Start pending server queries up to the query engine's maximum concurrent limit. */
#include "psz_upper_v5.h"

void SbQueryEngine_PumpPending(SbQueryEngine *engine)
{
    while (engine->active_count < engine->max_updates && engine->pending_list.count > 0) {
        void *server = SbQueryQueue_PopFront(&engine->pending_list);
        SbQueryEngine_BeginUpdate(engine, server);
    }
}
