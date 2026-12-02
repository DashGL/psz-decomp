// FUN_02094860 - readable. matched: src/arm9/FUN_02094860.c
/* Broadcast a guard-enter sync packet for the player actor if non-null. */
#include <psz_net_ext.h>

extern u8 g_NetPlayerSyncBuf[];

void PlayerNetSync_SendGuardEnter(PlayerSyncActor *actor)
{
    if (actor)
        NetSync_SendEnterGuard(g_NetPlayerSyncBuf, actor->player_id);
}
