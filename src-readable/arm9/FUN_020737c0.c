// FUN_020737c0 - readable. matched: src/arm9/FUN_020737c0.c
/* Pack and broadcast the global four-slot ZoneCard table and arm its 30-frame cooldown. */
#include <psz_action_ui.h>

void ZoneCard_BroadcastTable(void)
{
    ZoneCardPacket pkt;
    ZoneCardEntry *card_ptr;
    int slot_idx;

    NetPacket_InitHeader(&pkt);
    card_ptr = pkt.cards;
    do {
        ZoneCardEntry_Ctor(card_ptr);
        card_ptr++;
    } while (card_ptr < pkt.cards + NET_PARTY_MAX_SLOTS);
    NetPacket_SetMeta(&pkt, ZONECARD_PKT_GROUP, ZONECARD_PKT_SUBTYPE, ZONECARD_PKT_SIZE);
    for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++)
        ZoneCard_CopyEntry(&pkt.cards[slot_idx], &g_ZoneCardTable[slot_idx]);
    NetSession_SendPacket(&pkt);
    g_ZoneCardSync[0].broadcast_cooldown = ZONECARD_COOLDOWN_FRAMES;
}
