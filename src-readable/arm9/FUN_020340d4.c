// FUN_020340d4 - readable. matched: src/arm9/FUN_020340d4.c
/* Allocate and commit texture and palette VRAM management buffers for the active area index. */
#include <psz_stage_v5.h>

void StageAreaCtrl_LoadAreaBuffersV5(StageAreaCtrlV5 *ctrl)
{
    const StageAreaBufDescV5 *buf_desc;
    s32 buf_idx = ctrl->active_buf_idx;

    if (buf_idx >= 0)
        buf_desc = &g_StageAreaBufTableV5[buf_idx];
    else
        buf_desc = &ctrl->fallback_desc;

    ctrl->tex_buf_size = Arm_VramTexCalcSizeV5(STAGE_AREA_BUF_UNIT_SIZE);
    ctrl->tex_buf = Heap_AllocAlignedV5(ctrl->tex_buf_size, STAGE_AREA_BUF_ALIGN);
    Arm_VramTexInitV5(buf_desc->tex_id, buf_desc->pal_id, ctrl->tex_buf, ctrl->tex_buf_size, 1);
    Arm_VramTexCommitV5();

    ctrl->pltt_buf_size = Arm_VramPlttCalcSizeV5(STAGE_AREA_BUF_UNIT_SIZE);
    ctrl->pltt_buf = Heap_AllocAlignedV5(ctrl->pltt_buf_size, STAGE_AREA_BUF_ALIGN);
    Arm_VramPlttInitV5(buf_desc->pltt_id, ctrl->pltt_buf, ctrl->pltt_buf_size, 1);
    Arm_VramPlttCommitV5();
}
