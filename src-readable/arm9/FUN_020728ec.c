// FUN_020728ec - readable. matched: src/arm9/FUN_020728ec.c
/* Release every entry currently allocated in an ActionEntryPool. */
#include <psz_action_ui.h>

void ActionEntryPool_ClearAll(ActionEntryPool *pool)
{
    int entry_idx;

    for (entry_idx = 0; entry_idx < pool->capacity; entry_idx++)
        ActionEntryPool_ReleaseEntry(pool, ActionEntryPool_GetEntry(pool, entry_idx));
}
