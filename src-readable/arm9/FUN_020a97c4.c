// FUN_020a97c4 - readable. matched: src/arm9/FUN_020a97c4.c
/* Resolve a logical visible row index into its backing circular buffer entry pointer. */
#include <psz_ui_v2.h>

ChatHistoryEntry *ChatHistoryRing_GetSlot(ChatHistoryRing *ring, s32 row_idx)
{
    s32 ring_cap = ring->capacity;
    s32 mapped_slot;

    if (ring->entry_count < CHAT_RING_VISIBLE_ROWS)
        mapped_slot = (row_idx + ring_cap + 1) % ring_cap;
    else
        mapped_slot = (ring_cap + (row_idx + ring->head_index) - 2) % ring_cap;
    return &ring->entries[mapped_slot];
}
