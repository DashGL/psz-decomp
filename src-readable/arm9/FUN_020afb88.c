// FUN_020afb88 - readable. matched: src/arm9/FUN_020afb88.c
/* Clear all four global shop queue slots and reset cursor and scroll limit fields. */
#include <psz_shop_ui.h>

void ShopQueue_Reset(ShopQueueCtrl *queue)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < SHOP_QUEUE_CAPACITY; slot_idx++)
        g_ShopQueueSlots[slot_idx] = 0;
    queue->count = 0;
    queue->cursor_pos = 0;
    queue->scroll_limit = SHOP_QUEUE_SCROLL_MAX;
}
