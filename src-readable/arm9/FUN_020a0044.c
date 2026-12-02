// FUN_020a0044 - readable. matched: src/arm9/FUN_020a0044.c
/* Construct a stage warp-pad object, attach its collision sub-object, and initialize its radius and base position. */
#include <psz_ui_v5.h>

StageWarpPadObj *StageWarpPadObj_Ctor(StageWarpPadObj *pad, void *spawn_desc)
{
    StageObj_Ctor(pad, spawn_desc, STAGE_WARP_PAD_TYPE_ID);
    StageSubObj_Init(&pad->sub_vtable, StageObj_GetObjId(pad), STAGE_WARP_PAD_COLL_MODE);
    pad->vtable = g_StageWarpPadVtable;
    pad->sub_vtable = g_StageWarpPadSubVtable;
    pad->desc = *pad->desc_holder;
    pad->state_flags = 0;
    pad->flag_byte_ptr = StageObj_GetFlagPtr(pad);
    pad->timer = 0;
    pad->base_pos = pad->spawn_pos;
    pad->radius_val = STAGE_WARP_PAD_RADIUS;
    pad->sub_state_a = 0;
    pad->sub_state_b = STAGE_WARP_PAD_SUB_STATE_B;
    return pad;
}
