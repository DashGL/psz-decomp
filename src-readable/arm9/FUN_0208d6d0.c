// FUN_0208d6d0 - readable. matched: src/arm9/FUN_0208d6d0.c
/* Pack and broadcast a 20-byte actor action packet and apply the same action locally to the target actor. */
#include <psz_ui_v6.h>

void NetActorAction_SendAndApply(void *net_mgr, s32 actor_idx, u16 facing_angle, s32 action_type, s8 sub_param, s32 param_b, s32 param_c)
{
    NetActorActionPkt pkt;
    void *actor;

    UiV6_NetPktInit(&pkt);
    UiV6_NetPktSetHeader(&pkt, NET_ACTOR_PKT_CAT, NET_ACTOR_PKT_CMD, NET_ACTOR_PKT_SIZE);
    pkt.angle = 0;
    pkt.action_type = 0;
    pkt.sub_param = -1;
    pkt.actor_index = -1;
    pkt.param_b = -1;
    pkt.param_c = 0;
    pkt._pad12 = 0;
    pkt.angle = facing_angle;
    pkt.action_type = action_type;
    pkt.sub_param = sub_param;
    pkt.actor_index = actor_idx;
    pkt.param_b = param_b;
    pkt.param_c = UIV6_TO_S8(param_c);
    UiV6_NetBroadcastPkt(&pkt);
    actor = UiV6_FindFieldActorByIndex(actor_idx);
    if (actor)
        UiV6_ApplyLocalActorAction(actor, pkt.angle, pkt.action_type, pkt.sub_param, pkt.param_b, pkt.param_c);
}
