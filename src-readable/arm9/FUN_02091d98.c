// FUN_02091d98 - readable. matched: src/arm9/FUN_02091d98.c
/* Construct an extended stage animation track and allocate its per-element vector and scalar buffers. */
#include <psz_ui_v6.h>

StageAnimTrack *StageAnimTrack_Ctor(StageAnimTrack *track, s32 param_a, s32 param_b, s32 param_c, s32 param_d, s32 param_e)
{
    UiV6_StageAnimBaseCtor(track, param_a, param_b, param_c, param_d, param_e);
    track->vtable = g_StageAnimTrackVtable;
    track->pos_array = 0;
    track->rot_array = 0;
    track->scale_array = 0;
    track->vel_array = 0;
    track->scalar_a = 0;
    track->scalar_b = 0;
    track->scalar_c = 0;
    track->scalar_d = 0;
    track->scalar_e = 0;
    track->scalar_f = 0;
    if (!track->external_flag)
        track->play_mode = STAGE_ANIM_TRACK_DEFAULT_MODE;
    if (track->elem_count > 0) {
        track->pos_array = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_VEC3_STRIDE, 0, 0, 0);
        track->scalar_a = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_SCALAR_STRIDE, 0, 0, 0);
        track->scalar_b = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_SCALAR_STRIDE, 0, 0, 0);
        track->scalar_c = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_SCALAR_STRIDE, 0, 0, 0);
        track->scalar_d = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_SCALAR_STRIDE, 0, 0, 0);
        track->scalar_e = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_SCALAR_STRIDE, 0, 0, 0);
        track->scalar_f = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_SCALAR_STRIDE, 0, 0, 0);
        track->rot_array = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_VEC3_STRIDE, 0, 0, 0);
        track->scale_array = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_VEC3_STRIDE, 0, 0, 0);
        track->vel_array = UiV6_AllocZeroArray(track->elem_count, STAGE_ANIM_VEC3_STRIDE, 0, 0, 0);
    }
    return track;
}
