// FUN_0208fc00 - readable. matched: src/arm9/FUN_0208fc00.c
/* Dispatch network action command 11 for the player actor when permitted by the action gate. */
#include <psz_ui_v4.h>

s32 NetAction_DispatchCmd11(NetPlayerActor *actor, u32 arg_a, u32 arg_b, u32 arg_c)
{
    if (actor && NetAction_CanExecute(actor->net_actor_id, NET_ACTOR_ACTION_BASE_A)) {
        NetSync_SendActionCmd(g_NetActionQueueDat, actor->net_actor_id, actor->net_seq_yaw, NET_ACTOR_ACTION_BASE_A, arg_a, arg_b, arg_c);
        return 1;
    }
    return 0;
}
