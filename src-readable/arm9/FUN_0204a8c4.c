// FUN_0204a8c4 - readable. matched: src/arm9/FUN_0204a8c4.c
/* Compute spatial volume and pan for a world position and play a technique audio cue. */
#include <psz_stage_v3.h>

void TechSfx_PlayAtPos(void *cue_a, void *cue_b, u32 sound_pos, s32 loop_count)
{
    SpatialAudioPairV3 spatial;
    SubHud_CalcSpatialAudioV3(&spatial, SubHud_GetGlobalContextV3(), sound_pos, 0);
    AuraFxMgr_PlayAudioCue(cue_a, cue_b, loop_count, spatial.volume, spatial.pan);
}
