// FUN_020774dc - readable. matched: src/arm9/FUN_020774dc.c
/* Check whether a field gate unlocks by character score threshold (mode 0) or camera distance (1). */
#include <psz_gameplay_v5.h>

s32 FieldGate_CheckUnlock(FieldGateObj *gate, s32 check_mode)
{
    if (check_mode == 0) {
        if (SaveMgr_GetActiveCharSave(SaveMgr_GetInstance())->score_a >= gate->cfg->required_score)
            return 1;
        return 0;
    }
    if (check_mode == 1) {
        FieldCamManager *cam_mgr = g_FieldCamMgr;

        if (cam_mgr) {
            FieldCamera *active_cam = cam_mgr->cameras[cam_mgr->active_cam_idx];

            if (active_cam) {
                VecFx32 cam_eye = active_cam->eye;
                VecFx32 gate_pos;
                fx32 dx = cam_eye.x;
                fx32 dz = cam_eye.z;
                fx32 dist_sq;

                FieldProp_GetPosition(&gate_pos, gate);
                dx -= gate_pos.x;
                dz -= gate_pos.z;
                dist_sq = GP5_FX32_MUL(dz, dz) + GP5_FX32_MUL(dx, dx);
                if (dist_sq > FIELD_GATE_DIST_SQ_LIMIT)
                    return 1;
            }
        }
        return 0;
    }
    return 0;
}
