// FUN_020a05b4 - readable. matched: src/arm9/FUN_020a05b4.c
/* Construct a stage guide object, bind its three animation tracks, and place it from its descriptor mode. */
#include <psz_ui_v5.h>

StageGuideObj *StageGuideObj_Ctor(StageGuideObj *guide, void *spawn_desc)
{
    VecFx32 mode0_pos, mode1_pos;
    StageGuideDesc *desc;

    StageObj_Ctor(guide, spawn_desc, STAGE_GUIDE_TYPE_ID);
    guide->vtable = g_StageGuideVtable;
    guide->desc = *guide->desc_holder;
    StageAnim_BindTrack(guide->anim_a, guide->desc->anim_a, 1, 1);
    StageAnim_BindTrack(guide->anim_b, guide->desc->anim_b, 1, 0);
    StageAnim_BindTrack(guide->anim_c, guide->desc->anim_c, 1, 1);
    guide->state = 0;
    desc = guide->desc;
    if (!desc->mode) {
        StageGuide_CalcPosFromId(&mode0_pos, desc->arg_a);
        StageObj_ApplyPos(guide, &mode0_pos);
    } else {
        StageGuide_CalcPosFromPair(&mode1_pos, desc->arg_b, desc->arg_c);
        StageObj_ApplyPos(guide, &mode1_pos);
    }
    return guide;
}
