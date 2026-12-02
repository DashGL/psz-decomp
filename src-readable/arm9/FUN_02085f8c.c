// FUN_02085f8c - readable. matched: src/arm9/FUN_02085f8c.c
/* Apply a party join packet's profile/equip/palette data to the PartyMgr and sync quest payload. */
#include <psz_gameplay_v3.h>

void PartyJoinPacket_Apply(PartyJoinPacket *pkt)
{
    if (g_PartyMgr)
        Gp3_PartyApplyJoinData(pkt->profile_data, pkt->equip_data, pkt->palette_data,
                               pkt->slot_index, pkt->role_type);
    Gp3_QuestSyncSlotPayload(pkt->slot_index, &pkt->sync_payload);
}
