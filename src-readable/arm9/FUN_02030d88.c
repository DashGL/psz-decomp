// FUN_02030d88 - readable. matched: src/arm9/FUN_02030d88.c
/* Free a stage object via the core allocator and return its original pointer. */
#include <psz_stage_col.h>

void *StageObj_DeleteSelf(void *stage_obj)
{
    psz_delete(stage_obj);
    return stage_obj;
}
