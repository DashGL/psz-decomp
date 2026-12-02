// FUN_0203c834 - readable. matched: src/arm9/FUN_0203c834.c
/* Deleting destructor for LocalPlayer, releasing collision, child slots, and freeing memory. */
#include <psz_game_v6.h>

void *LocalPlayer_DtorDelete(G6PlayerActor *player)
{
    s32 col_id;
    s32 slot_idx;
    void *child_ptr;

    player->vtable_main = g_LocalPlayerVtblMain;
    player->vtable_sub = g_LocalPlayerVtblSub;
    player->vtable_actor = g_LocalPlayerVtblActor;
    player->vtable_local = g_LocalPlayerVtblLocal;
    LocalPlayer_UnregisterNetSlot(player->actor_id, player->net_sub);
    child_ptr = g_LocalPlayerHudLink;
    if (child_ptr)
        LocalPlayerHud_ClearLink();
    LocalPlayer_ReleaseInput(player);
    col_id = player->col_handle;
    if (col_id != -1) {
        ColMgr_ReleaseHandle(ColMgr_GetInstance(), col_id);
        player->col_handle = -1;
    }
    for (slot_idx = 0; slot_idx < G6_PLAYER_SUB_SLOT_COUNT; slot_idx++) {
        child_ptr = player->sub_players[slot_idx];
        if (child_ptr)
            LocalPlayer_DestroyChild(child_ptr);
    }
    child_ptr = player->effect_ctrl;
    if (child_ptr) {
        LocalPlayer_DestroyEffectCtrl(child_ptr);
        player->effect_ctrl = 0;
    }
    LocalPlayer_ReleaseSubObj(&player->vtable_local);
    PlayerActor_DtorBaseB(player);
    psz_free_obj(player);
    return player;
}
