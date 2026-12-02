// FUN_0204a88c - readable. matched: src/arm9/FUN_0204a88c.c
/* Play a stage effect audio cue when the aura effect manager permits audio. */
#include <psz_stage_v3.h>

void AuraFxMgr_PlayAudioCue(void *cue_a, void *cue_b, s32 loop_count, s32 vol, s32 pan)
{
    AuraFxMgrV3 *mgr = g_AuraFxMgrV3;
    u32 audio_on = 1;
    if (mgr)
        audio_on = mgr->audio_enabled;
    if (audio_on) {
        if (loop_count >= 0)
            StageAudio_PlayCueV3(cue_a, cue_b, vol, pan, loop_count);
        else
            StageAudio_PlayCueV3(cue_a, cue_b, vol, pan, STAGE_V3_HANDLE_NONE);
    }
}
