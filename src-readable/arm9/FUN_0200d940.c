// FUN_0200d940 - readable. matched: src/arm9/FUN_0200d940.c
/* Write a sequence-local variable on the sequence player attached to a sound handle. */
#include <psz_sdk_arm.h>

u32 NNS_SndPlayerWriteVariable(NnsSndHandle *snd_handle, u32 var_no, u32 var_val)
{
    if (!snd_handle->player)
        return 0;
    SND_SetPlayerLocalVariable(snd_handle->player->player_no, var_no, var_val);
    return 1;
}
