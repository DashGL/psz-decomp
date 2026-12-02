// FUN_02072964 - readable. matched: src/arm9/FUN_02072964.c
/* Release all unlocked entries in an ActionEntryPool matching the given category. */
#include <psz_action_ui.h>

void ActionEntryPool_RemoveUnlocked(ActionEntryPool *pool, s32 category)
{
    int entry_idx;

    for (entry_idx = 0; entry_idx < pool->capacity; entry_idx++) {
        ActionEntry *entry = ActionEntryPool_GetEntry(pool, entry_idx);

        if (entry->category == category
            && ActionUi_TestBitEnum(entry->entry_flags, ACTION_ENTRY_FLAG_LOCKED) == ACTION_UI_FALSE)
            ActionEntryPool_ReleaseEntry(pool, entry);
    }
}
