// FUN_0204683c - readable. matched: src/arm9/FUN_0204683c.c
/* Construct an animation track controller, allocate its NNS animation object, and bind it to G3D. */
#include <psz_stage_v5.h>

AnimTrackCtrlRawV5 *AnimTrackCtrl_CtorV5(AnimTrackCtrlRawV5 *track, void *mdl_res, void *tex_res, void *render_obj, void *anm_res, u32 obj_size, u32 blend_bits)
{
    STAGE_V5_ASSIGN_VTABLE(track->vtable, g_AnimTrackVtableV5);
    track->flags = 0;
    track->queued_res = 0;
    track->step_speed = FX32_ONE;
    STAGE_V5_ANIM_INIT_BITS(track->blend_word, blend_bits);
    track->done_cb = 0;
    track->done_arg = 0;
    track->anm_obj = Heap_AllocAlignedV5(obj_size, ANIM_TRACK_ALIGN);
    track->cur_res = anm_res;
    track->loop_res = anm_res;
    track->mdl_res = mdl_res;
    track->tex_res = tex_res;
    track->render_obj = render_obj;
    STAGE_V5_ANIM_SET_BITS(track->blend_word, blend_bits);
    G3d_AnmObjInitV5(track->anm_obj, track->cur_res, track->mdl_res, track->tex_res);
    G3d_RenderObjAddAnmV5(track->render_obj, track->anm_obj);
    track->flags |= ANIM_TRACK_FLAG_INIT;
    track->flags |= ANIM_TRACK_FLAG_PLAYING;
    return track;
}
