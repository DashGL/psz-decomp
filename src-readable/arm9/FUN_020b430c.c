// FUN_020b430c - readable. matched: src/arm9/FUN_020b430c.c
/* Update a zone score tracker with a new tag and score when unset or strictly lower than the best. */
#include <psz_ui_v3.h>

void ZoneScore_UpdateMin(ZoneScoreTracker *tracker, u32 tag, u32 score)
{
    u32 prev_best = tracker->best_score;

    if (prev_best == ZONE_SCORE_UNSET || score < prev_best) {
        tracker->best_score = score;
        tracker->best_tag = tag;
    }
}
