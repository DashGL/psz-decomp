// FUN_020a9834 - readable. matched: src/arm9/FUN_020a9834.c
/* Return the scrolled chat history entry for a visible row index, or NULL if out of range. */
#include <psz_ui_v2.h>

ChatHistoryEntry *ChatHistoryRing_GetVisibleEntry(ChatHistoryRing *ring, s32 row_idx)
{
    if (row_idx < ring->entry_count)
        return ChatHistoryRing_GetSlot(ring, row_idx - ring->scroll_offset);
    return 0;
}
