// FUN_020a984c - readable. matched: src/arm9/FUN_020a984c.c
/* Apply a scroll delta to the chat history ring when in bounds and mark the view dirty. */
#include <psz_ui_v2.h>

void ChatHistoryRing_Scroll(ChatHistoryRing *ring, s32 delta)
{
    if (ChatHistoryRing_CanScroll(ring, delta)) {
        ring->scroll_offset += delta;
        ring->dirty_flag = 1;
    }
}
