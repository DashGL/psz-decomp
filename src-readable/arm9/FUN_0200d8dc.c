// FUN_0200d8dc - readable. matched: src/arm9/FUN_0200d8dc.c
/* Read a sequence-local variable from an attached player, or -1 if playback has not started yet. */
#include <psz_sdk_arm.h>

s32 NNS_SndPlayerReadVariable(NnsSndHandle *snd_handle, u32 var_no, s16 *out_val)
{
    if (!snd_handle->player)
        return 0;
    {
        NnsSndSeqPlayer *seq_player = snd_handle->player;
        if (!seq_player->start_flag) {
            *out_val = NNS_SND_PLAYER_VAR_UNSTARTED;
            return 1;
        }
        *out_val = SDK_ARM_S16(SND_GetPlayerLocalVariable(seq_player->player_no, var_no));
        return 1;
    }
}
