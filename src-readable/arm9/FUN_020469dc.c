// FUN_020469dc - readable. matched: src/arm9/FUN_020469dc.c
/* Bind a new animation resource to an animation track, starting a crossfade if enabled. */
#include <psz_stage_v5.h>

s32 AnimTrackCtrl_SetResourceV5(AnimTrackCtrlV5 *track, void *anm_res)
{
    if (anm_res) {
        u32 use_crossfade;
        AnimTrackCtrl_FinishBlendV5(track);
        STAGE_V5_TRACK_CHECK_BLEND(track, use_crossfade);
        if (use_crossfade)
            return STAGE_V5_ANIM_TRACK_CROSSFADE(track, anm_res);
        AnimTrackCtrl_DetachObjV5(track);
        track->cur_res = anm_res;
        track->loop_res = anm_res;
        G3d_AnmObjInitV5(track->anm_obj, track->cur_res, track->mdl_res, track->tex_res);
        G3d_RenderObjAddAnmV5(track->render_obj, track->anm_obj);
        STAGE_V5_SET_TRACK_READY(track);
        return 1;
    }
    return 0;
}
