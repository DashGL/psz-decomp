// FUN_0209f508 - readable. matched: src/arm9/FUN_0209f508.c
/* Billboard a visible floating stage icon toward the active stage camera and apply sinusoidal vertical bobbing. */
#include <psz_ui_v5.h>

void StageFloatIconObj_Update(StageFloatIconObj *icon)
{
    if (StageIcon_IsVisible(*icon->icon_desc)) {
        VecFx32 cur_pos;
        StageCameraMgr *cam_mgr = g_StageCameraMgr;
        s32 trig_idx;

        if (cam_mgr) {
            StageCameraEntry *cam_entry = cam_mgr->entries[cam_mgr->active_idx];
            if (cam_entry)
                StageObj_SetYaw(icon, cam_entry->yaw);
        }
        cur_pos = icon->base_pos;
        icon->bob_phase += STAGE_FLOAT_BOB_STEP;
        trig_idx = icon->bob_phase >> STAGE_FLOAT_BOB_ANGLE_SHIFT;
        cur_pos.y += UI_FX32_MUL_ROUND(g_SinCosTableRef[2 * trig_idx], STAGE_FLOAT_BOB_AMP_FX);
        StageObj_SetPos(icon, &cur_pos);
    }
    StageObj_UpdateBase(icon);
}
