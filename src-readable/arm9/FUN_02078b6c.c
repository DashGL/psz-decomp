// FUN_02078b6c - readable. matched: src/arm9/FUN_02078b6c.c
/* Check whether starting a quest in mode 0, 1, or 2 is currently allowed by lobby and peer state. */
#include <psz_gameplay_v5.h>

s32 QuestLobby_CanStartMode(s32 start_mode)
{
    s32 is_lobby = (g_FieldGameState->area_state == 0);
    s32 peer_idx;
    s32 is_special;
    s32 state_pair[2];

    if (!GP5_ENUM_BOOL(g_QuestLobbyState.active_quest_idx >= 0))
        return 0;
    if (!StageCtrl_IsReady(StageCtrl_GetInstance()))
        return 0;
    if (is_lobby && GP5_ENUM_BOOL(g_QuestLobbyState.lobby_flags & 2))
        return 0;
    if (is_lobby) {
        for (peer_idx = 0; peer_idx < PARTY_MAX_SLOTS; peer_idx++) {
            if (GP5_IN_RANGE_U32(PartyMgr_GetSlotStatus(peer_idx), 1, 1) &&
                !GP5_ENUM_BOOL(g_QuestPeerReadyFlags[peer_idx] & 16))
                return 0;
        }
    }
    QuestLobby_GetStatePair(state_pair);
    is_special = QuestState_IsSpecial(state_pair);
    switch (start_mode) {
    case 0:
        if (NetOnline_IsMultiplayer(g_NetOnlineState)) {
            if (is_special)
                return 0;
            if (GP5_ENUM_BOOL(g_FieldGameState->mode_flags & 512))
                return 0;
        }
        return 1;
    case 1:
        if (NetOnline_IsMultiplayer(g_NetOnlineState) && is_special && QuestLobby_IsSpecialReady())
            return 1;
        return 0;
    case 2:
        return 1;
    }
    return 0;
}
