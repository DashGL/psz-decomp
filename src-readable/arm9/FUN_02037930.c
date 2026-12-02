// FUN_02037930 - readable. matched: src/arm9/FUN_02037930.c
/* Record a score delta into both party score buckets when the referenced slot index is negative. */
#include <psz_stage_v4.h>

void StageStateHost_AddNegativeScore(StageStateHostV4 *host, const s16 *slot_idx, const u32 *score_val)
{
    if (*slot_idx < 0) {
        PartyScore_AddV4(&host->score_primary, *score_val, *slot_idx);
        PartyScore_AddV4(&host->score_secondary, *score_val, *slot_idx);
    }
}
