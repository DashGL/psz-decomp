// FUN_02094a3c - readable. matched: src/arm9/FUN_02094a3c.c
/* Compute yaw from actor toward target_pos and broadcast action-8 network yaw sync. */
#include <psz_msg_ui.h>

void UiPlayer_SendLookAtSync(UiPlayerActor *actor, VecFx32 target_pos)
{
    if (actor) {
        u32 target_yaw = UiPlayer_CalcYawToPos(actor, &target_pos);

        NetSync_SendPlayerActionYaw(g_NetPlayerSyncBuf, actor->player_id, 8, target_yaw);
    }
}
