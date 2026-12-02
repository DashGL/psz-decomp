// FUN_020360cc - readable. matched: src/arm9/FUN_020360cc.c
/* Reset all fields of a 24-byte stage actor metrics block to default initial values. */
#include <psz_stage_v2.h>

void StageActorMetrics_Reset(StageActorMetrics *metrics)
{
    s32 pair_idx;
    metrics->stat_a = 0;
    metrics->stat_b = 0;
    metrics->stat_c = 0;
    metrics->stat_d = 0;
    metrics->idx_a = -1;
    metrics->flag_b = 0;
    metrics->flag_f = 0;
    metrics->stat_e = 0;
    metrics->idx_c = -1;
    metrics->flag_d = 0;
    metrics->flag_e = 0;
    metrics->mode = STAGE_ACTOR_METRICS_MODE_DEF;
    for (pair_idx = 0; pair_idx < 2; pair_idx++) {
        metrics->pair_a[pair_idx] = 0;
        metrics->pair_b[pair_idx] = 0;
    }
    metrics->flag_g = 0;
    metrics->flag_h = 0;
    metrics->flag_i = 0;
}
