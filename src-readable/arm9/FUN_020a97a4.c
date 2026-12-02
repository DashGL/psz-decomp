// FUN_020a97a4 - readable. matched: src/arm9/FUN_020a97a4.c
/* Release the chat history ring buffer if allocated and free the ring object. */
#include <psz_ui_v2.h>

ChatHistoryRing *ChatHistoryRing_Delete(ChatHistoryRing *ring)
{
    ring->vtable = g_ChatHistoryRingVtable;
    if (ring->entries)
        psz_delete_buf(ring->entries);
    psz_delete(ring);
    return ring;
}
