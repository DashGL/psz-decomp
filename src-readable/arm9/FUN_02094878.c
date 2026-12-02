// FUN_02094878 - readable. matched: src/arm9/FUN_02094878.c
/* Broadcast a guard-exit sync packet for the player actor if non-null. */
#include <psz_net_ext.h>

extern u8 g_NetPlayerSyncBuf[];

void PlayerNetSync_SendGuardExit(PlayerSyncActor *actor)
{
    if (actor)
        NetSync_SendExitGuard(g_NetPlayerSyncBuf, actor->player_id);
}
