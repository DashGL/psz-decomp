// FUN_020a14a0 - readable. matched: src/arm9/FUN_020a14a0.c
/* Update the active difficulty's high-score halfword in the play record if exceeded. */
#include <psz_ui_v2.h>

void PlayRecord_UpdateDiffHighScore(PlayRecordStats *stats, s32 score)
{
    u32 diff_idx = SaveMgr_GetActiveSave(SaveMgr_GetInstance())->difficulty_id;

    if (diff_idx < PLAY_RECORD_DIFF_COUNT) {
        u16 *scores = stats->diff_high_scores;

        if (scores[diff_idx] < score)
            scores[diff_idx] = score;
    }
}
