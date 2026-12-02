// FUN_02072930 - readable. matched: src/arm9/FUN_02072930.c
/* Release all entries in an ActionEntryPool matching both category and entry_key. */
#include <psz_action_ui.h>

void ActionEntryPool_RemoveByKey(ActionEntryPool *pool, s32 category, u32 entry_key)
{
    int entry_idx;

    for (entry_idx = 0; entry_idx < pool->capacity; entry_idx++) {
        ActionEntry *entry = ActionEntryPool_GetEntry(pool, entry_idx);

        if (entry->category == category && entry->entry_key == entry_key)
            ActionEntryPool_ReleaseEntry(pool, entry);
    }
}
