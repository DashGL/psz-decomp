// FUN_02069850 - readable. matched: src/arm9/FUN_02069850.c
/* Enqueue an ARM7 sound command to reset sound output channels. */
#include <psz_nns_g3d.h>

void SND_ResetOutputs(u32 flags)
{
    SND_PushCommand(SND_CMD_RESET_OUTPUTS, flags, 0, 0, 0);
}
