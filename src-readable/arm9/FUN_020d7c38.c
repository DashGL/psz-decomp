// FUN_020d7c38 - readable. matched: src/arm9/FUN_020d7c38.c
/* Clear both the FIFO and pending server queues on a ServerBrowsing query engine. */
#include "psz_upper_v3.h"

void SbQueryEngine_Halt(SbQueryEngine *engine)
{
    SbQueryQueue_Clear(&engine->fifo_list);
    SbQueryQueue_Clear(&engine->pending_list);
}
