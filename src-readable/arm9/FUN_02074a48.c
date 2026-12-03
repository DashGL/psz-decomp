// FUN_02074a48 - readable. matched: src/arm9/FUN_02074a48.c
/* Construct the network lobby manager, pack the local user profile buffer, and attach the packet transport. */
#include "psz_game_v8.h"

G8LobbyMgr *LobbyMgr_Ctor(G8LobbyMgr *mgr, void *parent)
{
    char key_buf[12];
    G8LobbyTransport *xport;
    G8BaseObj_Init(mgr, parent);
    mgr->vtable = &g_G8LobbyMgrVtable;
    mgr->state_20 = 0;
    mgr->flag_28 = 0;
    mgr->flag_29 = 0;
    mgr->active_id = -1;
    mgr->config_id = g_G8LobbyMgrConfig;
    G8Lobby_InitProfileDesc(&mgr->profile_buf, &g_G8LobbyProfileTemplate);
    mgr->alloc_buf = G8Mem_AllocAligned(G8_LOBBY_USER_BUF_SIZE, G8_LOBBY_USER_BUF_ALIGN);
    if (mgr->alloc_buf) {
        G8PlayerProfile *profile = G8ActionMgr_GetLocalSlot(G8ActionMgr_Get());
        G8NetProfile_ReadLocalKey(key_buf);
        G8Lobby_PackUserData(mgr->alloc_buf, G8NetProfile_GetLocalId(), profile, key_buf);
        mgr->profile_buf = mgr->alloc_buf;
        mgr->profile_size = G8_LOBBY_USER_BUF_SIZE;
    }
    xport = psz_new(G8_LOBBY_TRANSPORT_SIZE);
    if (xport)
        xport = G8LobbyTransport_Init(xport, &mgr->profile_buf,
                                      G8_LOBBY_TRANSPORT_BUF_A, G8_LOBBY_TRANSPORT_BUF_B);
    mgr->transport = xport;
    if (xport)
        xport->on_packet = NetEventTable_Dispatch;
    G8NetDispatch_PostInit();
    return mgr;
}
