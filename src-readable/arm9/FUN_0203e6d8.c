// FUN_0203e6d8 - readable. matched: src/arm9/FUN_0203e6d8.c
// Allocates and constructs the singleton PlayerManager instance if not yet created.

#include <psz_player.h>

extern PlayerManager *g_PlayerManager;

PlayerManager *PlayerManager_Create(int enable_wifi_heap) {
    if (!g_PlayerManager) {
        PlayerManager *mgr = psz_alloc_zero(sizeof(PlayerManager));
        if (mgr)
            mgr = PlayerManager_Ctor(mgr, enable_wifi_heap);
        g_PlayerManager = mgr;
        if (!mgr)
            return 0;
    }
    return g_PlayerManager;
}
