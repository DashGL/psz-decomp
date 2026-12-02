// FUN_020c1e44 - readable. matched: src/arm9/FUN_020c1e44.c
/* Add the AudioManager volume offset to volume and clamp the result to [0, 127]. */
#include <psz_engine.h>

s32 AudioMgr_ClampVolumeOffset(s32 volume)
{
    volume += g_AudioMgr->volume_offset;
    if (volume > AUDIO_VOLUME_MAX)
        return AUDIO_VOLUME_MAX;
    if (volume < AUDIO_VOLUME_MIN)
        volume = AUDIO_VOLUME_MIN;
    return volume;
}
