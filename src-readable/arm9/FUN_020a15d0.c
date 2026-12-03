// FUN_020a15d0 - readable. matched: src/arm9/FUN_020a15d0.c
/* Insert or update an entry in a 10-slot descending top-score play-record table. */
#include <psz_ui_v7.h>

s32 PlayRecord_InsertTopScore(PlayRecordScoreTable *tbl, s32 new_score, s32 owner_id)
{
    s32 idx;
    s32 prev_slot;
    s32 dst_slot;

    if (new_score > 0) {
        prev_slot = PLAYREC_TOP_SCORE_COUNT;
        for (idx = 0; idx < PLAYREC_TOP_SCORE_COUNT; idx++) {
            if ((owner_id == NPC_ACTION_NONE && tbl->entries[idx].is_special) ||
                UIV7_TO_U16(owner_id) == tbl->owner_ids[idx]) {
                if (UIV7_TO_U32(new_score) < tbl->entries[idx].score)
                    return 0;
                prev_slot = idx;
                break;
            }
        }
        dst_slot = PLAYREC_TOP_SCORE_COUNT;
        for (idx = 0; idx < prev_slot; idx++) {
            if (tbl->entries[idx].score < UIV7_TO_U32(new_score)) {
                dst_slot = idx;
                break;
            }
        }
        if (dst_slot < PLAYREC_TOP_SCORE_COUNT) {
            while (prev_slot > dst_slot) {
                if (prev_slot < PLAYREC_TOP_SCORE_COUNT) {
                    tbl->entries[prev_slot] = tbl->entries[prev_slot - 1];
                    tbl->owner_ids[prev_slot] = tbl->owner_ids[prev_slot - 1];
                }
                prev_slot--;
            }
            tbl->entries[dst_slot].score = new_score;
            tbl->entries[dst_slot].is_special = (owner_id == NPC_ACTION_NONE);
            tbl->owner_ids[dst_slot] = owner_id;
            return 1;
        }
        if (prev_slot < PLAYREC_TOP_SCORE_COUNT)
            tbl->entries[prev_slot].score = new_score;
    }
    return 0;
}
