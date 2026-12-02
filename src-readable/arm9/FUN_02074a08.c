// FUN_02074a08 - readable. matched: src/arm9/FUN_02074a08.c
/* Look up a connected party slot's ZoneCard ID when the global link state is 0. */
#include <psz_action_ui.h>

int WifiSession_LookupFriendCardId(WifiSession *session, int slot_idx)
{
    if (NetSession_IsPartySlotActive(slot_idx) == 1) {
        switch (GameConfig_GetLinkState(&g_GameLinkConfigAlt)) {
        case 0:
            return ZoneCard_LookupId(session->friend_slots[slot_idx].card_id_data);
        case -1:
        case 1:
            break;
        }
    }
    return -1;
}
