// FUN_020b36a0 - readable. matched: src/arm9/FUN_020b36a0.c
/* Advance a stage debris particle's drift timer, refresh velocity on expiry or force, and lerp position. */
#include <psz_ui_v6.h>

void StageDebrisObj_TickDrift(StageDebrisObj *debris, s32 force_refresh)
{
    s32 lerp_factor;
    VecFx32 next_pos;

    debris->phase_accum += debris->phase_step;
    if (UIV6_TO_U32(debris->phase_accum) >= STAGE_DEBRIS_PHASE_LIMIT || force_refresh) {
        if (force_refresh) {
            s32 rand_val = UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK);
            debris->move_speed = STAGE_DEBRIS_LAUNCH_FORCE_BASE + UIV6_FX32_MUL_ROUND(rand_val, STAGE_DEBRIS_LAUNCH_SCALE);
            debris->vel.x = UIV6_FX32_MUL_ROUND(debris->vel.x, STAGE_DEBRIS_DAMP_SCALE);
            debris->vel.z = UIV6_FX32_MUL_ROUND(debris->vel.z, STAGE_DEBRIS_DAMP_SCALE);
        } else {
            s32 rand_val = UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK);
            debris->move_speed = STAGE_DEBRIS_LAUNCH_BASE + UIV6_FX32_MUL_ROUND(rand_val, STAGE_DEBRIS_LAUNCH_SCALE);
            debris->vel.x = UIV6_FX32_MUL_ROUND(debris->move_speed, UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK) - STAGE_DEBRIS_RAND_HALF);
            debris->vel.z = UIV6_FX32_MUL_ROUND(debris->move_speed, UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK) - STAGE_DEBRIS_RAND_HALF);
        }
        debris->phase_accum = 0;
    }
    lerp_factor = STAGE_DEBRIS_LERP_FACTOR;
    UiV6_Vec3Lerp(&next_pos, &debris->pos, &debris->vel, &lerp_factor);
    debris->pos = next_pos;
}
