// FUN_02072a70 - readable. matched: src/arm9/FUN_02072a70.c
/* Count how many entries in an ActionEntryPool match the given entry_key. */
#include <psz_action_ui.h>

int ActionEntryPool_CountByKey(ActionEntryPool *pool, u32 target_key)
{
    int match_count = 0;
    int entry_idx;

    for (entry_idx = 0; entry_idx < pool->capacity; entry_idx++) {
        ActionEntry *entry = ActionEntryPool_GetEntry(pool, entry_idx);

        if (entry->entry_key == target_key)
            match_count++;
    }
    return match_count;
}
