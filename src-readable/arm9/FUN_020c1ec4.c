// FUN_020c1ec4 - readable. matched: src/arm9/FUN_020c1ec4.c
/* Write sound variable B for player slot [0..15] or global slot [16..31]. */
#include <psz_engine.h>

s32 AudioMgr_SetSoundVarB(s32 var_idx, u32 value)
{
    s32 status = 0;

    if (var_idx >= 0 && var_idx < AUDIO_PLAYER_VAR_COUNT)
        status = NNS_Snd_SetPlayerVarB(g_AudioMgr->player_ctx, var_idx, value);
    else if (var_idx < AUDIO_TOTAL_VAR_COUNT)
        status = NNS_Snd_SetGlobalVarB(var_idx - AUDIO_PLAYER_VAR_COUNT, value);
    return status;
}
