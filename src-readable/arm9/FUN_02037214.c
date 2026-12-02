// FUN_02037214 - readable. matched: src/arm9/FUN_02037214.c
/* Play a spatially attenuated stage audio cue at a world position with default priority 4. */
#include <psz_stage_v4.h>

void StageAudio_PlayCueAtPos(void *unused_ctx, u32 bank_id, u32 cue_id, const void *world_pos, s32 mode)
{
    s16 vol_pan[2];
    s32 spatial_flag = 0;
    if (mode == 1)
        spatial_flag = 1;
    SubHud_CalcSpatialAudioV4(vol_pan, SubHud_GetGlobalContextV4(), world_pos, spatial_flag);
    StageAudio_PlayCueV4(bank_id, cue_id, vol_pan[0], vol_pan[1], STAGE_AUDIO_DEFAULT_PRIO);
}
