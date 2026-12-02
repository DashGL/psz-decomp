// FUN_020697f0 - readable. matched: src/arm9/FUN_020697f0.c
/* Enqueue an ARM7 sound command to set the master output volume. */
#include <psz_nns_g3d.h>

void SND_SetMasterVolume(u32 volume, u32 flags)
{
    SND_PushCommand(SND_CMD_SET_MASTER_VOL, volume, flags, 0, 0);
}
