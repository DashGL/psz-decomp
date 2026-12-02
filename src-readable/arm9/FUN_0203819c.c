// FUN_0203819c - readable. matched: src/arm9/FUN_0203819c.c
/* Release a PlayerActor's registered model handle and player-manager texture slot. */
#include <psz_player.h>

extern void *g_ResMgrAlias;
extern PlayerManager *g_PlayerManagerAlias;

void PlayerBase_ReleaseResHandles(PlayerActor *actor)
{
    void *res_mgr = g_ResMgrAlias;
    PlayerManager *player_mgr = g_PlayerManagerAlias;

    if (res_mgr && player_mgr) {
        ResMgr_ReleaseModelSlot(res_mgr, actor->mdl_handle);
        PlayerManager_UnregisterModelTex(player_mgr, actor->slot_index);
    }
}
