// FUN_0209facc - readable. matched: src/arm9/FUN_0209facc.c
/* Construct a stage barrier object, bind its four animation tracks from its descriptor, and zero its state. */
#include <psz_ui_v5.h>

StageBarrierObj *StageBarrierObj_Ctor(StageBarrierObj *barrier, void *spawn_desc)
{
    StageObj_Ctor(barrier, spawn_desc, STAGE_BARRIER_TYPE_ID);
    barrier->vtable = g_StageBarrierVtable;
    barrier->desc = *barrier->desc_holder;
    StageAnim_BindTrack(barrier->anim_a, barrier->desc->anim_a, 1, 1);
    StageAnim_BindTrack(barrier->anim_b, barrier->desc->anim_b, 1, 0);
    StageAnim_BindTrack(barrier->anim_c, barrier->desc->anim_c, 1, 1);
    StageAnim_BindTrack(barrier->anim_d, barrier->desc->anim_d, 1, 0);
    barrier->state_a = 0;
    barrier->state_b = 0;
    return barrier;
}
