// FUN_0208d400 - readable. matched: src/arm9/FUN_0208d400.c
/* Synchronize a remote party player's XZ position, yaw angle, movement flags, and PB ready state. */
#include <psz_net.h>

void NetSync_OnRecvPlayerPos(NetPlayerPosPkt *pkt)
{
    NetActor *slot_actor = PartyMgr_GetSlotActor(pkt->slot_idx);
    VecFx32 sync_target;
    VecFx32 teleport_pos;
    VecFx32 fallback_pos;

    if (!slot_actor)
        return;
    if (PlayerActor_IsBusyCombat(slot_actor))
        return;
    if (PartyMgr_GetSlotByPlayerId(pkt->slot_idx) == 1) {
        s32 pos_z = pkt->pos_z;

        teleport_pos.x = pkt->pos_x;
        teleport_pos.y = 0;
        teleport_pos.z = pos_z;
        PlayerBase_TeleportVec(slot_actor, &teleport_pos);
        sync_target.x = pkt->pos_x;
        sync_target.y = 0;
        sync_target.z = pkt->pos_z;
        PlayerBase_SetSyncTargetPos(slot_actor, &sync_target);
        slot_actor->yaw = pkt->yaw;
        if (!NET_FLAG_ENUM(slot_actor->state_flags, NET_ACTOR_FLAG_SYNC_ACTIVE)) {
            slot_actor->state_flags &= ~NET_ACTOR_FLAG_MOVE_BIT1;
            slot_actor->state_flags &= ~NET_ACTOR_FLAG_MOVE_BIT0;
            slot_actor->state_flags |= NET_ACTOR_FLAG_SYNC_ACTIVE;
        }
    } else {
        s32 pos_z = pkt->pos_z;

        fallback_pos.x = pkt->pos_x;
        fallback_pos.y = 0;
        fallback_pos.z = pos_z;
        PlayerBase_TeleportVec(slot_actor, &fallback_pos);
        slot_actor->yaw = pkt->yaw;
        slot_actor->state_flags &= ~NET_ACTOR_FLAG_SYNC_ACTIVE;
    }
    if (pkt->pb_ready == 1)
        slot_actor->hp_sub.pb_gauge = NET_PB_GAUGE_FULL;
    else
        PlayerActor_ClearPBGauge(slot_actor);
}
