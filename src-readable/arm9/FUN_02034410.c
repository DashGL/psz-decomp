// FUN_02034410 - readable. matched: src/arm9/FUN_02034410.c
/* Update lighting environment, active camera callbacks, and child model slots across chained controllers. */
#include <psz_stage_v4.h>

void StageLightCtrl_UpdateRecursive(StageLightCtrlV4 *ctrl)
{
    s32 slot_idx;
    StageV4VtableObj *cam;
    StageLightEnv_UpdateV4(ctrl->light_env);
    cam = ctrl->cameras[ctrl->active_cam_idx];
    if (cam)
        cam->vtable[3](cam);
    cam = ctrl->cameras[ctrl->active_cam_idx];
    if (cam)
        cam->vtable[0](cam);
    for (slot_idx = 0; slot_idx < ctrl->slot_count; slot_idx++)
        ResModelSlot_UpdateChildV4(&ctrl->slots[slot_idx]);
    if (ctrl->next_ctrl)
        StageLightCtrl_UpdateRecursive(ctrl->next_ctrl);
}
