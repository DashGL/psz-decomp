// FUN_0203506c - readable. matched: src/arm9/FUN_0203506c.c
/* Allocate the ground collision sub-handle from global stage data and clear all 11 slots. */
#include <psz_stage_v2.h>

void StageGroundCtrl_Init(StageGroundCtrl *ctrl)
{
    StageFieldGlobal *field_glob = g_StageFieldGlobal;
    void *ground_res = 0;
    s32 slot_idx;
    if (field_glob)
        ground_res = field_glob->ground_res;
    if (ground_res) {
        void *handle = psz_new(STAGE_GROUND_SUB_SIZE);
        if (handle)
            handle = GroundSubHandle_Ctor(handle, ground_res);
        ctrl->sub_handle = handle;
    }
    for (slot_idx = 0; slot_idx < STAGE_GROUND_SLOT_COUNT; slot_idx++)
        ctrl->slots[slot_idx].active = 0;
}
