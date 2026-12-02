// FUN_020afb70 - readable. matched: src/arm9/FUN_020afb70.c
/* Append entry_val to the 4-slot global shop queue when space remains. */
#include <psz_shop_ui.h>

void ShopQueue_PushSlot(ShopQueueCtrl *queue, u32 entry_val)
{
    int slot_idx = queue->count;

    if (slot_idx < SHOP_QUEUE_CAPACITY) {
        g_ShopQueueSlots[slot_idx] = entry_val;
        queue->count++;
    }
}
