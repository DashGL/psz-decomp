// FUN_020a1234 - readable. matched: src/arm9/FUN_020a1234.c
/* Update one of the three play-record difficulty high-water bytes when the new value is strictly greater. */
#include <psz_ui_v6.h>

#pragma opt_propagation off
void PlayRecord_UpdateDifficultyMax(s32 score_val, s32 diff_idx)
{
    PlayRecordBlock *record = &UiV6_GetPlayerSaveBlock(UiV6_GetPlayerSession())->play_record;
    PlayRecordSub *diff_sub = &record->diff_sub;

    if (diff_idx >= 0 && diff_idx < PLAY_RECORD_DIFF_SLOTS) {
        if (score_val > diff_sub->diff_max_vals[diff_idx])
            diff_sub->diff_max_vals[diff_idx] = score_val;
    }
}
