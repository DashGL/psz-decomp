// FUN_02046ac8 - readable. matched: src/arm9/FUN_02046ac8.c
/* Allocate a secondary NNS animation object and initiate a crossfade blend on the render object. */
#include <psz_stage_v5.h>

s32 AnimTrackCtrl_StartCrossfadeV5(AnimTrackCtrlRawV5 *track, void *anm_res)
{
    AnimTrackObjV5 *next_obj = Heap_AllocAlignedV5(G3d_AnmObjCalcSizeV5(anm_res, track->mdl_res), ANIM_TRACK_ALIGN);

    if (next_obj) {
        track->cur_res = anm_res;
        track->loop_res = anm_res;
        G3d_AnmObjInitV5(next_obj, anm_res, track->mdl_res, 0);
        next_obj->blend_ratio = 0;
        G3d_RenderObjRemoveAnmV5(track->render_obj, track->anm_obj);
        G3d_RenderObjAddAnmV5(track->render_obj, next_obj);
        G3d_RenderObjAddAnmV5(track->render_obj, track->anm_obj);
        track->anm_obj = next_obj;
        track->flags |= ANIM_TRACK_FLAG_BLENDING;
        track->flags |= ANIM_TRACK_FLAG_PLAYING;
        return 1;
    }
    return 0;
}
