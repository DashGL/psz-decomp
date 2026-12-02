// FUN_0206975c - readable. matched: src/arm9/FUN_0206975c.c
/* Enqueue an ARM7 sound command to lock direct sound channels for manual control. */
#include <psz_nns_g3d.h>

void SND_LockChannel(u32 ch_bitmask, u32 flags, u32 lock_id)
{
    SND_PushCommand(SND_CMD_LOCK_CHANNEL, ch_bitmask, flags, lock_id, 0);
}
