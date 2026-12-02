// FUN_02069830 - readable. matched: src/arm9/FUN_02069830.c
/* Enqueue an ARM7 sound command to set the master pan value. */
#include <psz_nns_g3d.h>

void SND_SetMasterPan(u32 pan_val, u32 flags)
{
    SND_PushCommand(SND_CMD_SET_MASTER_PAN, pan_val, flags, 0, 0);
}
