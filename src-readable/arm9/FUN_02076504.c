// FUN_02076504 - readable. matched: src/arm9/FUN_02076504.c
/* Play a stage sound cue, optionally computing 3D spatial attenuation from the emitter's position. */
#include <psz_action_ui.h>

void StageSoundEmitter_PlayCue(StageSoundEmitter *emitter, StageSoundCueHolder *holder)
{
    s16 spatial_out[2];
    VecFx32 emit_pos;
    StageSoundCueDesc *cue = holder->desc;
    int vol_or_flags = 0;
    int pan_or_dist = 0;

    if (cue->is_spatial == 1) {
        emit_pos = emitter->position;
        if (cue->spatial_flags & 1)
            vol_or_flags |= 1;
        SubHud_CalcSpatialAudio(spatial_out, SubHud_GetGlobalContext(), &emit_pos, vol_or_flags);
        vol_or_flags = spatial_out[0];
        pan_or_dist = spatial_out[1];
    }
    if (cue->is_priority == 1)
        StageAudio_PlayCue(cue->group_id, cue->sound_id, vol_or_flags, pan_or_dist, STAGE_SFX_PRIORITY_CHANNEL);
    else
        StageAudio_PlayCue(cue->group_id, cue->sound_id, vol_or_flags, pan_or_dist, STAGE_SFX_DEFAULT_CHANNEL);
}
