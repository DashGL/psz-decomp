// FUN_02086180 - readable. matched: src/arm9/FUN_02086180.c
/* Build and send a 16-byte peer action packet (group 8, sub 3) when the party manager is active. */
#include <psz_gameplay_v5.h>

void PartyNet_SendActionPacket(s32 actor_id, s32 target_id, s32 action_code, s32 sub_param)
{
    PartyActionPacket pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, PARTY_NET_PKT_GROUP, PARTY_NET_ACTION_SUB, PARTY_NET_ACTION_SIZE);
    pkt.actor_id = -1;
    pkt.target_id = -1;
    pkt.target_metric = PARTY_NET_ACTION_DEFAULT_VAL;
    pkt.action_code = 0;
    pkt.sub_param = 0;
    if (g_PartyMgrUnk) {
        pkt.actor_id = actor_id;
        pkt.target_id = target_id;
        pkt.target_metric = PartyMgr_GetPeerMetric(target_id);
        pkt.action_code = GP5_AS_S8(action_code);
        pkt.sub_param = GP5_AS_S8(sub_param);
        NetTransport_SendPacket(&pkt);
    }
}
