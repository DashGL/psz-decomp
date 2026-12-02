// FUN_020a9830 - readable. matched: src/arm9/FUN_020a9830.c
/* Return the current number of stored entries in the chat history ring. */
#include <psz_ui_v2.h>

s32 ChatHistoryRing_GetCount(ChatHistoryRing *ring)
{
    return ring->entry_count;
}
