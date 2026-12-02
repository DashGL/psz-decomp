// FUN_02078ae0 - readable. matched: src/arm9/FUN_02078ae0.c
/* Accept a requested quest ready mode (0, 1, or 2) when host/party readiness checks allow it. */
#include <psz_gameplay_v5.h>

void QuestLobby_SetReadyMode(s32 target_mode)
{
    s32 allowed = 0;

    if (target_mode == 2) {
        if (g_QuestReadyState.ready_mode == -1)
            allowed = 1;
    } else if (target_mode == 0 && NetOnline_IsHost(g_NetOnlineState))
        allowed = 1;
    else if (PartyMgr_GetActivePeerCount() > 0 && !NetOnline_IsConnected(g_NetOnlineState))
        allowed = 1;
    if (allowed) {
        g_QuestReadyState.ready_mode = target_mode;
        g_QuestLobbyState.selected_sub_mode = g_QuestLobbyState.current_sub_mode;
    }
}
