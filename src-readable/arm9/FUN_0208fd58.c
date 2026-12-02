// FUN_0208fd58 - readable. matched: src/arm9/FUN_0208fd58.c
/* Dispatch network action command 15 for the player actor when not blocked by quest context. */
#include <psz_ui_v4.h>

s32 NetAction_DispatchCmd15(NetPlayerActor *actor, u32 arg_a, u32 arg_b, u32 arg_c)
{
    NetActionDesc action_desc;

    if (actor) {
        NetAction_InitDesc(&action_desc, g_QuestCtx);
        if (!NetAction_IsBlocked(&action_desc, 0) && NetAction_CanExecute(actor->net_actor_id, NET_ACTOR_ACTION_CMD_15)) {
            NetSync_SendActionCmd(g_NetActionQueue, actor->net_actor_id, actor->net_seq_yaw, NET_ACTOR_ACTION_CMD_15, arg_a, arg_b, arg_c);
            return 1;
        }
    }
    return 0;
}
