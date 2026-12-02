// FUN_02033690 - readable. matched: src/arm9/FUN_02033690.c
/* Play a stage sound effect, computing 3D pan and volume when world_pos differs from the zero vector. */
#include <psz_stage_col.h>

int StageAudio_PlayPositionedSfx(void *sfx_bank, void *sfx_handle, const VecFx32 *world_pos)
{
    u32 has_pos = (world_pos->x != g_StageZeroVec3.x
                   || world_pos->y != g_StageZeroVec3.y
                   || world_pos->z != g_StageZeroVec3.z);
    if (has_pos) {
        s16 pan_vol[2];
        StageAudio_CalcPanVol(pan_vol, StageAudio_GetListener(), world_pos, 0);
        return StageAudio_PlaySfx(sfx_bank, sfx_handle, pan_vol[0], pan_vol[1], -1);
    }
    return StageAudio_PlaySfx(sfx_bank, sfx_handle, 0, 0, -1);
}
