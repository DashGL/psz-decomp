// FUN_020a9788 - readable. matched: src/arm9/FUN_020a9788.c
/* Release the chat history ring buffer if allocated without freeing the ring struct. */
#include <psz_ui_v2.h>

ChatHistoryRing *ChatHistoryRing_Dtor(ChatHistoryRing *ring)
{
    ring->vtable = g_ChatHistoryRingVtable;
    if (ring->entries)
        psz_delete_buf(ring->entries);
    return ring;
}
