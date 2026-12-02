// FUN_020a97f8 - readable. matched: src/arm9/FUN_020a97f8.c
/* Advance the chat history ring head, copy a 772-byte entry, and mark the ring dirty. */
#include <psz_ui_v2.h>

void ChatHistoryRing_PushEntry(ChatHistoryRing *ring, const void *src_entry)
{
    s32 next_slot = (ring->head_index + 1 + ring->capacity) % ring->capacity;

    ring->head_index = next_slot;
    MI_CpuCopyFast(src_entry, &ring->entries[next_slot], CHAT_RING_ENTRY_BYTES);
    if (ring->entry_count < ring->capacity)
        ring->entry_count++;
    ring->dirty_flag = 1;
}
