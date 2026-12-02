// FUN_02077a30 - readable. matched: src/arm9/FUN_02077a30.c
/* Clear each destination quest reward slot and copy its 16-byte item header from source. */
#include <psz_gameplay_v2.h>

void QuestTracker_CopyRewardItems(QuestRewardDest *dst_buf, QuestRewardSource *src_buf)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < src_buf->slot_count; slot_idx++) {
        Gp2_TaskSlotClearRecord(&dst_buf->slots[slot_idx]);
        dst_buf->slots[slot_idx].kind = src_buf->slots[slot_idx].kind;
        dst_buf->slots[slot_idx].sub_kind = src_buf->slots[slot_idx].sub_kind;
        dst_buf->slots[slot_idx].payload = src_buf->slots[slot_idx].payload;
    }
}
