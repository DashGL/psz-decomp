// FUN_0203e43c - readable. matched: src/arm9/FUN_0203e43c.c
/* Pack and send a player vital status network packet containing HP, max HP, and Photon Blast gauge. */
#include <psz_stage_v5.h>

void PlayerActor_SendVitalPacketV5(PlayerActorV5 *actor)
{
    if (SaveCtx_HasSpecialFlagV5(g_StageSaveContextV5)) {
        PlayerVitalPktV5 pkt;
        PlayerVitalBlockV5 *vitals = &actor->vitals;

        pkt.cmd = PLAYER_V5_PKT_CMD_INIT;
        pkt.sub = 0;
        pkt.cat = 0;
        pkt.kind = 0;
        pkt.cat = PLAYER_V5_PKT_CAT_PLAYER;
        pkt.kind = PLAYER_V5_PKT_KIND_VITAL;
        pkt.cmd = PLAYER_V5_PKT_CMD_VITAL;
        pkt.actor_id = STAGE_V5_HANDLE_NONE;
        pkt.reserved = 0;
        pkt.hp = 0;
        pkt.max_hp = 0;
        pkt.pb_gauge = 0;
        pkt.actor_id = actor->net_actor_id;
        pkt.hp = vitals->hp;
        pkt.max_hp = actor->max_hp;
        pkt.pb_gauge = vitals->pb_gauge;
        NetPkt_SendV5(&pkt);
    }
}
