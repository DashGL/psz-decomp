// FUN_020b0bd8 - readable. matched: src/arm9/FUN_020b0bd8.c
/* Advance a stage projectile's walkable-reach probe up to 75 steps and record the farthest valid step. */
#include <psz_ui_v6.h>

void StageProjFx_ProbeWalkableReach(StageProjFxObj *proj)
{
    if (proj->active_state == 1) {
        proj->probe_step++;
        if (proj->probe_step <= STAGE_PROJ_MAX_PROBE_STEPS && g_SceneCamMgrDat) {
            VecFx32 probe_pos = proj->origin;
            VecFx32 test_pos;
            s32 trig_idx = (proj->heading_yaw >> 4) * 2;

            probe_pos.x += ((proj->step_speed * proj->probe_step) * g_SinCosFx16Table[trig_idx]) >> 12;
            probe_pos.z += ((proj->step_speed * proj->probe_step) * g_SinCosFx16Table[trig_idx + 1]) >> 12;
            vec3_copy(&test_pos, &probe_pos);
            if (UiV6_StageTestWalkablePos(&test_pos, STAGE_PROJ_PROBE_RADIUS))
                proj->max_valid_step = proj->probe_step;
        }
    }
}
