// FUN_0207e568 - readable. matched: src/arm9/FUN_0207e568.c
/* Update a kind-33 burst effect's growth, fade-out alpha, and camera-facing billboard matrix. */
#include <psz_menu_sys.h>

int TechFx33Burst_Update(TechFx33Burst *burst)
{
    int finished = TechEffectBase_Update(burst);
    s32 step_val;
    TechCameraNode *active_cam;
    VecFx32 scale_vec;
    if (!finished && TechEffectBase_IsActive(burst)) {
        if (burst->grow_frame < TECH_BURST_GROW_FRAMES) {
            ++burst->grow_frame;
            step_val = (burst->target_scale * burst->grow_frame) / TECH_BURST_GROW_FRAMES;
            scale_vec.z = scale_vec.y = scale_vec.x = step_val;
            burst->base.scale = scale_vec;
        } else {
            step_val = burst->base.alpha - burst->fade_step;
            if (step_val < 0)
                step_val = 0;
            burst->base.alpha = step_val;
        }
        if (g_TechCameraMgr) {
            active_cam = g_TechCameraMgr->cameras[g_TechCameraMgr->active_index];
            if (active_cam) {
                burst->base.rot_x = active_cam->rot_x;
                TechEffectBase_UpdateRotMtx(burst);
                burst->base.rot_y = active_cam->rot_y;
                TechEffectBase_UpdateRotMtx(burst);
                burst->base.model_obj->rot_mtx = burst->base.rot_mtx;
            }
        }
    }
    return finished;
}
