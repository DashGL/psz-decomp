// FUN_0203aaf0 - readable. matched: src/arm9/FUN_0203aaf0.c
/* Play a spatially attenuated voice cue from bank A or B based on the player's voice index. */
#include <psz_stage_v4.h>

void PlayerActor_PlayVoiceCue(PlayerAppearanceV4 *actor, s32 cue_kind)
{
    u32 voice_idx = actor->voice_index;
    VecFx32 sound_pos;
    s16 vol_pan[2];
    if (cue_kind >= 0 && cue_kind < PLAYER_VOICE_KIND_COUNT && voice_idx < PLAYER_VOICE_BANK_COUNT) {
        vec3_copy(&sound_pos, &actor->sound_pos);
        SubHud_CalcSpatialAudioV4(vol_pan, SubHud_GetGlobalContextV4(), &sound_pos, 0);
        switch (cue_kind) {
        case 0:
            StageAudio_PlayCueV4(g_PlayerVoiceBankTableV4[voice_idx], g_PlayerVoiceCueTableAV4[voice_idx],
                                 vol_pan[0], vol_pan[1], STAGE_AUDIO_VOICE_PRIO);
            break;
        case 1:
            StageAudio_PlayCueV4(g_PlayerVoiceBankTableV4[voice_idx], g_PlayerVoiceCueTableBV4[voice_idx],
                                 vol_pan[0], vol_pan[1], STAGE_AUDIO_VOICE_PRIO);
            break;
        }
    }
}
