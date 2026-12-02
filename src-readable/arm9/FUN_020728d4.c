// FUN_020728d4 - readable. matched: src/arm9/FUN_020728d4.c
/* Return a pointer to the ActionEntry at slot_idx, or NULL if out of bounds. */
#include <psz_action_ui.h>

ActionEntry *ActionEntryPool_GetEntry(ActionEntryPool *pool, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < pool->capacity)
        return &pool->entries[slot_idx];
    return 0;
}
