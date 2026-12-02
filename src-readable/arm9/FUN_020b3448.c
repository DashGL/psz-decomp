// FUN_020b3448 - readable. matched: src/arm9/FUN_020b3448.c
/* Construct a floating stage debris particle with its sub-controller and randomized height, speed, and phase. */
#include <psz_ui_v6.h>

StageDebrisObj *StageDebrisObj_Ctor(StageDebrisObj *debris)
{
    StageDebrisSubCtrl *sub_ctrl;

    debris->vtable = g_StageDebrisVtable;
    debris->sub_ctrl = 0;
    UiV6_StageGuidClear(debris->guid_block);
    debris->obj_id = -1;
    debris->pos = g_ZeroVecFx32Unk;
    debris->anchor_pos = g_ZeroVecFx32Unk;
    debris->vel = g_ZeroVecFx32Unk;
    debris->move_speed = STAGE_DEBRIS_INIT_SPEED;
    debris->phase_accum = 0;
    debris->phase_step = 0;
    debris->extra_val = 0;
    debris->rot_a = 0;
    debris->rot_b = 0;
    debris->rot_c = 0;
    debris->rot_d = 0;
    sub_ctrl = psz_new(STAGE_DEBRIS_CTRL_BYTES);
    if (sub_ctrl)
        sub_ctrl = UiV6_StageDebrisSubCtor(sub_ctrl);
    debris->sub_ctrl = sub_ctrl;
    if (sub_ctrl)
        sub_ctrl->active_flag = 1;
    debris->pos.y = UIV6_FX32_MUL_ROUND(UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK), STAGE_DEBRIS_Y_SCALE);
    debris->move_speed = UIV6_FX32_MUL_ROUND(UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_RAND_MASK), STAGE_DEBRIS_SPEED_SCALE) + STAGE_DEBRIS_SPEED_BASE;
    debris->phase_step = UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_PHASE_STEP_RANGE) + STAGE_DEBRIS_PHASE_STEP_BASE;
    debris->phase_accum = UiV6_LcgNextBounded(g_TipsShuffleLcg, STAGE_DEBRIS_PHASE_INIT_RANGE);
    return debris;
}
