// FUN_020c1e90 - readable. matched: src/arm9/FUN_020c1e90.c
/* Write sound variable A for player slot [0..15] or global slot [16..31]. */
#include <psz_engine.h>

s32 AudioMgr_SetSoundVarA(s32 var_idx, u32 value)
{
    s32 status = 0;

    if (var_idx >= 0 && var_idx < AUDIO_PLAYER_VAR_COUNT)
        status = NNS_Snd_SetPlayerVarA(g_AudioMgr->player_ctx, var_idx, value);
    else if (var_idx < AUDIO_TOTAL_VAR_COUNT)
        status = NNS_Snd_SetGlobalVarA(var_idx - AUDIO_PLAYER_VAR_COUNT, value);
    return status;
}
