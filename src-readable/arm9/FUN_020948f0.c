// FUN_020948f0 - readable. matched: src/arm9/FUN_020948f0.c
/* Gather the actor's combo parameter block and broadcast a network combo action event. */
#include <psz_ui_v4.h>

void NetPlayer_SendComboAction(NetPlayerActor *actor, s32 combo_action)
{
    if (actor) {
        void *combo_vals = PlayerActor_GetComboValues(actor);

        NetSync_SendComboAction(g_NetPlayerSyncQueue, actor->net_actor_id, &actor->pos, combo_action, actor->net_seq_yaw, combo_vals);
    }
}
