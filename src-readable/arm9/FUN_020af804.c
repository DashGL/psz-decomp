// FUN_020af804 - readable. matched: src/arm9/FUN_020af804.c
/* Attach the ambient stage object's update callback once ready and step its orbit height and rotation phase. */
#include <psz_ui_v6.h>

s32 StageAmbientObj_TickOrbit(StageAmbientObj *obj)
{
    s32 step_status = UiV6_StageAmbientStepBase(obj);

    if (!step_status) {
        if (UiV6_StageAmbientIsReady(obj) && obj->cb_owner && !obj->cb_attached) {
            UiV6_StageCbSetFn(obj->cb_owner, UiV6_StageAmbientCallback);
            UiV6_StageCbSetCtx(obj->cb_owner, obj);
            obj->cb_attached = 1;
        }
        if (UiV6_StageAmbientCanOrbit(obj) && obj->active_timer >= obj->active_thresh) {
            VecFx32 prev_pos = obj->pos;
            VecFx32 next_pos;
            s32 orbit_phase;

            next_pos.x = prev_pos.x;
            next_pos.y = obj->target_height << 12;
            next_pos.z = prev_pos.z;
            obj->pos = next_pos;
            orbit_phase = (obj->phase_accum / obj->phase_div) % STAGE_AMBIENT_PHASE_MOD;
            obj->yaw = STAGE_AMBIENT_FULL_TURN - ((orbit_phase << 16) / STAGE_AMBIENT_PHASE_MOD);
            UiV6_StageAmbientCommitPose(obj);
        }
    }
    return step_status;
}
