// FUN_0208d7e4 - readable. matched: src/arm9/FUN_0208d7e4.c
/* Pack and broadcast a player network action packet, then execute the corresponding local actor handler for kinds 0..18. */
#define G9_SELF_0208D7E4
#define G9_USE_REVIVE_2ARG
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void NetAction_BroadcastAndApply(void *unused_ctx, s32 actor_id, s32 arg_a, s32 arg_b, u16 action_kind)
{
    G9NetActionPacket pkt;
    G9NetActionActor *actor;
    G9NetActionPkt_Init(&pkt);
    pkt.arg_a = G9_AS_S16(arg_a);
    pkt.arg_b = G9_AS_S16(arg_b);
    pkt.kind = action_kind;
    pkt.actor_id = G9_AS_S16(actor_id);
    G9NetMsg_SendHeal(&pkt);
    actor = G9_AS_NET_ACTION_ACTOR(G9Actor_FindById(G9_AS_U32(actor_id)));
    if (actor) {
        switch (pkt.kind) {
        case 0:
            G9Player_ApplyHpDelta(actor, pkt.arg_a, 0, 0);
            break;
        case 1:
            G9Player_ApplyHpDelta(actor, pkt.arg_a, 1, 0);
            break;
        case 2:
            G9Player_ApplyHpDelta(actor, pkt.arg_a, 1, 1);
            break;
        case 3:
            G9Player_OnActionKind3(actor, pkt.arg_a, pkt.arg_b);
            break;
        case 4:
            G9Player_OnActionKind4(actor, pkt.arg_a, 0);
            break;
        case 5:
            G9Player_OnActionKind5(actor, pkt.arg_a);
            break;
        case 6:
            actor->OnActionKind6();
            break;
        case 7:
            G9Player_OnActionKind7(actor, pkt.arg_a);
            break;
        case 8:
            G9Player_OnActionKind8(actor);
            break;
        case 9:
            G9Player_OnActionKind9(actor);
            break;
        case 10:
            G9Player_OnActionKind10(actor);
            break;
        case 11:
            G9Player_OnActionKind11(actor);
            break;
        case 12:
            G9Player_OnActionKind12(actor);
            break;
        case 13:
            G9Player_OnActionKind13(actor);
            break;
        case 14:
            G9Player_SetHitCallback(actor, G9Player_OnActionKind14Cb);
            break;
        case 15:
            if (pkt.actor_id != G9Party_GetLocalSlotId())
                actor->photon_gauge = G9_PHOTON_GAUGE_FULL;
            break;
        case 18:
            if (pkt.actor_id != G9Party_GetLocalSlotId())
                G9Player_OnActionKind18(actor);
            break;
        case 16:
            G9Player_OnActionRevive(actor, pkt.arg_a);
            break;
        case 17: {
            G9NetActionActor *local_actor = G9_AS_NET_ACTION_ACTOR(G9Player_GetLocalPtr());
            if (local_actor) {
                G9Player_SyncLocalState(local_actor);
                if (G9Player_NeedsPosSync(local_actor)) {
                    G9NetPosSyncReq pos_req;
                    G9NetPosReq_Init(&pos_req);
                    G9Vec3_Copy(&pos_req.pos, &local_actor->pos);
                    pos_req.facing_yaw = local_actor->facing_yaw;
                    pos_req.mode = 0;
                    pos_req.armor_kind = local_actor->armor_kind;
                    pos_req.actor_id = local_actor->actor_id;
                    G9NetMsg_SendHeal(&pos_req);
                }
                if (local_actor->photon_gauge >= G9_PHOTON_GAUGE_FULL)
                    NetAction_BroadcastAndApply(local_actor->net_sync_ctx, local_actor->actor_id, 0, 0, 15);
            }
            break;
        }
        }
    }
}

#ifdef __cplusplus
}
#endif
