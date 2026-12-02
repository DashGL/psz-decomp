// FUN_020735e4 - readable. matched: src/arm9/FUN_020735e4.c
/* Copy incoming ZoneCard entries from a sync packet into the global four-slot table. */
#include <psz_action_ui.h>

void ZoneCard_ApplySyncPacket(ZoneCardPacket *pkt)
{
    int slot_idx;

    if (GameConfig_GetLinkState(g_GameLinkConfig) == 1) {
        for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++)
            if (ZoneCard_IsEmpty(&g_ZoneCardTable[slot_idx]) == 1)
                ZoneCard_CopyEntry(&g_ZoneCardTable[slot_idx], &pkt->cards[slot_idx]);
    } else {
        switch (g_ZoneCardSync[0].sync_mode) {
        case ZONECARD_SYNC_MODE_LOCAL:
            break;
        case ZONECARD_SYNC_MODE_FULL:
            for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++)
                ZoneCard_CopyEntry(&g_ZoneCardTable[slot_idx], &pkt->cards[slot_idx]);
            break;
        }
    }
}
