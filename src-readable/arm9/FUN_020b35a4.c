// FUN_020b35a4 - readable. matched: src/arm9/FUN_020b35a4.c
/* Randomize a stage debris particle's launch speed, initial 3D position, and horizontal drift velocity. */
#include <psz_ui_v6.h>

void StageDebrisObj_ResetLaunch(StageDebrisObj *debris)
{
    s32 rand_sample;

    debris->move_speed = UIV6_FX32_MUL_ROUND(UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK), STAGE_DEBRIS_LAUNCH_SCALE) + STAGE_DEBRIS_LAUNCH_BASE;
    debris->pos.x = UIV6_FX32_MUL_ROUND(UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK) - STAGE_DEBRIS_RAND_HALF, STAGE_DEBRIS_POS_SCALE);
    debris->pos.z = UIV6_FX32_MUL_ROUND(UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK) - STAGE_DEBRIS_RAND_HALF, STAGE_DEBRIS_POS_SCALE);
    debris->pos.y = UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK) + STAGE_DEBRIS_Y_BASE;
    rand_sample = UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK);
    debris->vel.x = UIV6_FX32_MUL_ROUND(debris->move_speed, rand_sample - STAGE_DEBRIS_RAND_HALF);
    rand_sample = UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK);
    debris->vel.z = UIV6_FX32_MUL_ROUND(debris->move_speed, rand_sample - STAGE_DEBRIS_RAND_HALF);
    debris->vel.y = debris->pos.y;
}
