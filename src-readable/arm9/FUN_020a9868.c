// FUN_020a9868 - readable. matched: src/arm9/FUN_020a9868.c
/* Return 1 when the chat history ring has more than 3 entries and can scroll by delta. */
#include <psz_ui_v2.h>

s32 ChatHistoryRing_CanScroll(ChatHistoryRing *ring, s32 delta)
{
    s32 total_rows = ring->entry_count;

    if (total_rows > CHAT_RING_VISIBLE_ROWS) {
        if (delta > 0) {
            if (ring->scroll_offset < total_rows - CHAT_RING_VISIBLE_ROWS)
                return 1;
        } else if (ring->scroll_offset + delta >= 0)
            return 1;
    }
    return 0;
}
