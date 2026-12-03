// FUN_020b964c - readable. matched: src/arm9/FUN_020b964c.c
/* Compute and add difficulty/threshold-scaled Mag gauge energy, clamping the gauge at 10000. */
#include "psz_upper_v7.h"

void MagActor_AddGaugeEnergy(UpperMagActor *mag_actor, s32 numer, s32 denom, s32 table_mode)
{
    UpperMagExpTable *exp_tbl;
    s32 ratio_permille;
    s32 diff_idx;
    if (!MagActor_IsActive(mag_actor))
        return;
    if (MagActor_IsDisabled(mag_actor))
        return;
    if (MagActor_GetStageLevel(mag_actor->level_state) < UPPER_MAG_MIN_LEVEL_REQ)
        return;
    exp_tbl = MagActor_GetExpTable(mag_actor);
    if (!exp_tbl)
        return;
    ratio_permille = UPPER_MAG_RATIO_SCALE * numer / denom;
    diff_idx = Game_GetDifficultyLevel() - 1;
    if (diff_idx < 0 || diff_idx >= 4)
        return;
    if (table_mode == 1) {
        s32 tier_idx;
        for (tier_idx = 0; tier_idx < 10; tier_idx++) {
            if (exp_tbl->thresh_10[tier_idx] > ratio_permille || tier_idx == 10) {
                s32 gain_pts = exp_tbl->mult_10[tier_idx] * exp_tbl->base_gain[diff_idx] * exp_tbl->rate / UPPER_MAG_RATIO_SCALE;
                UPPER7_S16_ADD(mag_actor->gauge_points, gain_pts);
                break;
            }
        }
    } else {
        s32 tier_idx;
        for (tier_idx = 0; tier_idx < 6; tier_idx++) {
            if (exp_tbl->thresh_6[tier_idx] > ratio_permille || tier_idx == 5) {
                s32 gain_pts = exp_tbl->mult_6[tier_idx] * exp_tbl->base_gain[diff_idx] * exp_tbl->rate / UPPER_MAG_RATIO_SCALE;
                UPPER7_S16_ADD(mag_actor->gauge_points, gain_pts);
                break;
            }
        }
    }
    if (mag_actor->gauge_points > UPPER_MAG_GAUGE_MAX)
        mag_actor->gauge_points = UPPER_MAG_GAUGE_MAX;
}
