// FUN_0207ffe0 - readable. matched: src/arm9/FUN_0207ffe0.c
/* Pack and send a 24-byte quest sync event packet (group 7) while online multiplayer is active. */
#include <psz_gameplay_v5.h>

#pragma opt_dead_assignments off

void QuestSync_SendEventPacket(void *unused_ctx, QuestEventSrc *event_src)
{
    QuestSyncEventPacket pkt;

    if (NetOnline_IsConnected(g_NetOnlineState)) {
        NetPacket_InitHeader(&pkt);
        pkt.reserved_a[0] = 0;
        pkt.reserved_a[1] = 0;
        pkt.reserved_a[2] = 0;
        pkt.reserved_a[3] = 0;
        pkt.reserved_a[4] = 0;
        pkt.reserved_a[5] = 0;
        pkt.reserved_b[0] = 0;
        pkt.reserved_b[1] = 0;
        pkt.sender_id = 0;
        pkt.quest_id = -1;
        pkt.area_slot = 0;
        pkt.difficulty = 0;
        pkt.event_flags = 0;
        pkt.area_code = -1;
        pkt.reserved_c[0] = 0;
        pkt.reserved_c[1] = 0;
        NetPacket_SetMeta(&pkt, QUEST_SYNC_PKT_GROUP, 0, QUEST_SYNC_PKT_SIZE);
        pkt.quest_id = event_src->quest_id;
        pkt.area_slot = event_src->area_slot;
        pkt.difficulty = event_src->difficulty;
        pkt.sender_id = FieldActor_GetLocalId();
        pkt.event_flags = event_src->event_flags;
        pkt.area_code = QuestMgr_GetAreaCode(pkt.quest_id);
        NetTransport_SendPacket(&pkt);
    }
}
