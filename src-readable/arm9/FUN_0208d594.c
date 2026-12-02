// FUN_0208d594 - readable. matched: src/arm9/FUN_0208d594.c
/* Broadcast a primary-mode (mode 1) positional action packet for valid action kinds 0..2. */
#include <psz_net.h>

void NetSync_SendActionPos1(void *unused_ctx, u32 actor_id, s32 *pos_vec, s32 action_kind, u16 arg_a, u16 arg_b)
{
    NetActionPosPkt pkt;

    if (action_kind >= 0 && action_kind < NET_ACTION_KIND_MAX) {
        NetSync_InitActionPosPacket(&pkt);
        pkt.pos_x = pos_vec[0];
        pkt.pos_z = pos_vec[2];
        pkt.arg_a = arg_a;
        pkt.arg_b = arg_b;
        pkt.action_kind = action_kind;
        pkt.mode_id = NET_ACTION_MODE_PRIMARY;
        pkt.actor_id = actor_id;
        NetSession_SendPacket(&pkt);
    }
}
