// FUN_0208d2e0 - readable. matched: src/arm9/FUN_0208d2e0.c
/* Unpack a network sync stats packet and apply it to the local player actor when its actor_id matches. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void LocalPlayer_ApplySyncPacket(G8ActorSyncPacket *pkt)
{
    int target_id = pkt->actor_id;
    G8SyncRecvActor *player = G8_AS_SYNC_RECV_ACTOR(G8LocalPlayer_GetActor());
    if (player && target_id == player->actor_id) {
        G8ActorSyncStats copied;
        copied.stat_0 = pkt->stats.stat_0;
        copied.stat_2 = pkt->stats.stat_2;
        copied.stat_4 = pkt->stats.stat_4;
        copied.stat_6 = pkt->stats.stat_6;
        copied.stat_8 = pkt->stats.stat_8;
        copied.byte_a = pkt->stats.byte_a;
        copied.byte_b = pkt->stats.byte_b;
        copied.byte_c = pkt->stats.byte_c;
        copied.byte_d = pkt->stats.byte_d;
        copied.byte_e = pkt->stats.byte_e;
        copied.byte_f = pkt->stats.byte_f;
        copied.byte_10 = pkt->stats.byte_10;
        copied.byte_11 = pkt->stats.byte_11;
        copied.byte_12 = pkt->stats.byte_12;
        copied.byte_13 = pkt->stats.byte_13;
        copied.byte_14 = pkt->stats.byte_14;
        copied.byte_15 = pkt->stats.byte_15;
        copied.byte_16 = pkt->stats.byte_16;
        copied.byte_17 = pkt->stats.byte_17;
        G8ActorSyncStats_Finalize(&copied);
        player->apply_sync_stats(&copied, pkt->extra_data);
    }
}

#ifdef __cplusplus
}
#endif
