// FUN_02046920 - readable. matched: src/arm9/FUN_02046920.c
/* Advance an animation track by its step speed, updating crossfade weights and one-shot transitions. */
#include <psz_stage_v5.h>

void AnimTrackCtrl_UpdateV5(AnimTrackCtrlRawV5 *track)
{
    AnimTrackObjV5 *anm_obj;
    u32 cur_flags;
    s32 next_frame;

    track->flags &= ~ANIM_TRACK_FLAG_FINISHED;
    anm_obj = track->anm_obj;
    if (!anm_obj || !(track->flags & ANIM_TRACK_FLAG_PLAYING) || !track->step_speed)
        return;

    cur_flags = track->flags;
    if (cur_flags & ANIM_TRACK_FLAG_BLENDING) {
        s32 cur_frame = anm_obj->cur_frame;
        u32 blend_limit = track->blend_word >> FX32_SHIFT;
        if (cur_frame >= STAGE_V5_S32(blend_limit))
            AnimTrackCtrl_FinishBlendV5(track);
        else {
            next_frame = cur_frame / (STAGE_V5_S32(blend_limit) >> FX32_SHIFT);
            anm_obj->blend_ratio = next_frame;
            anm_obj->prev_obj->blend_ratio = FX32_ONE - next_frame;
        }
    }

    next_frame = STAGE_V5_U32(anm_obj->cur_frame) + STAGE_V5_U32(track->step_speed);
    anm_obj->cur_frame = next_frame;
    if (next_frame >= STAGE_V5_ANIM_FRAME_FX32(anm_obj->res_hdr->frame_count)) {
        cur_flags = track->flags;
        if (cur_flags & ANIM_TRACK_FLAG_ONESHOT) {
            if (track->queued_res) {
                AnimTrackCtrl_SwitchQueuedV5(track, track->queued_res, track->loop_res);
                track->queued_res = 0;
                if (track->done_cb)
                    STAGE_V5_CALL_CB(track->done_cb, track->done_arg);
                track->done_cb = 0;
                track->done_arg = 0;
            } else if (track->loop_res) {
                STAGE_V5_ANIM_TRACK_SET_RES(track, track->loop_res);
                track->flags &= ~ANIM_TRACK_FLAG_ONESHOT;
            } else
                track->flags = cur_flags & ~ANIM_TRACK_FLAG_ONESHOT;
            track->flags |= ANIM_TRACK_FLAG_FINISHED;
        }
        anm_obj->cur_frame = 0;
    }
}
