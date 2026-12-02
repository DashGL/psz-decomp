// FUN_02037254 - readable. matched: src/arm9/FUN_02037254.c
/* Play a spatially attenuated stage sound effect at a world position with default priority 4. */
#include <psz_stage_v4.h>

void StageAudio_PlaySfxAtPos(void *unused_ctx, u32 bank_id, u32 sfx_id, const void *world_pos, s32 mode)
{
    s16 vol_pan[2];
    s32 spatial_flag = 0;
    if (mode == 1)
        spatial_flag = 1;
    SubHud_CalcSpatialAudioV4(vol_pan, SubHud_GetGlobalContextV4(), world_pos, spatial_flag);
    StageAudio_PlaySfxV4(bank_id, sfx_id, vol_pan[0], vol_pan[1], STAGE_AUDIO_DEFAULT_PRIO);
}
