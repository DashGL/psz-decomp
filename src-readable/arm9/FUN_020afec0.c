// FUN_020afec0 - readable. matched: src/arm9/FUN_020afec0.c
/* Construct a saved-state pool, allocate count 772-byte constructed entries, and clear each entry. */
#include <psz_ui_v6.h>

SavedStatePool *SavedStatePool_Ctor(SavedStatePool *pool, s32 entry_count)
{
    s32 entry_idx;

    pool->vtable = g_SavedStatePoolVtbl;
    pool->capacity = entry_count;
    pool->active_count = 0;
    pool->entries = 0;
    pool->owns_entries = 1;
    pool->cursor = 0;
    pool->entries = UiV6_AllocZeroArray(entry_count, SAVED_STATE_ENTRY_BYTES, 0, UiV6_SavedStateEntryCtor, 0);
    for (entry_idx = 0; entry_idx < entry_count; entry_idx++)
        UiV6_SavedStateEntryReset(&pool->entries[entry_idx]);
    return pool;
}
